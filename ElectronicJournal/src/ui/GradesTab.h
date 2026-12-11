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
    /**
     * @class GradesTab
     * @brief Tab widget for assigning, viewing, filtering and deleting grades
     */
    class GradesTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager; ///< Reference to the journal manager

        QComboBox *student_combo = nullptr;      ///< Combo box for the student choice
        QComboBox *subject_combo = nullptr;      ///< Combo box for the subject choice
        QDoubleSpinBox *value_input = nullptr;   ///< Input for the grade value
        QDateEdit *date_input = nullptr;         ///< Input for the grade date
        QLineEdit *search_input = nullptr;       ///< Input for the search query
        QTableWidget *table = nullptr;           ///< Table with all grades

        /**
         * @brief Builds the tab layout and connects signals
         */
        void setup_ui();

    private slots:
        /**
         * @brief Adds a new grade
         */
        void on_add();

        /**
         * @brief Deletes the selected grade
         */
        void on_delete();

    public:
        /**
         * @brief Constructs the tab and fills it with data
         * @param journal_manager Reference to the JournalManager instance
         * @param parent Optional parent widget
         */
        explicit GradesTab(JournalManager &journal_manager, QWidget *parent = nullptr);

        /**
         * @brief Reloads grades from the journal manager
         */
        void refresh();

    signals:
        /**
         * @brief Emitted when the grade data changes
         */
        void data_changed();

        /**
         * @brief Emitted to show a message in the status bar
         * @param text Message text
         */
        void status_message(const QString &text);
    };
}