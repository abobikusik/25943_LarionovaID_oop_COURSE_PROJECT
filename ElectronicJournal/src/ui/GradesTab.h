/**
 * @file GradesTab.h
 * @brief Widget for assigning, viewing, filtering, and deleting grades
 */

#pragma once

#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "core/JournalManager.h"

namespace journal::ui
{
    class GradesTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager;

        QComboBox *student_combo = nullptr;
        QComboBox *subject_combo = nullptr;
        QDoubleSpinBox *value_input = nullptr;
        QDateEdit *date_input = nullptr;
        QLineEdit *search_input = nullptr;
        QTableWidget *table = nullptr;

        void setup_ui();

    private slots:
        void on_add();
        void on_delete();

    public:
        explicit GradesTab(JournalManager &journal_manager, QWidget *parent = nullptr);
        void refresh();

    signals:
        void data_changed();
        void status_message(const QString &text);
    };
}