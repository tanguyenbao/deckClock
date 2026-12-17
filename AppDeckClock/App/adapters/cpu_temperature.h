// CPU temperature from LibreHardwareMonitor's web server (Options > Remote Web
// Server, port 8085). LibreHardwareMonitor itself must run as administrator.
#pragma once
#include <QNetworkAccessManager>
#include <QObject>

class CpuTemperature : public QObject
{
    Q_OBJECT
public:
    explicit CpuTemperature(QObject *parent = nullptr);
    int degrees() const { return m_degrees; } // -1 while unknown
    void request();                           // the answer arrives later

private:
    QNetworkAccessManager m_network;
    int m_degrees = -1;
    bool m_waiting = false;
};
