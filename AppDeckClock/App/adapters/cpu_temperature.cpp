#include "cpu_temperature.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QUrl>
#include <QtMath>

namespace {
// The "CPU Package" row (else the first) under Temperatures of the CPU node.
int cpu_temperature_find(const QJsonObject &node, bool inCpu, bool inTemperatures)
{
    const QString text = node.value(QStringLiteral("Text")).toString();
    inCpu = inCpu || node.value(QStringLiteral("ImageURL")).toString().endsWith(QStringLiteral("cpu.png"));
    inTemperatures = inTemperatures || (inCpu && text == u"Temperatures");
    const QJsonArray children = node.value(QStringLiteral("Children")).toArray();

    if (inTemperatures && children.isEmpty()) {
        QString value = node.value(QStringLiteral("Value")).toString().section(u' ', 0, 0);
        bool ok = false;
        const double degrees = value.replace(u',', u'.').toDouble(&ok);
        return ok ? qRound(degrees) : -1;
    }
    int first = -1;
    for (const QJsonValue &child : children) {
        const QJsonObject object = child.toObject();
        const int degrees = cpu_temperature_find(object, inCpu, inTemperatures);
        if (degrees < 0)
            continue;
        if (object.value(QStringLiteral("Text")).toString() == u"CPU Package")
            return degrees;
        if (first < 0)
            first = degrees;
    }
    return first;
}
}

CpuTemperature::CpuTemperature(QObject *parent) : QObject(parent)
{
    m_network.setTransferTimeout(2000);
}

void CpuTemperature::request()
{
    if (m_waiting)
        return;
    m_waiting = true;
    QNetworkReply *reply = m_network.get(QNetworkRequest(QUrl(QStringLiteral("http://127.0.0.1:8085/data.json"))));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        m_waiting = false;
        m_degrees = reply->error() == QNetworkReply::NoError
                        ? cpu_temperature_find(QJsonDocument::fromJson(reply->readAll()).object(), false, false)
                        : -1;
        reply->deleteLater();
    });
}
