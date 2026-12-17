// TCP client of the clock: bytes in, protocol fields out.
#pragma once
#include <QObject>
#include <QStringList>
#include <QTcpSocket>

class BoardLink : public QObject
{
    Q_OBJECT
public:
    static constexpr quint16 Port = 3333;

    explicit BoardLink(QObject *parent = nullptr);
    void open(const QString &host);      // drops any current connection first
    void close();
    bool isOpen() const;
    QString peerAddress() const;
    void send(const QStringList &fields); // ignored while not connected

signals:
    void opened();
    void closed(const QString &reason);
    void received(const QStringList &fields);
    void sent(const QStringList &fields);

private:
    void readLines();

    QTcpSocket m_socket;
    QByteArray m_buffer;
};
