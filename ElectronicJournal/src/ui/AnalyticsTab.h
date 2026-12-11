/**
 * @file AnalyticsTab.h
 * @brief Widget for group/subject averages and overall student ranking
 */

#pragma once

#include <QComboBox>
#include <QLabel>
#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "core/JournalManager.h"

namespace journal::ui
{
    /**
     * @class AnalyticsTab
     * @brief Tab widget for group/subject averages and overall student ranking
     */
    class AnalyticsTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager; ///< Reference to the journal manager

        QComboBox *group_combo = nullptr;            ///< Combo box for the group choice
        QLabel *group_result_label = nullptr;        ///< Label with the group average

        QComboBox *student_combo = nullptr;          ///< Combo box for the student choice
        QComboBox *subject_combo = nullptr;          ///< Combo box for the subject choice
        QLabel *student_subject_result_label = nullptr; ///< Label with the student subject average

        QTableWidget *ranking_table = nullptr;       ///< Table with the student ranking

        /**
         * @brief Builds the tab layout and connects signals
         */
        void setup_ui();

    private slots:
        /**
         * @brief Calculates and shows the average grade of the selected group
         */
        void on_calc_group_average();

        /**
         * @brief Calculates and shows the average grade of the student in the subject
         */
        void on_calc_student_subject_average();

    public:
        /**
         * @brief Constructs the tab and fills it with data
         * @param journal_manager Reference to the JournalManager instance
         * @param parent Optional parent widget
         */
        explicit AnalyticsTab(JournalManager &journal_manager, QWidget *parent = nullptr);

        /**
         * @brief Reloads groups, students, subjects and the ranking table
         */
        void refresh();

    signals:
        /**
         * @brief Emitted to show a message in the status bar
         * @param text Message text
         */
        void status_message(const QString &text);
    };
}