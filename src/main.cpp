#include <iostream>
#include <string>

#include <QApplication>

#include "gui/MainWindow.hpp"

#include <myocr/version.h>

int main(int argc, char* argv[])
{
    QApplication *app = new QApplication(argc, argv);
    app->setApplicationName(APP_NAME);
    app->setApplicationVersion(VERSION);
    app->setQuitOnLastWindowClosed(true);
    
    MainWindow w(APP_NAME, VERSION);
    w.showMaximized();
#ifdef Q_OS_MACOS
    const bool launchedFromTerminal = isatty(STDIN_FILENO) || isatty(STDOUT_FILENO) || isatty(STDERR_FILENO);
    if (launchedFromTerminal && app->platformName() == QStringLiteral("cocoa")
        && qEnvironmentVariableIsEmpty("QT_MAC_DISABLE_FOREGROUND_APPLICATION_TRANSFORM"))
    {
        QTimer::singleShot(0, &w,
                           [&w]
                           {
                               // Wait until the window and its menus have been registered with AppKit.
                               activateMacApplication();
                               if (auto* modal = QApplication::activeModalWidget())
                                   modal->activateWindow();
                               else
                                   w.activateWindow();
                           });
    }
#endif
    auto result = app->exec();

    _exit(result);
}
