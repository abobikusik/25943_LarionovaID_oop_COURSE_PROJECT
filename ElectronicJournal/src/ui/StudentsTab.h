/**
 * @file StudentsTab.h
 * @brief Widget for managing students (add, edit, delete, search)
 */

#pragma once

#include <QComboBox>
#include <QLineEdit>
#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "core/JournalManager.h"

namespace journal::ui
{
    /**
     * @class StudentsTab
     * @brief Tab widget for managing students (add, edit, delete, search)
     */
    class StudentsTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager; ///< Reference to the journal manager

        QLineEdit *name_input = nullptr;     ///< Input for the student name
        QComboBox *group_input = nullptr;    ///< Input for the student group
        QLineEdit *search_input = nullptr;   ///< Input for the search query
        QTableWidget *table = nullptr;       ///< Table with all students

        /**
         * @brief Builds the tab layout and connects signals
         */
        void setup_ui();

    private slots:
        /**
         * @brief Adds a new student
         */
        void on_add();

        /**
         * @brief Updates the selected student
         */
        void on_edit();

        /**
         * @brief Deletes the selected student
         */
        void on_delete();

    public:
        /**
         * @brief Constructs the tab and fills it with data
         * @param journal_manager Reference to the JournalManager instance
         * @param parent Optional parent widget
         */
        explicit StudentsTab(JournalManager &journal_manager, QWidget *parent = nullptr);

        /**
         * @brief Reloads students from the journal manager
         */
        void refresh();

    signals:
        /**
         * @brief Emitted when the student data changes
         */
        void data_changed();

        /**
         * @brief Emitted to show a message in the status bar
         * @param text Message text
         */
        void status_message(const QString &text);
    };
}