#include "firmware_upload.h"

#include <QCryptographicHash>
#include <QFile>

namespace {
constexpr qsizetype ChunkBytes = 960;
constexpr qsizetype WindowBytes = 16 * ChunkBytes;
constexpr qsizetype ImageLimit = 0x600000;  // one OTA slot
constexpr int ConfirmTimeoutMs = 60000;     // the user touches the clock
constexpr int TransferTimeoutMs = 10000;
}

FirmwareUpload::FirmwareUpload(QObject *parent) : QObject(parent)
{
    m_timeout.setSingleShot(true);
    connect(&m_timeout, &QTimer::timeout, this, [this] { cancel(QStringLiteral("the clock did not answer")); });
}

bool FirmwareUpload::start(const QString &path)
{
    if (!m_image.isEmpty())
        return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size() == 0 || file.size() > ImageLimit)
        return false;
    m_image = file.readAll();
    m_sent = 0;
    m_acknowledged = 0;
    m_ready = false;
    m_ended = false;
    const QByteArray hash = QCryptographicHash::hash(m_image, QCryptographicHash::Sha256).toHex();
    emit command({QStringLiteral("ota_begin"), QString::number(m_image.size()), QString::fromLatin1(hash)});
    emit progress(0);
    m_timeout.start(ConfirmTimeoutMs);
    return true;
}

void FirmwareUpload::cancel(const QString &reason)
{
    if (m_image.isEmpty())
        return;
    emit command({QStringLiteral("ota_abort")});
    stop(QStringLiteral("Firmware update cancelled: ") + reason);
}

void FirmwareUpload::handle(const QStringList &fields)
{
    if (m_image.isEmpty())
        return;
    const QString &verb = fields.first();
    if (verb == u"ota_ready") {
        m_ready = true;
        sendChunks();
    } else if (verb == u"ota_ack" && fields.size() == 2) {
        m_acknowledged = fields[1].toLongLong();
        emit progress(int(m_acknowledged * 100 / m_image.size()));
        sendChunks();
    } else if (verb == u"ota_done") {
        stop(QStringLiteral("Firmware sent, the clock restarts"));
    } else if (verb == u"ota_error") {
        stop(QStringLiteral("Firmware update failed: ") + fields.value(1));
    }
}

void FirmwareUpload::sendChunks()
{
    if (!m_ready)
        return;
    m_timeout.start(TransferTimeoutMs);
    while (m_sent < m_image.size() && m_sent - m_acknowledged < WindowBytes) {
        const QByteArray chunk = m_image.mid(m_sent, ChunkBytes);
        emit command({QStringLiteral("ota_data"), QString::fromLatin1(chunk.toBase64())});
        m_sent += chunk.size();
    }
    if (!m_ended && m_acknowledged >= m_image.size()) {
        m_ended = true;
        emit command({QStringLiteral("ota_end")});
    }
}

void FirmwareUpload::stop(const QString &message)
{
    m_timeout.stop();
    m_image.clear();
    emit progress(-1);
    emit finished(message);
}
