#include "backend.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>

namespace {
constexpr int LogLines = 50;
constexpr int RetryMs = 5000;
constexpr int StatsAliveMs = 5000; // the clock shows "--" after 10 s of silence
const QString RunKey = QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run");
const QString RunName = QStringLiteral("DeckClockLink");
}

Backend::Backend(bool hasTray, QObject *parent) : QObject(parent), m_hasTray(hasTray)
{
    connect(&m_link, &BoardLink::opened, this, [this] {
        setStatus(QStringLiteral("Waiting for the clock..."), false);
        m_handshake.start();
    });
    connect(&m_link, &BoardLink::received, this, &Backend::onReceived);
    connect(&m_link, &BoardLink::sent, this, [this](const QStringList &fields) {
        m_lastSent = clockTime();
        const QString &verb = fields.first();
        if (verb == u"auth")
            addLog(QStringLiteral("TX auth ****"));
        else if (verb != u"icon_data" && verb != u"ota_data" && verb != u"cover_data")
            addLog(QStringLiteral("TX ") + fields.join(u' '));
    });
    connect(&m_link, &BoardLink::closed, this, [this](const QString &reason) {
        m_screen.clear();
        m_handshake.stop();
        setRinging(-1);
        m_music.setBoardReady(false);
        m_upload.cancel(QStringLiteral("connection lost"));
        setStatus(reason.isEmpty() ? QStringLiteral("Not connected") : QStringLiteral("Not connected: ") + reason, false);
        if (m_wanted && autoConnect())
            m_retry.start();
    });

    connect(&m_alarms, &AlarmList::command, &m_link, &BoardLink::send);
    connect(&m_music, &MusicFeed::command, &m_link, &BoardLink::send);
    connect(&m_music, &MusicFeed::changed, this, &Backend::musicChanged);
    connect(&m_upload, &FirmwareUpload::command, &m_link, &BoardLink::send);
    connect(&m_upload, &FirmwareUpload::progress, this, [this](int percent) {
        m_uploadPercent = percent;
        emit uploadChanged();
    });
    connect(&m_upload, &FirmwareUpload::finished, this, &Backend::addLog);

    connect(&m_ble, &BleTerminal::namesChanged, this, &Backend::devicesChanged);
    connect(&m_ble, &BleTerminal::status, this, [this](const QString &text) { setStatus(text, false); });
    connect(&m_ble, &BleTerminal::tokenRead, this, [this](const QString &token) {
        setToken(token);
        setStatus(QStringLiteral("Token stored. Switch the clock and this app back to Wi-Fi."), false);
    });

    m_retry.setSingleShot(true);
    m_retry.setInterval(RetryMs);
    connect(&m_retry, &QTimer::timeout, this, &Backend::openLink);
    m_handshake.setSingleShot(true);
    m_handshake.setInterval(RetryMs * 2);
    connect(&m_handshake, &QTimer::timeout, this, &Backend::openLink); // a half-open socket never ends by itself
    connect(&m_tick, &QTimer::timeout, this, &Backend::onTick);
    m_tick.start(1000);
    m_stats = system_stats_read();

    if (autoConnect() && transport() == 0)
        connectBoard();
}

QVariant Backend::value(const char *key, const QVariant &fallback) const
{
    return m_settings.value(QLatin1StringView(key), fallback);
}

void Backend::store(const char *key, const QVariant &newValue)
{
    m_settings.setValue(QLatin1StringView(key), newValue);
    emit settingsChanged();
}

void Backend::setTransport(int transport)
{
    if (transport == this->transport())
        return;
    disconnectBoard();
    store("transport", transport);
}

bool Backend::startWithWindows() const
{
    return QSettings(RunKey, QSettings::NativeFormat).contains(RunName);
}

void Backend::setStartWithWindows(bool enabled)
{
    QSettings run(RunKey, QSettings::NativeFormat);
    if (enabled)
        run.setValue(RunName, QStringLiteral("\"%1\"").arg(QDir::toNativeSeparators(QCoreApplication::applicationFilePath())));
    else
        run.remove(RunName);
    emit settingsChanged();
}

void Backend::setKeepScreenOn(bool enabled)
{
    store("keepScreenOn", enabled);
    if (m_ready)
        m_link.send({QStringLiteral("keep_on"), enabled ? QStringLiteral("1") : QStringLiteral("0")});
}

void Backend::connectBoard()
{
    if (transport() != 0) { // BLE only hands over the token
        m_ble.readToken(m_deviceIndex);
        return;
    }
    m_wanted = true;
    openLink();
}

void Backend::openLink()
{
    setStatus(QStringLiteral("Connecting to ") + address() + QStringLiteral("..."), false);
    m_link.open(address());
    m_retry.stop(); // open() reports the dropped connection as closed
}

void Backend::disconnectBoard()
{
    m_wanted = false;
    m_ble.close();
    m_retry.stop();
    m_handshake.stop();
    setRinging(-1);
    m_upload.cancel(QStringLiteral("disconnected"));
    m_link.close();
    m_screen.clear();
    m_music.setBoardReady(false);
    setStatus(QStringLiteral("Not connected"), false);
}

void Backend::scan()
{
    m_deviceIndex = 0;
    m_ble.scan();
}

void Backend::browseProgram(int row)
{
    const QString path = QFileDialog::getOpenFileName(nullptr, QStringLiteral("Choose a program"), QString(),
                                                      QStringLiteral("Programs (*.exe);;All files (*)"));
    if (path.isEmpty())
        return;
    const QModelIndex index = m_shortcuts.index(row);
    if (index.data(ShortcutList::LabelRole).toString().isEmpty())
        m_shortcuts.setProperty(row, QStringLiteral("label"), QFileInfo(path).completeBaseName());
    m_shortcuts.setProperty(row, QStringLiteral("program"), QDir::toNativeSeparators(path));
}

