#include "music_feed.h"
#include "audio_volume.h"

#include <QCryptographicHash>
#include <QImage>
#include <cstdlib>

namespace {
constexpr int CoverSide = 88;
constexpr qsizetype ChunkBytes = 960;
constexpr int JumpSeconds = 2; // the clock counts by itself; more than this is news

QByteArray music_feed_pixels(const QByteArray &file)
{
    QImage image = QImage::fromData(file);
    if (image.isNull())
        return {};
    image = image.scaled(CoverSide, CoverSide, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    image = image.copy((image.width() - CoverSide) / 2, (image.height() - CoverSide) / 2, CoverSide, CoverSide)
                .convertToFormat(QImage::Format_RGB16);
    QByteArray pixels;
    for (int y = 0; y < CoverSide; ++y) // a scan line may be padded
        pixels.append(reinterpret_cast<const char *>(image.constScanLine(y)), CoverSide * 2);
    return pixels;
}
}

MusicFeed::MusicFeed(QObject *parent) : QObject(parent)
{
    connect(&m_session, &MediaSession::stateRead, this, &MusicFeed::onState);
    m_session.start();
}

QString MusicFeed::summary() const
{
    if (!m_state.present)
        return QStringLiteral("--");
    return m_state.artist.isEmpty() ? m_state.title : m_state.artist + QStringLiteral(" - ") + m_state.title;
}

void MusicFeed::onState(const MediaState &state)
{
    const bool newSong = state.present != m_state.present || state.title != m_state.title
                         || state.artist != m_state.artist || state.album != m_state.album
                         || state.playing != m_state.playing
                         || std::abs(state.length - m_state.length) > JumpSeconds; // live streams creep
    int expected = m_sentPosition;
    if (m_state.playing && m_sentAt.isValid())
        expected += int(m_sentAt.elapsed() / 1000);
    const bool jumped = state.length > 0 && std::abs(state.position - expected) > JumpSeconds;
    const bool newCover = state.cover != m_state.cover;
    m_state = state;

    if (newCover) {
        m_cover = music_feed_pixels(state.cover);
        const QString coverId =
            QString::fromLatin1(QCryptographicHash::hash(m_cover, QCryptographicHash::Md5).toHex().left(8));
        if (coverId != m_coverId) {
            m_coverId = coverId;
            sendCover();
        }
    }
    if (newSong || jumped)
        sendSong();
    if (newSong)
        emit changed();
}

void MusicFeed::setBoardReady(bool ready)
{
    m_ready = ready;
    if (!ready)
        return;
    sendSong();
    sendCover();
    sendVolume(true);
}

void MusicFeed::boardShows(const QString &coverId)
{
    sendSong();
    if (coverId != m_coverId)
        sendCover();
    sendVolume(true);
}

void MusicFeed::handle(const QStringList &fields)
{
    const QString &verb = fields.first();
    const QString argument = fields.value(1);
    if (verb == u"key") {
        if (argument == u"play")
            m_session.post(MediaSession::Command::PlayPause);
        else if (argument == u"next")
            m_session.post(MediaSession::Command::Next);
        else if (argument == u"prev")
            m_session.post(MediaSession::Command::Previous);
        else if (argument == u"repeat")
            m_session.post(MediaSession::Command::Repeat);
    } else if (verb == u"seek") {
        m_session.post(MediaSession::Command::Seek, argument.toInt());
        // the clock already shows the target; if the player refuses, the difference is sent back
        m_sentPosition = argument.toInt();
        m_sentAt.restart();
    } else if (verb == u"volume") {
        if (audio_volume_write(argument.toInt()))
            audio_volume_read(m_volume, m_muted); // do not echo the clock's own level
    }
}

void MusicFeed::tick()
{
    sendVolume(false);
}

void MusicFeed::sendSong()
{
    if (!m_ready)
        return;
    m_sentPosition = m_state.position;
    m_sentAt.restart();
    emit command({QStringLiteral("music"), m_state.present ? m_state.title : QStringLiteral("No music"),
                  m_state.artist, m_state.album, QString::number(m_state.position),
                  QString::number(m_state.length), m_state.playing ? QStringLiteral("1") : QStringLiteral("0")});
}

void MusicFeed::sendCover()
{
    if (!m_ready || m_cover.isEmpty())
        return;
    emit command({QStringLiteral("cover_begin"), m_coverId});
    for (qsizetype at = 0; at < m_cover.size(); at += ChunkBytes)
        emit command({QStringLiteral("cover_data"), QString::fromLatin1(m_cover.mid(at, ChunkBytes).toBase64())});
    emit command({QStringLiteral("cover_end")});
}

void MusicFeed::sendVolume(bool always)
{
    int level = 0;
    bool muted = false;
    if (!m_ready || !audio_volume_read(level, muted))
        return;
    if (!always && level == m_volume && muted == m_muted)
        return;
    m_volume = level;
    m_muted = muted;
    emit command({QStringLiteral("volume"), QString::number(level), muted ? QStringLiteral("1") : QStringLiteral("0")});
}
