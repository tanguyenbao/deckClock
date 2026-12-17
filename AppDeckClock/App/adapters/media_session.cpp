#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

#include "media_session.h"

#include <algorithm>
#include <chrono>

using namespace winrt::Windows::Media;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;

namespace {
constexpr int PollMs = 500;
constexpr int CoverReads = 10; // players publish the picture a little after the title
constexpr quint64 CoverLimit = 4 * 1024 * 1024;

int media_session_seconds(winrt::Windows::Foundation::TimeSpan span)
{
    return int(std::chrono::duration_cast<std::chrono::seconds>(span).count());
}

QByteArray media_session_cover(const IRandomAccessStreamReference &reference)
{
    if (!reference)
        return {};
    const auto stream = reference.OpenReadAsync().get();
    const quint64 size = stream.Size();
    if (size == 0 || size > CoverLimit)
        return {};
    DataReader reader(stream.GetInputStreamAt(0));
    const uint32_t loaded = reader.LoadAsync(uint32_t(size)).get();
    QByteArray bytes(qsizetype(loaded), Qt::Uninitialized);
    auto *data = reinterpret_cast<uint8_t *>(bytes.data());
    reader.ReadBytes(winrt::array_view<uint8_t>(data, data + loaded));
    return bytes;
}

// The picture of the current song, read only for a while after the song changes.
struct CoverCache {
    QString song;
    QByteArray bytes;
    int readsLeft = 0;
};

MediaState media_session_read(const GlobalSystemMediaTransportControlsSession &session, CoverCache &cache)
{
    MediaState state;
    if (!session)
        return state;
    const auto properties = session.TryGetMediaPropertiesAsync().get();
    const auto playback = session.GetPlaybackInfo();
    const auto timeline = session.GetTimelineProperties();

    state.present = true;
    state.title = QString::fromWCharArray(properties.Title().c_str());
    state.artist = QString::fromWCharArray(properties.Artist().c_str());
    state.album = QString::fromWCharArray(properties.AlbumTitle().c_str());
    state.playing = playback.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    state.length = media_session_seconds(timeline.EndTime() - timeline.StartTime());
    state.position = media_session_seconds(timeline.Position() - timeline.StartTime());
    if (state.length > 0) {
        if (state.playing) // the position is as old as its last update
            state.position += media_session_seconds(winrt::clock::now() - timeline.LastUpdatedTime());
        state.position = std::clamp(state.position, 0, state.length);
    } else {
        state.position = 0;
        state.length = 0;
    }
    const QString song = state.title + u'\n' + state.artist + u'\n' + state.album;
    if (song != cache.song) {
        cache.song = song;
        cache.readsLeft = CoverReads;
    }
    if (cache.readsLeft > 0) {
        --cache.readsLeft;
        try {
            const QByteArray bytes = media_session_cover(properties.Thumbnail());
            if (!bytes.isEmpty())
                cache.bytes = bytes;
        } catch (const winrt::hresult_error &) {
            // a player may drop the picture while we read it
        }
    }
    state.cover = cache.bytes;
    return state;
}

void media_session_apply(const GlobalSystemMediaTransportControlsSession &session, MediaSession::Command command, int value)
{
    switch (command) {
    case MediaSession::Command::PlayPause:
        session.TryTogglePlayPauseAsync().get();
        break;
    case MediaSession::Command::Next:
        session.TrySkipNextAsync().get();
        break;
    case MediaSession::Command::Previous:
        session.TrySkipPreviousAsync().get();
        break;
    case MediaSession::Command::Seek:
        session.TryChangePlaybackPositionAsync(qint64(value) * 10'000'000).get(); // 100 ns units
        break;
    case MediaSession::Command::Repeat: {
        const auto mode = session.GetPlaybackInfo().AutoRepeatMode();
        const bool repeating = mode && mode.Value() != MediaPlaybackAutoRepeatMode::None;
        session.TryChangeAutoRepeatModeAsync(repeating ? MediaPlaybackAutoRepeatMode::None
                                                       : MediaPlaybackAutoRepeatMode::Track).get();
        break;
    }
    }
}
}

MediaSession::MediaSession(QObject *parent) : QThread(parent)
{
    qRegisterMetaType<MediaState>();
}

MediaSession::~MediaSession()
{
    requestInterruption();
    wait();
}

void MediaSession::post(Command command, int value)
{
    const QMutexLocker lock(&m_mutex);
    m_commands.append({command, value});
}

void MediaSession::run()
{
    winrt::init_apartment(); // multi threaded, so .get() may block here
    {
        GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
        CoverCache cover;
        while (!isInterruptionRequested()) {
            QList<QPair<Command, int>> commands;
            {
                const QMutexLocker lock(&m_mutex);
                commands.swap(m_commands);
            }
            try {
                if (!manager)
                    manager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                const auto session = manager.GetCurrentSession();
                if (session) {
                    for (const auto &[command, value] : std::as_const(commands))
                        media_session_apply(session, command, value);
                }
                emit stateRead(media_session_read(session, cover));
            } catch (const winrt::hresult_error &error) {
                qWarning("media session: %ls", error.message().c_str());
            }
            msleep(PollMs);
        }
    }
    winrt::uninit_apartment();
}
