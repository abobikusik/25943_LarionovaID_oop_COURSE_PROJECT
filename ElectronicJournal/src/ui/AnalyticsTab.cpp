#include "AnalyticsTab.h"
#include "UiHelpers.h"

#include <set>
#include <utility>
#include <vector>

#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace journal
{
    AnalyticsTab::AnalyticsTab(JournalManager &journal_manager, QWidget *parent)
        : QWidget(parent), manager(journal_manager)
    {
        setup_ui();
    }

    void AnalyticsTab::setup_ui()
    {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);

        // Card 1: Group average
        QFrame *group_card = new QFrame(this);
        group_card->setObjectName("formCard");
        QHBoxLayout *group_bar = new QHBoxLayout(group_card);
        group_bar->setContentsMargins(12, 12, 12, 12);
        group_bar->setSpacing(10);

        group_combo = new QComboBox(group_card);
        QPushButton *calc_group_btn = new QPushButton("Средний балл группы", group_card);
        calc_group_btn->setObjectName("primaryBtn");

        group_result_label = new QLabel("Результат: —", group_card);
        group_result_label->setObjectName("badgeInfo");

        group_bar->addWidget(new QLabel("По группе:", group_card));
        group_bar->addWidget(group_combo, 2);
        group_bar->addWidget(calc_group_btn);
        group_bar->addWidget(group_result_label);

        // Card 2: Student average by subject
        QFrame *student_subj_card = new QFrame(this);
        student_subj_card->setObjectName("formCard");
        QHBoxLayout *student_subj_bar = new QHBoxLayout(student_subj_card);
        student_subj_bar->setContentsMargins(12, 12, 12, 12);
        student_subj_bar->setSpacing(10);

        student_combo = new QComboBox(student_subj_card);
        subject_combo = new QComboBox(student_subj_card);
        QPushButton *calc_student_subj_btn = new QPushButton("Средний балл по предмету", student_subj_card);
        calc_student_subj_btn->setObjectName("primaryBtn");

        student_subject_result_label = new QLabel("Результат: —", student_subj_card);
        student_subject_result_label->setObjectName("badgeInfo");

        student_subj_bar->addWidget(new QLabel("Студент:", student_subj_card));
        student_subj_bar->addWidget(student_combo, 2);
        student_subj_bar->addWidget(new QLabel("Предмет:", student_subj_card));
        student_subj_bar->addWidget(subject_combo, 2);
        student_subj_bar->addWidget(calc_student_subj_btn);
        student_subj_bar->addWidget(student_subject_result_label);

        ranking_table = new QTableWidget(0, 4, this);
        ranking_table->setHorizontalHeaderLabels({"Место", "ФИО студента", "Группа", "Средний балл"});
        ui_helpers::configure_modern_table(ranking_table);
        ranking_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

        layout->addWidget(group_card);
        layout->addWidget(student_subj_card);
        layout->addWidget(ranking_table, 1);

        connect(calc_group_btn, &QPushButton::clicked, this, &AnalyticsTab::on_calc_group_average);
        connect(group_combo, &QComboBox::currentTextChanged, this, [this](const QString &)
                {
            if (group_combo->count() > 0)
            {
                on_calc_group_average();
            } });
        connect(calc_student_subj_btn, &QPushButton::clicked, this, &AnalyticsTab::on_calc_student_subject_average);
    }

    void AnalyticsTab::refresh()
    {
        QString prev_group = group_combo->currentText();
        QVariant prev_student = student_combo->currentData();
        QVariant prev_subject = subject_combo->currentData();

        std::set<QString> unique_groups;
        student_combo->clear();
        for (const Student &st : manager.get_all_students())
        {
            QString grp = QString::fromStdString(st.get_group());
            unique_groups.insert(grp);

            QString label = QString("[%1] %2 (%3)")
                                .arg(st.get_id())
                                .arg(QString::fromStdString(st.get_name()))
                                .arg(grp);
            student_combo->addItem(label, st.get_id());
        }
        if (prev_student.isValid())
        {
            int idx = student_combo->findData(prev_student);
            if (idx >= 0)
            {
                student_combo->setCurrentIndex(idx);
            }
        }

        subject_combo->clear();
        for (const Subject &subj : manager.get_all_subjects())
        {
            QString label = QString("[%1] %2")
                                .arg(subj.get_id())
                                .arg(QString::fromStdString(subj.get_name()));
            subject_combo->addItem(label, subj.get_id());
        }
        if (prev_subject.isValid())
        {
            int idx = subject_combo->findData(prev_subject);
            if (idx >= 0)
            {
                subject_combo->setCurrentIndex(idx);
            }
        }

        group_combo->blockSignals(true);
        group_combo->clear();
        for (const QString &grp : unique_groups)
        {
            group_combo->addItem(grp);
        }
        int grp_idx = group_combo->findText(prev_group);
        if (grp_idx >= 0)
        {
            group_combo->setCurrentIndex(grp_idx);
        }
        group_combo->blockSignals(false);

        std::vector<std::pair<Student, double>> ranking = manager.get_students_ranking();
        ranking_table->setRowCount(static_cast<int>(ranking.size()));

        for (size_t i = 0; i < ranking.size(); ++i)
        {
            int row = static_cast<int>(i);
            const Student &student = ranking[i].first;

            QTableWidgetItem *rank_item = new QTableWidgetItem(QString("#%1").arg(row + 1));
            rank_item->setTextAlignment(Qt::AlignCenter);
            QFont f = rank_item->font();
            f.setBold(row < 3);
            rank_item->setFont(f);

            ranking_table->setItem(row, 0, rank_item);
            ranking_table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(student.get_name())));
            ranking_table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(student.get_group())));
            ranking_table->setItem(row, 3, ui_helpers::create_grade_badge_item(ranking[i].second));
        }
    }

    void AnalyticsTab::on_calc_group_average()
    {
        if (group_combo->count() == 0)
        {
            QMessageBox::information(this, "Внимание", "Список групп пуст. Сначала добавьте студентов.");
            return;
        }

        std::string group = group_combo->currentText().trimmed().toStdString();
        double avg = manager.get_group_avg_grade(group);
        group_result_label->setText(
            QString("Группа %1: %2")
                .arg(QString::fromStdString(group))
                .arg(avg, 0, 'f', 2));
        emit status_message("Средний балл группы обновлён");
    }

    void AnalyticsTab::on_calc_student_subject_average()
    {
        if (student_combo->count() == 0 || subject_combo->count() == 0)
        {
            QMessageBox::information(this, "Внимание", "Добавьте хотя бы одного студента и предмет.");
            return;
        }

        int student_id = student_combo->currentData().toInt();
        int subject_id = subject_combo->currentData().toInt();

        double avg = manager.get_student_subject_avg_grade(student_id, subject_id);
        student_subject_result_label->setText(
            QString("Средний балл: %1").arg(avg, 0, 'f', 2));
        emit status_message("Средний балл студента по предмету рассчитан");
    }
}