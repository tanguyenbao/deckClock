#include "core_proto.h"

QByteArray core_proto_line(const QStringList &fields)
{
    QStringList clean;
    for (QString field : fields) {
        field.replace(u'\t', u' ').replace(u'\r', u' ').replace(u'\n', u' ');
        clean.append(field.normalized(QString::NormalizationForm_C));
    }
    return clean.join(u'\t').toUtf8() + '\n';
}

QStringList core_proto_fields(const QByteArray &line)
{
    QByteArray text = line;
    if (text.endsWith('\r'))
        text.chop(1);
    return QString::fromUtf8(text).split(u'\t');
}
