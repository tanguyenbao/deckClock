#include "shortcut_list.h"

#include <QFileIconProvider>
#include <QFileInfo>
#include <QIcon>
#include <QImage>
#include <QProcess>
#include <QSettings>

#include <shlobj.h>

namespace {
constexpr int IconSide = 48;
constexpr int ChunkBytes = 960;

// A Store app is started as "explorer.exe shell:AppsFolder\<id>", so the program file
// only has Explorer's picture: ask Windows for the picture of the app itself.
QImage shortcut_shell_icon(const QString &shellName)
{
    IShellItemImageFactory *factory = nullptr;
    if (FAILED(SHCreateItemFromParsingName(reinterpret_cast<const wchar_t *>(shellName.utf16()), nullptr,
                                           IID_PPV_ARGS(&factory))))
        return {};
    HBITMAP bitmap = nullptr;
    const HRESULT result = factory->GetImage(SIZE{IconSide, IconSide}, SIIGBF_ICONONLY, &bitmap);
    factory->Release();
    if (FAILED(result))
        return {};

    // read the pixels here: QImage::fromHBITMAP() may drop the transparency
    BITMAP size{};
    GetObjectW(bitmap, sizeof(size), &size);
    QImage image(size.bmWidth, size.bmHeight, QImage::Format_ARGB32_Premultiplied);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size.bmWidth;
    info.bmiHeader.biHeight = -size.bmHeight; // top row first
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    const HDC screen = GetDC(nullptr);
    const int lines = image.isNull() ? 0
                                     : GetDIBits(screen, bitmap, 0, size.bmHeight, image.bits(), &info, DIB_RGB_COLORS);
    ReleaseDC(nullptr, screen);
    DeleteObject(bitmap);
    return lines == size.bmHeight ? image : QImage();
}

// LVGL RGB565A8: the colour plane, then the alpha plane.
QByteArray shortcut_icon_bytes(const QString &program, const QString &arguments)
{
    const QStringList parts = QProcess::splitCommand(arguments);
    QImage source;
    if (parts.size() == 1 && parts.first().startsWith(u"shell:AppsFolder\\", Qt::CaseInsensitive))
        source = shortcut_shell_icon(parts.first());
    if (source.isNull())
        source = QFileIconProvider().icon(QFileInfo(program)).pixmap(IconSide, IconSide).toImage();
    const QImage image = source
                             .scaled(IconSide, IconSide, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                             .convertToFormat(QImage::Format_ARGB32);
    if (image.isNull())
        return {};
    QByteArray colour;
    QByteArray alpha;
    for (int y = 0; y < IconSide; ++y) {
        for (int x = 0; x < IconSide; ++x) {
            const QRgb pixel = image.pixel(x, y);
            const quint16 value = quint16(((qRed(pixel) >> 3) << 11) | ((qGreen(pixel) >> 2) << 5) | (qBlue(pixel) >> 3));
            colour.append(char(value & 0xFF));
            colour.append(char(value >> 8));
            alpha.append(char(qAlpha(pixel)));
        }
    }
    return colour + alpha;
}
}

ShortcutList::ShortcutList(QObject *parent) : QAbstractListModel(parent)
{
    m_tiles.resize(Tiles);
    QSettings settings;
    const int saved = settings.beginReadArray(QStringLiteral("shortcuts"));
    for (int i = 0; i < saved && i < Tiles; ++i) {
        settings.setArrayIndex(i);
        m_tiles[i] = {settings.value(QStringLiteral("label")).toString(),
                      settings.value(QStringLiteral("program")).toString(),
                      settings.value(QStringLiteral("arguments")).toString()};
    }
    settings.endArray();
}

int ShortcutList::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : Tiles;
}

QVariant ShortcutList::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= Tiles)
        return {};
    const Tile &tile = m_tiles.at(index.row());
    switch (role) {
    case LabelRole: return tile.label;
    case ProgramRole: return tile.program;
    case ArgumentsRole: return tile.arguments;
    default: return {};
    }
}

QHash<int, QByteArray> ShortcutList::roleNames() const
{
    return {{LabelRole, "label"}, {ProgramRole, "program"}, {ArgumentsRole, "arguments"}};
}

void ShortcutList::setProperty(int row, const QString &name, const QVariant &value)
{
    if (row < 0 || row >= Tiles)
        return;
    Tile &tile = m_tiles[row];
    if (name == u"label")
        tile.label = value.toString();
    else if (name == u"program")
        tile.program = value.toString();
    else if (name == u"arguments")
        tile.arguments = value.toString();
    else
        return;
    emit dataChanged(index(row), index(row));
}

void ShortcutList::save() const
{
    QSettings settings;
    settings.beginWriteArray(QStringLiteral("shortcuts"), Tiles);
    for (int i = 0; i < Tiles; ++i) {
        settings.setArrayIndex(i);
        settings.setValue(QStringLiteral("label"), m_tiles[i].label);
        settings.setValue(QStringLiteral("program"), m_tiles[i].program);
        settings.setValue(QStringLiteral("arguments"), m_tiles[i].arguments);
    }
    settings.endArray();
}

bool ShortcutList::launch(int row) const
{
    if (row < 0 || row >= Tiles || m_tiles[row].program.isEmpty())
        return false;
    return QProcess::startDetached(m_tiles[row].program, QProcess::splitCommand(m_tiles[row].arguments),
                                   QFileInfo(m_tiles[row].program).absolutePath());
}

QList<QStringList> ShortcutList::tileLines() const
{
    QList<QStringList> lines;
    for (int i = 0; i < Tiles; ++i) {
        const Tile &tile = m_tiles[i];
        const QString slot = QString::number(i);
        lines.append({QStringLiteral("tile"), slot, slot, tile.label}); // the id is the slot number
        if (tile.program.isEmpty())
            continue;
        const QByteArray bytes = shortcut_icon_bytes(tile.program, tile.arguments);
        if (bytes.isEmpty())
            continue;
        lines.append({QStringLiteral("icon_begin"), slot});
        for (qsizetype at = 0; at < bytes.size(); at += ChunkBytes)
            lines.append({QStringLiteral("icon_data"), QString::fromLatin1(bytes.mid(at, ChunkBytes).toBase64())});
        lines.append({QStringLiteral("icon_end")});
    }
    return lines;
}
