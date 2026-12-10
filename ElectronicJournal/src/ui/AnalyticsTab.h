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
    class AnalyticsTab : public QWidget
    {
        Q_OBJECT

    private:
        JournalManager &manager;

        QComboBox *group_combo = nullptr;
        QLabel *group_result_label = nullptr;

        QComboBox *student_combo = nullptr;
        QComboBox *subject_combo = nullptr;
        QLabel *student_subject_result_label = nullptr;

        QTableWidget *ranking_table = nullptr;

        void setup_ui();

    private slots:
        void on_calc_group_average();
        void on_calc_student_subject_average();

    public:
        explicit AnalyticsTab(JournalManager &journal_manager, QWidget *parent = nullptr);
        void refresh();

    signals:
        void status_message(const QString &text);
    };
}