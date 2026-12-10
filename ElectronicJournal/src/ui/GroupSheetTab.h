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
    class GroupSheetTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager;

        QComboBox *group_combo = nullptr;
        QComboBox *subject_combo = nullptr;
        QTableWidget *table = nullptr;

        void setup_ui();
        void refresh_table();

    public:
        explicit GroupSheetTab(JournalManager &journal_manager, QWidget *parent = nullptr);
        void refresh();
    };
}