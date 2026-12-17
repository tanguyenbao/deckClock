// The clock's BLE terminal (Nordic UART): find clocks and read the TCP token.
#pragma once
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothDeviceInfo>
#include <QList>
#include <QLowEnergyController>
#include <QLowEnergyService>
#include <QObject>
#include <QStringList>
#include <QTimer>
#include <memory>

class BleTerminal : public QObject
{
    Q_OBJECT
public:
    explicit BleTerminal(QObject *parent = nullptr);
    void scan();
    QStringList names() const;
    void readToken(int index); // connect, ask "token", disconnect
    void close();

signals:
    void namesChanged();
    void status(const QString &text);
    void tokenRead(const QString &token);

private:
    void openService();
    void readLines(const QByteArray &data);
    void fail(const QString &reason);

    QBluetoothDeviceDiscoveryAgent m_discovery;
    QList<QBluetoothDeviceInfo> m_devices;
    std::unique_ptr<QLowEnergyController> m_controller;
    std::unique_ptr<QLowEnergyService> m_service;
    QByteArray m_buffer;
    QTimer m_timeout;
};