void Backend::testShortcut(int row)
{
    if (!m_shortcuts.launch(row))
        addLog(QStringLiteral("Could not start the program of tile %1").arg(row + 1));
}

void Backend::saveShortcuts()
{
    m_shortcuts.save();
    addLog(QStringLiteral("Shortcuts saved"));
    if (m_ready)
        sendTiles();
}

// Names and icons are large: only after login and after Save. The clock keeps
// them until it restarts, which also ends the connection.
void Backend::sendTiles()
{
    for (const QStringList &line : m_shortcuts.tileLines())
        m_link.send(line);
}

void Backend::chooseFirmware()
{
    const QString path = QFileDialog::getOpenFileName(nullptr, QStringLiteral("Choose the firmware"), QString(),
                                                      QStringLiteral("Firmware (*.bin)"));
    if (!path.isEmpty() && !m_upload.start(path))
        addLog(QStringLiteral("Cannot use this file (unreadable, empty, over 6 MB or an upload is running)"));
}

void Backend::setStatus(const QString &text, bool ready)
{
    m_status = text;
    m_ready = ready;
    emit statusChanged();
}

void Backend::addLog(const QString &line)
{
    m_log.append(line);
    if (m_log.size() > LogLines)
        m_log.removeFirst();
    emit logChanged();
}

void Backend::onReceived(const QStringList &fields)
{
    const QString &verb = fields.first();
    addLog(QStringLiteral("RX ") + fields.join(u' '));

    if (verb == u"hello") {
        if (fields.value(2) == u"2")
            onReady(); // older firmware: no auth
        else if (token().isEmpty()) {
            disconnectBoard();
            setStatus(QStringLiteral("Token needed: fill the Token box, then Connect"), false);
        } else {
            m_link.send({QStringLiteral("auth"), token()});
        }
        return;
    }
    if (verb == u"auth_ok") {
        onReady();
        return;
    }
    if (verb == u"auth_fail") {
        disconnectBoard(); // retrying with the same token cannot work
        setStatus(QStringLiteral("Wrong token"), false);
        return;
    }
    if (!m_ready)
        return;

    if (verb == u"screen") {
        m_screen = fields.value(1);
        m_lastStats.clear(); // the screen is new: send even unchanged numbers
        if (m_screen == u"music") { // the time goes once, after auth_ok
            m_music.boardShows(fields.value(2));
        }
    } else if (verb == u"launch") {
        bool isNumber = false;
        const int row = fields.value(1).toInt(&isNumber); // only ids from our own list
        if (isNumber)
            testShortcut(row);
    } else if (verb == u"key" || verb == u"seek" || verb == u"volume") {
        m_music.handle(fields);
    } else if (verb == u"keep_on") {
        store("keepScreenOn", fields.value(1) == u"1");
    } else if (verb == u"alarm_ring") {
        setRinging(fields.value(1).toInt());
    } else if (verb == u"alarm_stop") {
        setRinging(-1);
    } else if (verb.startsWith(u"alarm")) {
        m_alarms.handle(fields);
    } else if (verb.startsWith(u"ota_")) {
        m_upload.handle(fields);
    }
}

void Backend::onReady()
{
    m_handshake.stop();
    setStatus(QStringLiteral("Connected to %1 (%2)").arg(address(), m_link.peerAddress()), true);
    sendTime();
    m_music.setBoardReady(true);
    sendTiles();
}

void Backend::setRinging(int slot)
{
    if (slot == m_ringingSlot)
        return;
    m_ringingSlot = slot;
    emit ringingChanged();
}

void Backend::stopAlarm()
{
    if (m_ringingSlot >= 0)
        m_link.send({QStringLiteral("alarm_stop"), QString::number(m_ringingSlot)});
}

void Backend::sendStats()
{
    const auto number = [](int value) { return QString::number(value); };
    if (m_screen == u"pc") {
        m_cpuTemperature.request();
        sendIfNew({QStringLiteral("pc"), number(m_stats.cpuLoad), number(m_cpuTemperature.degrees()),
                   number(m_gpu.temperature), number(m_gpu.load), number(m_stats.ramLoad),
                   number(m_stats.diskLoad)});
    } else if (m_screen == u"gpu") {
        sendIfNew({QStringLiteral("gpu"), m_gpu.name.isEmpty() ? QStringLiteral("No NVIDIA GPU") : m_gpu.name,
                   number(m_gpu.load), number(m_gpu.temperature), number(m_gpu.vramUsedMb),
                   number(m_gpu.vramTotalMb), number(m_gpu.coreMhz), number(m_gpu.fanPercent),
                   number(m_gpu.powerW)});
    }
}

void Backend::sendIfNew(const QStringList &fields)
{
    if (fields == m_lastStats && m_statsAge.isValid() && m_statsAge.elapsed() < StatsAliveMs)
        return;
    m_lastStats = fields;
    m_statsAge.restart();
    m_link.send(fields);
}

void Backend::sendTime()
{
    if (!sendPcTime())
        return;
    const QDateTime now = QDateTime::currentDateTime();
    m_link.send({QStringLiteral("time"), QString::number(now.toSecsSinceEpoch()),
                 QString::number(now.offsetFromUtc() / 60)});
}

void Backend::onTick()
{
    m_stats = system_stats_read();
    m_gpu = gpu_stats_read();
    m_music.tick();
    if (m_ready)
        sendStats();
    emit statsChanged();
}
