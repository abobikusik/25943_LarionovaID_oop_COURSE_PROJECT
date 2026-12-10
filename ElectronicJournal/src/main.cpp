/**
 * @file main.cpp
 * @brief Application entry point for the Electronic Journal GUI
 */

#include <cstdlib>

#include <QApplication>
#include <QStyleFactory>

#include "core/JournalManager.h"
#include "storage/JsonStorage.h"
#include "ui/MainWindow.h"

int main(int argc, char *argv[])
{
#ifndef _WIN32
    // Clear Snap environment variables on Ubuntu to prevent GLib-GIO crashes
    unsetenv("GTK_PATH");
    unsetenv("GIO_MODULE_DIR");
    unsetenv("GSETTINGS_SCHEMA_DIR");
    setenv("XDG_DATA_DIRS", "/usr/local/share:/usr/share", 1);
    setenv("QT_QPA_PLATFORMTHEME", "generic", 1);
#endif

    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));

    journal::JournalManager manager;
    journal::JsonStorage storage;

    journal::ui::MainWindow window(manager, storage, "journal_data.json");
    window.show();

    return app.exec();
}