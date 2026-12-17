// The 7 Quick Launch tiles: stored on this PC, sent to the clock, launched on request.
#pragma once
#include <QAbstractListModel>
#include <QList>
#include <QStringList>

class ShortcutList : public QAbstractListModel
{
    Q_OBJECT
public:
    static constexpr int Tiles = 7;
    enum Role { LabelRole = Qt::UserRole + 1, ProgramRole, ArgumentsRole };

    explicit ShortcutList(QObject *parent = nullptr); // loads the saved tiles
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void setProperty(int row, const QString &name, const QVariant &value);
    void save() const;
    bool launch(int row) const;
    QList<QStringList> tileLines() const; // tile and icon_* lines for the clock

private:
    struct Tile {
        QString label;
        QString program;
        QString arguments;
    };

    QList<Tile> m_tiles;
};
