#include "GroupSheetTab.h"
#include "UiHelpers.h"

#include <set>
#include <vector>

#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>

namespace journal
{
    GroupSheetTab::GroupSheetTab(JournalManager &journal_manager, QWidget *parent)
        : QWidget(parent), manager(journal_manager)
    {
        setup_ui();
    }

    void GroupSheetTab::setup_ui()
    {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);

        QFrame *card = new QFrame(this);
        card->setObjectName("formCard");
        QHBoxLayout *form = new QHBoxLayout(card);
        form->setContentsMargins(12, 12, 12, 12);
        form->setSpacing(12);

        group_combo = new QComboBox(card);
        subject_combo = new QComboBox(card);

        form->addWidget(new QLabel("Группа:", card));
        form->addWidget(group_combo, 1);
        form->addWidget(new QLabel("Предмет:", card));
        form->addWidget(subject_combo, 2);

        table = new QTableWidget(0, 4, this);
        table->setHorizontalHeaderLabels({"ID",
                                          "ФИО студента",
                                          "Общий средний балл",
                                          "Средний балл по предмету"});
        ui_helpers::configure_modern_table(table);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

        layout->addWidget(card);
        layout->addWidget(table, 1);

        connect(group_combo, &QComboBox::currentTextChanged, this, [this](const QString &)
                { refresh_table(); });
        connect(subject_combo, &QComboBox::currentIndexChanged, this, [this](int)
                { refresh_table(); });
    }

    void GroupSheetTab::refresh()
    {
        QString prev_group = group_combo->currentText();
        QVariant prev_subject = subject_combo->currentData();

        std::set<QString> unique_groups;
        for (const Student &st : manager.get_all_students())
        {
            unique_groups.insert(QString::fromStdString(st.get_group()));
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

        subject_combo->blockSignals(true);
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
            int subj_idx = subject_combo->findData(prev_subject);
            if (subj_idx >= 0)
            {
                subject_combo->setCurrentIndex(subj_idx);
            }
        }
        subject_combo->blockSignals(false);

        refresh_table();
    }

    void GroupSheetTab::refresh_table()
    {
        QString selected_group = group_combo->currentText();
        table->setRowCount(0);

        if (selected_group.isEmpty())
        {
            return;
        }

        bool has_subject = (subject_combo->count() > 0);
        int selected_subject_id = has_subject ? subject_combo->currentData().toInt() : -1;

        std::vector<Student> group_students;
        for (const Student &st : manager.get_all_students())
        {
            if (QString::fromStdString(st.get_group()) == selected_group)
            {
                group_students.push_back(st);
            }
        }

        table->setRowCount(static_cast<int>(group_students.size()));
        for (size_t i = 0; i < group_students.size(); ++i)
        {
            int row = static_cast<int>(i);
            int id = group_students[i].get_id();
            double overall_avg = manager.get_student_avg_grade(id);

            QTableWidgetItem *id_item = new QTableWidgetItem(QString::number(id));
            id_item->setTextAlignment(Qt::AlignCenter);

            table->setItem(row, 0, id_item);
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(group_students[i].get_name())));
            table->setItem(row, 2, ui_helpers::create_grade_badge_item(overall_avg));

            if (has_subject)
            {
                double subj_avg = manager.get_student_subject_avg_grade(id, selected_subject_id);
                table->setItem(row, 3, ui_helpers::create_grade_badge_item(subj_avg));
            }
            else
            {
                QTableWidgetItem *empty_item = new QTableWidgetItem("—");
                empty_item->setTextAlignment(Qt::AlignCenter);
                table->setItem(row, 3, empty_item);
            }
        }
    }
}