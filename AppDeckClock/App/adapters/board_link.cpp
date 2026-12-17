#include "board_link.h"
#include "core_proto.h"

#include <winsock2.h>
#include <mstcpip.h>

namespace {
constexpr unsigned KeepAliveIdleMs = 5000;
constexpr unsigned KeepAliveIntervalMs = 1000; // Windows gives up after 10 unanswered probes

// Data goes only on events, so a clock that reboots or leaves the network would go
// unnoticed. TCP keep-alive asks on its own, without protocol traffic.
void board_link_watch(qintptr descriptor)
{
    tcp_keepalive settings{1, KeepAliveIdleMs, KeepAliveIntervalMs};
    DWORD returned = 0;
    WSAIoctl(static_cast<SOCKET>(descriptor), SIO_KEEPALIVE_VALS, &settings, sizeof(settings), nullptr, 0,
             &returned, nullptr, nullptr);
}
}

BoardLink::BoardLink(QObject *parent) : QObject(parent)
{
    connect(&m_socket, &QTcpSocket::connected, this, [this] {
        board_link_watch(m_socket.socketDescriptor());
        emit opened();
    });
    connect(&m_socket, &QTcpSocket::readyRead, this, &BoardLink::readLines);
    connect(&m_socket, &QTcpSocket::disconnected, this, [this] { emit closed(QString()); });
    connect(&m_socket, &QTcpSocket::errorOccurred, this, [this] {
        if (m_socket.state() != QAbstractSocket::ConnectedState)
            emit closed(m_socket.errorString());
    });
}

void BoardLink::open(const QString &host)
{
    close();
    m_socket.connectToHost(host, Port);
}

void BoardLink::close()
{
    m_buffer.clear();
    m_socket.abort();
}

bool BoardLink::isOpen() const
{
    return m_socket.state() == QAbstractSocket::ConnectedState;
}

QString BoardLink::peerAddress() const
{
    return m_socket.peerAddress().toString();
}

void BoardLink::send(const QStringList &fields)
{
    if (!isOpen())
        return;
    m_socket.write(core_proto_line(fields));
    emit sent(fields);
}

void BoardLink::readLines()
{
    m_buffer += m_socket.readAll();
    qsizetype end = 0;
    while ((end = m_buffer.indexOf('\n')) >= 0) {
        const QByteArray line = m_buffer.left(end);
        m_buffer.remove(0, end + 1);
        if (!line.isEmpty())
            emit received(core_proto_fields(line));
    }
    if (m_buffer.size() > 4096)
        m_buffer.clear(); // not our protocol
}
