#include "alarm_list.h"

#include <algorithm>

AlarmList::AlarmList(QObject *parent) : QAbstractListModel(parent)
{
    m_sendTimer.setSingleShot(true);
    m_sendTimer.setInterval(500);
    connect(&m_sendTimer, &QTimer::timeout, this, &AlarmList::sendChanged);
}

int AlarmList::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : count();
}

QVariant AlarmList::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= count())
        return {};
    const Alarm &alarm = m_alarms.at(index.row());
    switch (role) {
    case HourRole: return alarm.hour;
    case MinuteRole: return alarm.minute;
    case LabelRole: return alarm.label;
    case DaysRole: return alarm.days;
    case ActiveRole: return alarm.active;
    default: return {};
    }
}

QHash<int, QByteArray> AlarmList::roleNames() const
{
    return {{HourRole, "hour"}, {MinuteRole, "minute"}, {LabelRole, "label"},
            {DaysRole, "days"}, {ActiveRole, "active"}};
}

void AlarmList::setProperty(int row, const QString &name, const QVariant &value)
{
    if (row < 0 || row >= count())
        return;
    Alarm &alarm = m_alarms[row];
    if (name == u"hour")
        alarm.hour = std::clamp(value.toInt(), 0, 23);
    else if (name == u"minute")
        alarm.minute = std::clamp(value.toInt(), 0, 59);
    else if (name == u"label")
        alarm.label = value.toString();
    else if (name == u"days")
        alarm.days = value.toInt() & 0x7F;
    else if (name == u"active")
        alarm.active = value.toBool();
    else
        return;
    emit dataChanged(index(row), index(row));
    if (!m_changedSlots.contains(alarm.slot))
        m_changedSlots.append(alarm.slot);
    m_sendTimer.start();
}

void AlarmList::add()
{
    if (count() >= Limit)
        return;
    int slot = 0;
    while (std::any_of(m_alarms.cbegin(), m_alarms.cend(), [slot](const Alarm &a) { return a.slot == slot; }))
        ++slot;
    Alarm alarm;
    alarm.slot = slot;
    alarm.label = QStringLiteral("New alarm");
    beginInsertRows({}, count(), count());
    m_alarms.append(alarm);
    endInsertRows();
    emit countChanged();
    m_changedSlots.append(slot);
    sendChanged();
}

void AlarmList::remove(int row)
{
    if (row < 0 || row >= count())
        return;
    const int slot = m_alarms.at(row).slot;
    beginRemoveRows({}, row, row);
    m_alarms.removeAt(row);
    endRemoveRows();
    emit countChanged();
    m_changedSlots.removeAll(slot);
    emit command({QStringLiteral("alarm_del"), QString::number(slot)});
}

void AlarmList::sendChanged()
{
    for (const Alarm &alarm : std::as_const(m_alarms)) {
        if (!m_changedSlots.contains(alarm.slot))
            continue;
        const QString time = QStringLiteral("%1:%2").arg(alarm.hour, 2, 10, QLatin1Char('0'))
                                 .arg(alarm.minute, 2, 10, QLatin1Char('0'));
        emit command({QStringLiteral("alarm_set"), QString::number(alarm.slot), time,
                      QString::number(alarm.days), alarm.active ? QStringLiteral("1") : QStringLiteral("0"),
                      alarm.label});
    }
    m_changedSlots.clear();
}

void AlarmList::handle(const QStringList &fields)
{
    const QString &verb = fields.first();
    if (verb == u"alarm_begin") {
        m_incoming.clear();
    } else if (verb == u"alarm" && fields.size() == 6 && m_incoming.size() < Limit) {
        Alarm alarm;
        alarm.slot = fields[1].toInt();
        alarm.hour = std::clamp(fields[2].section(u':', 0, 0).toInt(), 0, 23);
        alarm.minute = std::clamp(fields[2].section(u':', 1, 1).toInt(), 0, 59);
        alarm.days = fields[3].toInt() & 0x7F;
        alarm.active = fields[4] == u"1";
        alarm.label = fields[5];
        m_incoming.append(alarm);
    } else if (verb == u"alarm_end") {
        if (!m_changedSlots.isEmpty())
            return; // an edit is waiting; the clock sends the list again after it
        const bool sameRows = std::equal(m_alarms.cbegin(), m_alarms.cend(), m_incoming.cbegin(), m_incoming.cend(),
                                         [](const Alarm &a, const Alarm &b) { return a.slot == b.slot; });
        if (sameRows) { // update in place so the edited row keeps its focus
            m_alarms = m_incoming;
            if (count() > 0)
                emit dataChanged(index(0), index(count() - 1));
        } else {
            beginResetModel();
            m_alarms = m_incoming;
            endResetModel();
            emit countChanged();
        }
    }
}
