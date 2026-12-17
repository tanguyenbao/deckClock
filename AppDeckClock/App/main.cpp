#include <QAction>
#include <QApplication>
#include <QMenu>
#include <QPainter>
#include <QPixmap>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSystemTrayIcon>

#include "backend.h"

static QIcon main_tray_icon()
{
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QColor(QStringLiteral("#eceef1")));
    painter.setPen(QPen(QColor(QStringLiteral("#0c0d10")), 3));
    painter.drawEllipse(2, 2, 28, 28);
    painter.drawLine(16, 16, 16, 7);
    painter.drawLine(16, 16, 22, 19);
    painter.end();
    return QIcon(pixmap);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv); // tray icon and file dialogs need widgets
    QApplication::setOrganizationName(QStringLiteral("DeckClock"));
    QApplication::setApplicationName(QStringLiteral("DeckClock PC Link"));
    QApplication::setQuitOnLastWindowClosed(false);
    app.setWindowIcon(main_tray_icon());

    const bool hasTray = QSystemTrayIcon::isSystemTrayAvailable();
    Backend backend(hasTray);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.setInitialProperties({{QStringLiteral("backend"), QVariant::fromValue(&backend)},
                                 {QStringLiteral("visible"), !(hasTray && backend.startMinimized())}});
    engine.loadFromModule("App", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;

    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    const auto showWindow = [window] {
        window->showNormal();
        window->raise();
        window->requestActivate();
    };

    QMenu menu;
    QObject::connect(menu.addAction(QStringLiteral("Open")), &QAction::triggered, &app, showWindow);
    QAction *stopAlarm = menu.addAction(QStringLiteral("Stop alarm"));
    stopAlarm->setVisible(false);
    QObject::connect(stopAlarm, &QAction::triggered, &backend, &Backend::stopAlarm);
    QObject::connect(&backend, &Backend::ringingChanged, stopAlarm,
                     [stopAlarm, &backend] { stopAlarm->setVisible(backend.ringing()); });
    QObject::connect(menu.addAction(QStringLiteral("Quit")), &QAction::triggered, &app, &QApplication::quit);
    QSystemTrayIcon tray(main_tray_icon());
    tray.setToolTip(QApplication::applicationName());
    tray.setContextMenu(&menu);
    QObject::connect(&tray, &QSystemTrayIcon::activated, &app, [showWindow](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick)
            showWindow();
    });
    if (hasTray)
        tray.show();

    return QApplication::exec();
}
