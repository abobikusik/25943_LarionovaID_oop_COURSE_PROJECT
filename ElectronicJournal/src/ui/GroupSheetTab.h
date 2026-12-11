/**
 * @file GroupSheetTab.h
 * @brief Widget for displaying group grade sheets by group and subject
 */

#pragma once

#include <QComboBox>
#include <QTableWidget>
#include <QWidget>

#include "core/JournalManager.h"

namespace journal::ui
{
    /**
     * @class GroupSheetTab
     * @brief Tab widget for showing group grade sheets by group and subject
     */
    class GroupSheetTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager; ///< Reference to the journal manager

        QComboBox *group_combo = nullptr;   ///< Combo box for the group choice
        QComboBox *subject_combo = nullptr; ///< Combo box for the subject choice
        QTableWidget *table = nullptr;      ///< Table with the group sheet

        /**
         * @brief Builds the tab layout and connects signals
         */
        void setup_ui();

        /**
         * @brief Rebuilds the table for the selected group and subject
         */
        void refresh_table();

    public:
        /**
         * @brief Constructs the tab and fills it with data
         * @param journal_manager Reference to the JournalManager instance
         * @param parent Optional parent widget
         */
        explicit GroupSheetTab(JournalManager &journal_manager, QWidget *parent = nullptr);

        /**
         * @brief Reloads groups, subjects and the table
         */
        void refresh();
    };
}