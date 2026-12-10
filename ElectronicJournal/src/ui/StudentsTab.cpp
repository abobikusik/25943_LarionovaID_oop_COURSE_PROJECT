#include "StudentsTab.h"
#include "UiHelpers.h"

#include <exception>
#include <set>

#include <QDialog>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace journal
{
    StudentsTab::StudentsTab(JournalManager &journal_manager, QWidget *parent)
        : QWidget(parent), manager(journal_manager)
    {
        setup_ui();
    }

    void StudentsTab::setup_ui()
    {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);

        QFrame *card = new QFrame(this);
        card->setObjectName("formCard");
        QHBoxLayout *form = new QHBoxLayout(card);
        form->setContentsMargins(12, 12, 12, 12);
        form->setSpacing(10);

        name_input = new QLineEdit(card);
        name_input->setPlaceholderText("ФИО студента (например, Иванов Иван)");

        group_input = new QComboBox(card);
        group_input->setEditable(true);
        group_input->lineEdit()->setPlaceholderText("Выберите или введите группу");

        QPushButton *add_btn = new QPushButton("+ Добавить студента", card);
        add_btn->setObjectName("primaryBtn");
        QPushButton *edit_btn = new QPushButton("Изменить", card);
        edit_btn->setObjectName("secondaryBtn");
        QPushButton *del_btn = new QPushButton("Удалить", card);
        del_btn->setObjectName("dangerBtn");

        form->addWidget(name_input, 3);
        form->addWidget(group_input, 2);
        form->addWidget(add_btn);
        form->addWidget(edit_btn);
        form->addWidget(del_btn);

        search_input = new QLineEdit(this);
        search_input->setObjectName("searchInput");
        search_input->setPlaceholderText("Поиск студента по ФИО или номеру группы (двойной клик по строке — редактировать)...");
        search_input->setClearButtonEnabled(true);

        table = new QTableWidget(0, 4, this);
        table->setHorizontalHeaderLabels({"ID", "ФИО студента", "Группа", "Средний балл"});
        ui_helpers::configure_modern_table(table);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

        layout->addWidget(card);
        layout->addWidget(search_input);
        layout->addWidget(table, 1);

        connect(add_btn, &QPushButton::clicked, this, &StudentsTab::on_add);
        connect(edit_btn, &QPushButton::clicked, this, &StudentsTab::on_edit);
        connect(del_btn, &QPushButton::clicked, this, &StudentsTab::on_delete);
        connect(table, &QTableWidget::cellDoubleClicked, this, [this](int, int)
                { on_edit(); });
        connect(name_input, &QLineEdit::returnPressed, this, &StudentsTab::on_add);
        connect(search_input, &QLineEdit::textChanged, this, [this](const QString &text)
                { ui_helpers::filter_table(table, text); });
    }

    void StudentsTab::refresh()
    {
        const auto &students = manager.get_all_students();
        table->setRowCount(static_cast<int>(students.size()));

        QString prev_group = group_input->currentText();
        std::set<QString> unique_groups;

        for (size_t i = 0; i < students.size(); ++i)
        {
            int row = static_cast<int>(i);
            int id = students[i].get_id();
            double avg = manager.get_student_avg_grade(id);
            QString group_qstr = QString::fromStdString(students[i].get_group());
            unique_groups.insert(group_qstr);

            QTableWidgetItem *id_item = new QTableWidgetItem(QString::number(id));
            id_item->setTextAlignment(Qt::AlignCenter);

            table->setItem(row, 0, id_item);
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(students[i].get_name())));
            table->setItem(row, 2, new QTableWidgetItem(group_qstr));
            table->setItem(row, 3, ui_helpers::create_grade_badge_item(avg));
        }

        group_input->blockSignals(true);
        group_input->clear();
        for (const QString &grp : unique_groups)
        {
            group_input->addItem(grp);
        }
        group_input->setCurrentText(prev_group);
        group_input->blockSignals(false);

        ui_helpers::filter_table(table, search_input->text());
    }

    void StudentsTab::on_add()
    {
        try
        {
            std::string name = name_input->text().trimmed().toStdString();
            std::string group = group_input->currentText().trimmed().toStdString();
            manager.add_student(name, group);

            name_input->clear();
            name_input->setFocus();
            emit data_changed();
            emit status_message("Студент успешно добавлен");
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Ошибка", e.what());
        }
    }

    void StudentsTab::on_edit()
    {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Внимание", "Выберите студента в таблице для редактирования.");
            return;
        }

        int id = table->item(row, 0)->text().toInt();
        const Student *student = manager.find_student(id);
        if (student == nullptr)
        {
            return;
        }

        QDialog dialog(this);
        dialog.setWindowTitle(QString("Редактирование студента (ID: %1)").arg(id));
        dialog.setMinimumWidth(380);

        QFormLayout *form = new QFormLayout(&dialog);
        form->setSpacing(12);

        QLineEdit *edit_name = new QLineEdit(QString::fromStdString(student->get_name()), &dialog);
        QComboBox *edit_group = new QComboBox(&dialog);
        edit_group->setEditable(true);
        for (int i = 0; i < group_input->count(); ++i)
        {
            edit_group->addItem(group_input->itemText(i));
        }
        edit_group->setCurrentText(QString::fromStdString(student->get_group()));

        form->addRow("ФИО студента:", edit_name);
        form->addRow("Группа:", edit_group);

        QHBoxLayout *btn_layout = new QHBoxLayout();
        QPushButton *save_btn = new QPushButton("Сохранить", &dialog);
        save_btn->setObjectName("primaryBtn");
        QPushButton *cancel_btn = new QPushButton("Отмена", &dialog);
        cancel_btn->setObjectName("secondaryBtn");
        btn_layout->addStretch();
        btn_layout->addWidget(save_btn);
        btn_layout->addWidget(cancel_btn);
        form->addRow(btn_layout);

        connect(cancel_btn, &QPushButton::clicked, &dialog, &QDialog::reject);
        connect(save_btn, &QPushButton::clicked, &dialog, [&]()
                {
            try
            {
                std::string new_name = edit_name->text().trimmed().toStdString();
                std::string new_group = edit_group->currentText().trimmed().toStdString();
                manager.update_student(id, new_name, new_group);
                dialog.accept();
            }
            catch (const std::exception &e)
            {
                QMessageBox::warning(&dialog, "Ошибка валидации", e.what());
            } });

        if (dialog.exec() == QDialog::Accepted)
        {
            emit data_changed();
            emit status_message("Данные студента обновлены");
        }
    }

    void StudentsTab::on_delete()
    {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Внимание", "Выберите студента в таблице.");
            return;
        }

        QString student_name = table->item(row, 1)->text();
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Подтверждение удаления",
            QString("Удалить студента «%1» и все его оценки?").arg(student_name),
            QMessageBox::Yes | QMessageBox::No);

        if (reply != QMessageBox::Yes)
        {
            return;
        }

        int id = table->item(row, 0)->text().toInt();
        if (manager.delete_student(id))
        {
            emit data_changed();
            emit status_message("Студент и его оценки удалены");
        }
    }
}