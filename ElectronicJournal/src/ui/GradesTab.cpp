#include "GradesTab.h"
#include "UiHelpers.h"

#include <exception>

#include <QDate>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace journal
{
    GradesTab::GradesTab(JournalManager &journal_manager, QWidget *parent)
        : QWidget(parent), manager(journal_manager)
    {
        setup_ui();
    }

    void GradesTab::setup_ui()
    {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);

        QFrame *card = new QFrame(this);
        card->setObjectName("formCard");
        QHBoxLayout *form = new QHBoxLayout(card);
        form->setContentsMargins(12, 12, 12, 12);
        form->setSpacing(10);

        student_combo = new QComboBox(card);
        subject_combo = new QComboBox(card);
        value_input = new QDoubleSpinBox(card);
        value_input->setRange(0.0, 5.0);
        value_input->setSingleStep(0.5);
        value_input->setValue(5.0);

        date_input = new QDateEdit(QDate::currentDate(), card);
        date_input->setDisplayFormat("yyyy-MM-dd");
        date_input->setCalendarPopup(true);
        date_input->setMinimumDate(QDate(2000, 1, 1));
        date_input->setMaximumDate(QDate(2100, 12, 31));

        QPushButton *add_btn = new QPushButton("+ Выставить", card);
        add_btn->setObjectName("primaryBtn");
        QPushButton *del_btn = new QPushButton("Удалить", card);
        del_btn->setObjectName("dangerBtn");

        form->addWidget(new QLabel("Студент:", card));
        form->addWidget(student_combo, 2);
        form->addWidget(new QLabel("Предмет:", card));
        form->addWidget(subject_combo, 2);
        form->addWidget(new QLabel("Балл:", card));
        form->addWidget(value_input);
        form->addWidget(new QLabel("Дата:", card));
        form->addWidget(date_input, 1);
        form->addWidget(add_btn);
        form->addWidget(del_btn);

        search_input = new QLineEdit(this);
        search_input->setObjectName("searchInput");
        search_input->setPlaceholderText("Фильтр оценок по студенту, группе, предмету или дате...");
        search_input->setClearButtonEnabled(true);

        table = new QTableWidget(0, 6, this);
        table->setHorizontalHeaderLabels({"ID", "Студент", "Группа", "Дисциплина", "Оценка", "Дата"});
        ui_helpers::configure_modern_table(table);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

        layout->addWidget(card);
        layout->addWidget(search_input);
        layout->addWidget(table, 1);

        connect(add_btn, &QPushButton::clicked, this, &GradesTab::on_add);
        connect(del_btn, &QPushButton::clicked, this, &GradesTab::on_delete);
        connect(search_input, &QLineEdit::textChanged, this, [this](const QString &text)
                { ui_helpers::filter_table(table, text); });
    }

    void GradesTab::refresh()
    {
        QVariant prev_student = student_combo->currentData();
        QVariant prev_subject = subject_combo->currentData();

        student_combo->clear();
        for (const Student &st : manager.get_all_students())
        {
            QString label = QString("[%1] %2 (%3)")
                                .arg(st.get_id())
                                .arg(QString::fromStdString(st.get_name()))
                                .arg(QString::fromStdString(st.get_group()));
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

        const auto &grades = manager.get_all_grades();
        table->setRowCount(static_cast<int>(grades.size()));

        for (size_t i = 0; i < grades.size(); ++i)
        {
            int row = static_cast<int>(i);
            const Student *student = manager.find_student(grades[i].get_student_id());
            const Subject *subject = manager.find_subject(grades[i].get_subject_id());

            QString student_name = (student != nullptr)
                                       ? QString::fromStdString(student->get_name())
                                       : "Неизвестно";
            QString student_group = (student != nullptr)
                                        ? QString::fromStdString(student->get_group())
                                        : "—";
            QString subject_name = (subject != nullptr)
                                       ? QString::fromStdString(subject->get_name())
                                       : "Неизвестно";

            QTableWidgetItem *id_item = new QTableWidgetItem(QString::number(grades[i].get_id()));
            id_item->setTextAlignment(Qt::AlignCenter);

            QTableWidgetItem *date_item = new QTableWidgetItem(QString::fromStdString(grades[i].get_date()));
            date_item->setTextAlignment(Qt::AlignCenter);

            table->setItem(row, 0, id_item);
            table->setItem(row, 1, new QTableWidgetItem(student_name));
            table->setItem(row, 2, new QTableWidgetItem(student_group));
            table->setItem(row, 3, new QTableWidgetItem(subject_name));
            table->setItem(row, 4, ui_helpers::create_grade_badge_item(grades[i].get_value()));
            table->setItem(row, 5, date_item);
        }

        ui_helpers::filter_table(table, search_input->text());
    }

    void GradesTab::on_add()
    {
        try
        {
            if (student_combo->count() == 0 || subject_combo->count() == 0)
            {
                QMessageBox::information(this, "Внимание", "Сначала добавьте хотя бы одного студента и предмет.");
                return;
            }

            if (!date_input->date().isValid())
            {
                QMessageBox::warning(this, "Ошибка", "Указана некорректная дата.");
                return;
            }

            int student_id = student_combo->currentData().toInt();
            int subject_id = subject_combo->currentData().toInt();
            double value = value_input->value();
            std::string date = date_input->date().toString("yyyy-MM-dd").toStdString();

            manager.add_grade(student_id, subject_id, value, date);
            emit data_changed();
            emit status_message("Оценка выставлена");
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Ошибка", e.what());
        }
    }

    void GradesTab::on_delete()
    {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Внимание", "Выберите оценку в таблице.");
            return;
        }

        int id = table->item(row, 0)->text().toInt();
        if (manager.delete_grade(id))
        {
            emit data_changed();
            emit status_message("Оценка удалена");
        }
    }
}