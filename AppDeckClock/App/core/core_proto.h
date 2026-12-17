// proto_link version 3 line codec. See .document/pc_protocol_v3.md.
#pragma once
#include <QByteArray>
#include <QString>
#include <QStringList>

// Join fields with TAB and add LF; TAB, CR and LF inside a field become spaces.
QByteArray core_proto_line(const QStringList &fields);
// Split one received line (without LF) into its fields.
QStringList core_proto_fields(const QByteArray &line);
