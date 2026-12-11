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
    /**
     * @class SubjectsTab
     * @brief Tab widget for managing subjects (add, edit, delete, search)
     */
    class SubjectsTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager; ///< Reference to the journal manager

        QLineEdit *name_input = nullptr;   ///< Input for the subject name
        QSpinBox *hours_input = nullptr;   ///< Input for the subject hours
        QLineEdit *search_input = nullptr; ///< Input for the search query
        QTableWidget *table = nullptr;     ///< Table with all subjects

        /**
         * @brief Builds the tab layout and connects signals
         */
        void setup_ui();

    private slots:
        /**
         * @brief Adds a new subject
         */
        void on_add();

        /**
         * @brief Updates the selected subject
         */
        void on_edit();

        /**
         * @brief Deletes the selected subject
         */
        void on_delete();

    public:
        /**
         * @brief Constructs the tab and fills it with data
         * @param journal_manager Reference to the JournalManager instance
         * @param parent Optional parent widget
         */
        explicit SubjectsTab(JournalManager &journal_manager, QWidget *parent = nullptr);

        /**
         * @brief Reloads subjects from the journal manager
         */
        void refresh();

    signals:
        /**
         * @brief Emitted when the subject data changes
         */
        void data_changed();

        /**
         * @brief Emitted to show a message in the status bar
         * @param text Message text
         */
        void status_message(const QString &text);
    };
}