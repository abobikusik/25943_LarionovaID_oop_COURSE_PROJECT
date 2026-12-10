/**
 * @file SubjectsTab.h
 * @brief Widget for managing subjects (add, edit, delete, search)
 */

#pragma once

#include <QLineEdit>
#include <QSpinBox>
#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "core/JournalManager.h"

namespace journal::ui
{
    class SubjectsTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager;

        QLineEdit *name_input = nullptr;
        QSpinBox *hours_input = nullptr;
        QLineEdit *search_input = nullptr;
        QTableWidget *table = nullptr;

        void setup_ui();

    private slots:
        void on_add();
        void on_edit();
        void on_delete();

    public:
        explicit SubjectsTab(JournalManager &journal_manager, QWidget *parent = nullptr);
        void refresh();

    signals:
        void data_changed();
        void status_message(const QString &text);
    };
}