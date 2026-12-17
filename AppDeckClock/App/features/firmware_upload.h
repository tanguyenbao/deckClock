// Firmware update over the TCP link (protocol section 6).
#pragma once
#include <QByteArray>
#include <QObject>
#include <QStringList>
#include <QTimer>

class FirmwareUpload : public QObject
{
    Q_OBJECT
public:
    explicit FirmwareUpload(QObject *parent = nullptr);
    bool start(const QString &path); // false if the file cannot be read
    void cancel(const QString &reason);
    void handle(const QStringList &fields); // ota_ready, ota_ack, ota_done, ota_error

signals:
    void command(const QStringList &fields);
    void progress(int percent); // -1 when no upload is running
    void finished(const QString &message);

private:
    void sendChunks();
    void stop(const QString &message);

    QByteArray m_image;
    qsizetype m_sent = 0;
    qsizetype m_acknowledged = 0;
    bool m_ready = false;
    bool m_ended = false;
    QTimer m_timeout;
};
