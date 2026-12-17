// The Windows media session (what Edge, Spotify... report), read on its own thread.
#pragma once
#include <QByteArray>
#include <QList>
#include <QMetaType>
#include <QMutex>
#include <QPair>
#include <QString>
#include <QThread>

struct MediaState {
    bool present = false; // false: nothing is playing anywhere
    QString title;
    QString artist;
    QString album;
    int position = 0;     // seconds
    int length = 0;       // seconds, 0 when the player does not report it
    bool playing = false;
    QByteArray cover;     // encoded picture file, may be empty
};
Q_DECLARE_METATYPE(MediaState)

class MediaSession : public QThread
{
    Q_OBJECT
public:
    enum class Command { PlayPause, Next, Previous, Repeat, Seek };

    explicit MediaSession(QObject *parent = nullptr);
    ~MediaSession() override;
    void post(Command command, int value = 0); // value: seconds for Seek

signals:
    void stateRead(const MediaState &state); // about twice a second

protected:
    void run() override;

private:
    QMutex m_mutex;
    QList<QPair<Command, int>> m_commands;
};
