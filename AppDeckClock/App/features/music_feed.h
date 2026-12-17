// Song, cover and volume to the clock; its media keys back to Windows.
#pragma once
#include <QElapsedTimer>
#include <QObject>
#include <QStringList>

#include "media_session.h"

class MusicFeed : public QObject
{
    Q_OBJECT
public:
    explicit MusicFeed(QObject *parent = nullptr);
    QString summary() const; // for the UI
    bool playing() const { return m_state.playing; }

    void setBoardReady(bool ready);                 // ready: send everything again
    void boardShows(const QString &coverId);        // the clock opened its Music screen
    void handle(const QStringList &fields);         // key, seek, volume
    void tick();                                    // once a second: volume changes

signals:
    void command(const QStringList &fields);
    void changed();

private:
    void onState(const MediaState &state);
    void sendSong();
    void sendCover();
    void sendVolume(bool always);

    MediaSession m_session;
    MediaState m_state;
    QByteArray m_cover; // 88x88 RGB565, empty when there is none
    QString m_coverId;
    int m_volume = -1;
    bool m_muted = false;
    bool m_ready = false;
    QElapsedTimer m_sentAt;  // with m_sentPosition: where the clock thinks the song is
    int m_sentPosition = 0;
};
