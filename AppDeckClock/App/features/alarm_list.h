// The clock's 8 alarms as a QML model. The clock is the owner of the data.
#pragma once
#include <QAbstractListModel>
#include <QHash>
#include <QList>
#include <QStringList>
#include <QTimer>

class AlarmList : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
public:
    static constexpr int Limit = 8;
    enum Role { HourRole = Qt::UserRole + 1, MinuteRole, LabelRole, DaysRole, ActiveRole };

    explicit AlarmList(QObject *parent = nullptr);
    int count() const { return int(m_alarms.size()); }
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void setProperty(int row, const QString &name, const QVariant &value);
    void add();
    void remove(int row);
    void handle(const QStringList &fields); // alarm_begin, alarm, alarm_end

signals:
    void countChanged();
    void command(const QStringList &fields); // line to send to the clock

private:
    struct Alarm {
        int slot = 0;
        int hour = 8;
        int minute = 0;
        int days = 0x3E; // bit 0 = Sunday
        bool active = true;
        QString label;
    };

    void sendChanged();

    QList<Alarm> m_alarms;
    QList<Alarm> m_incoming;
    QList<int> m_changedSlots;
    QTimer m_sendTimer; // one line per burst of edits, not one per keystroke
};
