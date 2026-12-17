#include "ble_terminal.h"

#include <QBluetoothUuid>
#include <QLowEnergyCharacteristic>
#include <QLowEnergyDescriptor>

namespace {
const QBluetoothUuid ServiceUuid(QUuid::fromString(QLatin1StringView("6e400001-b5a3-f393-e0a9-e50e24dcca9e")));
const QBluetoothUuid ReceiveUuid(QUuid::fromString(QLatin1StringView("6e400002-b5a3-f393-e0a9-e50e24dcca9e")));  // to the clock
const QBluetoothUuid TransmitUuid(QUuid::fromString(QLatin1StringView("6e400003-b5a3-f393-e0a9-e50e24dcca9e"))); // from the clock
constexpr int ScanMs = 8000;
constexpr int AnswerMs = 15000;
}

BleTerminal::BleTerminal(QObject *parent) : QObject(parent)
{
    m_discovery.setLowEnergyDiscoveryTimeout(ScanMs);
    connect(&m_discovery, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered, this,
            [this](const QBluetoothDeviceInfo &info) {
                if (!info.name().startsWith(u"DeckClock"))
                    return;
                for (const QBluetoothDeviceInfo &known : std::as_const(m_devices)) {
                    if (known.name() == info.name())
                        return;
                }
                m_devices.append(info);
                emit namesChanged();
            });
    connect(&m_discovery, &QBluetoothDeviceDiscoveryAgent::finished, this, [this] {
        emit status(m_devices.isEmpty() ? QStringLiteral("No DeckClock found (is it in Bluetooth mode?)")
                                        : QStringLiteral("Scan done"));
    });
    connect(&m_discovery, &QBluetoothDeviceDiscoveryAgent::errorOccurred, this,
            [this] { emit status(QStringLiteral("Bluetooth: ") + m_discovery.errorString()); });

    m_timeout.setSingleShot(true);
    connect(&m_timeout, &QTimer::timeout, this, [this] { fail(QStringLiteral("the clock did not answer")); });
}

void BleTerminal::scan()
{
    close();
    m_devices.clear();
    emit namesChanged();
    emit status(QStringLiteral("Scanning..."));
    m_discovery.start(QBluetoothDeviceDiscoveryAgent::LowEnergyMethod);
}

QStringList BleTerminal::names() const
{
    QStringList names;
    for (const QBluetoothDeviceInfo &info : m_devices)
        names.append(info.name());
    return names;
}

void BleTerminal::readToken(int index)
{
    if (index < 0 || index >= m_devices.size()) {
        emit status(QStringLiteral("Scan first"));
        return;
    }
    close();
    m_discovery.stop();
    m_controller.reset(QLowEnergyController::createCentral(m_devices.at(index)));
    connect(m_controller.get(), &QLowEnergyController::connected, this,
            [this] { m_controller->discoverServices(); });
    connect(m_controller.get(), &QLowEnergyController::discoveryFinished, this, &BleTerminal::openService);
    connect(m_controller.get(), &QLowEnergyController::errorOccurred, this,
            [this] { fail(m_controller->errorString()); });
    emit status(QStringLiteral("Connecting by Bluetooth..."));
    m_timeout.start(AnswerMs);
    m_controller->connectToDevice();
}

void BleTerminal::openService()
{
    m_service.reset(m_controller->createServiceObject(ServiceUuid));
    if (!m_service) {
        fail(QStringLiteral("no terminal service"));
        return;
    }
    connect(m_service.get(), &QLowEnergyService::errorOccurred, this,
            [this] { fail(QStringLiteral("pair the clock in Windows Bluetooth settings first")); });
    connect(m_service.get(), &QLowEnergyService::characteristicChanged, this,
            [this](const QLowEnergyCharacteristic &, const QByteArray &data) { readLines(data); });
    connect(m_service.get(), &QLowEnergyService::stateChanged, this, [this](QLowEnergyService::ServiceState state) {
        if (state != QLowEnergyService::RemoteServiceDiscovered)
            return;
        const auto transmit = m_service->characteristic(TransmitUuid);
        const auto receive = m_service->characteristic(ReceiveUuid);
        const auto notify = transmit.descriptor(QBluetoothUuid::DescriptorType::ClientCharacteristicConfiguration);
        if (!receive.isValid() || !notify.isValid()) {
            fail(QStringLiteral("terminal characteristics missing"));
            return;
        }
        m_service->writeDescriptor(notify, QLowEnergyCharacteristic::CCCDEnableNotification);
        m_service->writeCharacteristic(receive, QByteArrayLiteral("token\n"));
    });
    m_service->discoverDetails();
}

void BleTerminal::readLines(const QByteArray &data)
{
    m_buffer += data;
    qsizetype end = 0;
    while ((end = m_buffer.indexOf('\n')) >= 0) {
        const QByteArray line = m_buffer.left(end).trimmed();
        m_buffer.remove(0, end + 1);
        if (line.startsWith("token ")) {
            const QString token = QString::fromLatin1(line.mid(6));
            close();
            emit tokenRead(token);
            return;
        }
    }
}

void BleTerminal::fail(const QString &reason)
{
    close();
    emit status(QStringLiteral("Bluetooth: ") + reason);
}

void BleTerminal::close()
{
    m_timeout.stop();
    m_buffer.clear();
    // deleteLater: this may run inside one of their own signals
    if (m_service) {
        m_service->disconnect(this);
        m_service.release()->deleteLater();
    }
    if (m_controller) {
        m_controller->disconnect(this);
        m_controller->disconnectFromDevice();
        m_controller.release()->deleteLater();
    }
}
