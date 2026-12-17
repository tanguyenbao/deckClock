// The object every QML page reads. Same names as ui/DemoBackend.qml.
#pragma once
#include <QDateTime>
#include <QElapsedTimer>
#include <QObject>
#include <QSettings>
#include <QStringList>
#include <QTimer>

#include "alarm_list.h"
#include "ble_terminal.h"
#include "board_link.h"
#include "cpu_temperature.h"
#include "firmware_upload.h"
#include "gpu_stats.h"
#include "music_feed.h"
#include "shortcut_list.h"
#include "system_stats.h"

class Backend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int transport READ transport WRITE setTransport NOTIFY settingsChanged)
    Q_PROPERTY(bool connected READ connected NOTIFY statusChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY statusChanged)
    Q_PROPERTY(QString address READ address WRITE setAddress NOTIFY settingsChanged)
    Q_PROPERTY(QString token READ token WRITE setToken NOTIFY settingsChanged)
    Q_PROPERTY(QStringList devices READ devices NOTIFY devicesChanged)
    Q_PROPERTY(int deviceIndex READ deviceIndex WRITE setDeviceIndex NOTIFY devicesChanged)
    Q_PROPERTY(bool ringing READ ringing NOTIFY ringingChanged)
    Q_PROPERTY(bool autoConnect READ autoConnect WRITE setAutoConnect NOTIFY settingsChanged)

    Q_PROPERTY(QString clockTime READ clockTime NOTIFY statsChanged)
    Q_PROPERTY(QString nowPlaying READ nowPlaying NOTIFY musicChanged)
    Q_PROPERTY(bool playing READ playing NOTIFY musicChanged)
    Q_PROPERTY(int cpu READ cpu NOTIFY statsChanged)
    Q_PROPERTY(int gpu READ gpu NOTIFY statsChanged)
    Q_PROPERTY(int ram READ ram NOTIFY statsChanged)
    Q_PROPERTY(int disk READ disk NOTIFY statsChanged)
    Q_PROPERTY(QString lastSent READ lastSent NOTIFY statsChanged)
    Q_PROPERTY(QStringList logLines READ logLines NOTIFY logChanged)

    Q_PROPERTY(bool startWithWindows READ startWithWindows WRITE setStartWithWindows NOTIFY settingsChanged)
    Q_PROPERTY(bool startMinimized READ startMinimized WRITE setStartMinimized NOTIFY settingsChanged)
    Q_PROPERTY(bool keepScreenOn READ keepScreenOn WRITE setKeepScreenOn NOTIFY settingsChanged)
    Q_PROPERTY(bool closeToTray READ closeToTray WRITE setCloseToTray NOTIFY settingsChanged)
    Q_PROPERTY(bool sendPcTime READ sendPcTime WRITE setSendPcTime NOTIFY settingsChanged)
    Q_PROPERTY(int uploadPercent READ uploadPercent NOTIFY uploadChanged)
    Q_PROPERTY(bool hasTray READ hasTray CONSTANT)

    Q_PROPERTY(ShortcutList *shortcuts READ shortcuts CONSTANT)
    Q_PROPERTY(AlarmList *alarms READ alarms CONSTANT)

public:
    explicit Backend(bool hasTray, QObject *parent = nullptr);

    int transport() const { return value("transport", 0).toInt(); }
    bool connected() const { return m_ready; }
    QString statusText() const { return m_status; }
    QString address() const { return value("address", QStringLiteral("deckclock.local")).toString(); }
    QString token() const { return value("token", QString()).toString(); }
    QStringList devices() const { return m_ble.names(); }
    int deviceIndex() const { return m_deviceIndex; }
    void setDeviceIndex(int index) { m_deviceIndex = index; }
    bool ringing() const { return m_ringingSlot >= 0; }
    bool autoConnect() const { return value("autoConnect", true).toBool(); }
    QString clockTime() const { return QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")); }
    QString nowPlaying() const { return m_music.summary(); }
    bool playing() const { return m_music.playing(); }
    int cpu() const { return m_stats.cpuLoad; }
    int gpu() const { return m_gpu.load; }
    int ram() const { return m_stats.ramLoad; }
    int disk() const { return m_stats.diskLoad; }
    QString lastSent() const { return m_lastSent; }
    QStringList logLines() const { return m_log; }
    bool startWithWindows() const;
    bool startMinimized() const { return value("startMinimized", false).toBool(); }
    bool keepScreenOn() const { return value("keepScreenOn", false).toBool(); }
    bool closeToTray() const { return value("closeToTray", true).toBool(); }
    bool sendPcTime() const { return value("sendPcTime", true).toBool(); }
    int uploadPercent() const { return m_uploadPercent; }
    bool hasTray() const { return m_hasTray; }
    ShortcutList *shortcuts() { return &m_shortcuts; }
    AlarmList *alarms() { return &m_alarms; }

    void setTransport(int transport);
    void setAddress(const QString &address) { store("address", address.trimmed()); }
    void setToken(const QString &token) { store("token", token.trimmed()); }
    void setAutoConnect(bool enabled) { store("autoConnect", enabled); }
    void setStartWithWindows(bool enabled);
    void setStartMinimized(bool enabled) { store("startMinimized", enabled); }
    void setKeepScreenOn(bool enabled);
    void setCloseToTray(bool enabled) { store("closeToTray", enabled); }
    void setSendPcTime(bool enabled) { store("sendPcTime", enabled); }

    Q_INVOKABLE void connectBoard();
    Q_INVOKABLE void stopAlarm();
    Q_INVOKABLE void disconnectBoard();
    Q_INVOKABLE void scan();
    Q_INVOKABLE void browseProgram(int row);
    Q_INVOKABLE void testShortcut(int row);
    Q_INVOKABLE void saveShortcuts();
    Q_INVOKABLE void chooseFirmware();
    Q_INVOKABLE void addAlarm() { m_alarms.add(); }
    Q_INVOKABLE void removeAlarm(int row) { m_alarms.remove(row); }

signals:
    void settingsChanged();
    void statusChanged();
    void statsChanged();
    void logChanged();
    void uploadChanged();
    void musicChanged();
    void devicesChanged();
    void ringingChanged();

private:
    QVariant value(const char *key, const QVariant &fallback) const;
    void store(const char *key, const QVariant &newValue);
    void openLink();
    void setStatus(const QString &text, bool ready);
    void addLog(const QString &line);
    void onReceived(const QStringList &fields);
    void onReady();
    void onTick();
    void sendTime();
    void sendStats();
    void sendTiles();
    void sendIfNew(const QStringList &fields);
    void setRinging(int slot);

    QSettings m_settings;
    BoardLink m_link;
    AlarmList m_alarms;
    ShortcutList m_shortcuts;
    FirmwareUpload m_upload;
    MusicFeed m_music;
    SystemStats m_stats;
    GpuStats m_gpu;
    CpuTemperature m_cpuTemperature;
    BleTerminal m_ble;
    int m_deviceIndex = 0;
    int m_ringingSlot = -1;
    QTimer m_tick;
    QTimer m_retry;
    QTimer m_handshake; // the clock must greet and accept the token in time
    QString m_status = QStringLiteral("Not connected");
    QString m_screen;
    QString m_lastSent = QStringLiteral("--");
    QStringList m_log;
    int m_uploadPercent = -1;
    QStringList m_lastStats; // last pc or gpu line, empty after a screen change
    QElapsedTimer m_statsAge;
    bool m_hasTray = false;
    bool m_ready = false;    // hello and auth done
    bool m_wanted = false;   // the user has not pressed Disconnect
};
