#include "SubjectsTab.h"
#include "UiHelpers.h"

#include <exception>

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
    SubjectsTab::SubjectsTab(JournalManager &journal_manager, QWidget *parent)
        : QWidget(parent), manager(journal_manager)
    {
        setup_ui();
    }

    void SubjectsTab::setup_ui()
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
        name_input->setPlaceholderText("Название дисциплины (например, ООП)");
        hours_input = new QSpinBox(card);
        hours_input->setRange(1, 1000);
        hours_input->setValue(144);
        hours_input->setSuffix(" ч.");

        QPushButton *add_btn = new QPushButton("+ Добавить предмет", card);
        add_btn->setObjectName("primaryBtn");
        QPushButton *edit_btn = new QPushButton("Изменить", card);
        edit_btn->setObjectName("secondaryBtn");
        QPushButton *del_btn = new QPushButton("Удалить", card);
        del_btn->setObjectName("dangerBtn");

        form->addWidget(name_input, 3);
        form->addWidget(hours_input, 1);
        form->addWidget(add_btn);
        form->addWidget(edit_btn);
        form->addWidget(del_btn);

        search_input = new QLineEdit(this);
        search_input->setObjectName("searchInput");
        search_input->setPlaceholderText("Поиск дисциплины по названию (двойной клик по строке — редактировать)...");
        search_input->setClearButtonEnabled(true);

        table = new QTableWidget(0, 3, this);
        table->setHorizontalHeaderLabels({"ID", "Дисциплина", "Объём часов"});
        ui_helpers::configure_modern_table(table);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

        layout->addWidget(card);
        layout->addWidget(search_input);
        layout->addWidget(table, 1);

        connect(add_btn, &QPushButton::clicked, this, &SubjectsTab::on_add);
        connect(edit_btn, &QPushButton::clicked, this, &SubjectsTab::on_edit);
        connect(del_btn, &QPushButton::clicked, this, &SubjectsTab::on_delete);
        connect(table, &QTableWidget::cellDoubleClicked, this, [this](int, int)
                { on_edit(); });
        connect(name_input, &QLineEdit::returnPressed, this, &SubjectsTab::on_add);
        connect(search_input, &QLineEdit::textChanged, this, [this](const QString &text)
                { ui_helpers::filter_table(table, text); });
    }

    void SubjectsTab::refresh()
    {
        const auto &subjects = manager.get_all_subjects();
        table->setRowCount(static_cast<int>(subjects.size()));

        for (size_t i = 0; i < subjects.size(); ++i)
        {
            int row = static_cast<int>(i);
            int id = subjects[i].get_id();

            QTableWidgetItem *id_item = new QTableWidgetItem(QString::number(id));
            id_item->setTextAlignment(Qt::AlignCenter);

            QTableWidgetItem *hours_item = new QTableWidgetItem(QString("%1 ч.").arg(subjects[i].get_hours()));
            hours_item->setTextAlignment(Qt::AlignCenter);

            table->setItem(row, 0, id_item);
            table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(subjects[i].get_name())));
            table->setItem(row, 2, hours_item);
        }

        ui_helpers::filter_table(table, search_input->text());
    }

    void SubjectsTab::on_add()
    {
        try
        {
            std::string name = name_input->text().trimmed().toStdString();
            int hours = hours_input->value();
            manager.add_subject(name, hours);

            name_input->clear();
            name_input->setFocus();
            emit data_changed();
            emit status_message("Предмет успешно добавлен");
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Ошибка", e.what());
        }
    }

    void SubjectsTab::on_edit()
    {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Внимание", "Выберите предмет в таблице для редактирования.");
            return;
        }

        int id = table->item(row, 0)->text().toInt();
        const Subject *subject = manager.find_subject(id);
        if (subject == nullptr)
        {
            return;
        }

        QDialog dialog(this);
        dialog.setWindowTitle(QString("Редактирование дисциплины (ID: %1)").arg(id));
        dialog.setMinimumWidth(380);

        QFormLayout *form = new QFormLayout(&dialog);
        form->setSpacing(12);

        QLineEdit *edit_name = new QLineEdit(QString::fromStdString(subject->get_name()), &dialog);
        QSpinBox *edit_hours = new QSpinBox(&dialog);
        edit_hours->setRange(1, 1000);
        edit_hours->setSuffix(" ч.");
        edit_hours->setValue(subject->get_hours());

        form->addRow("Название дисциплины:", edit_name);
        form->addRow("Объём часов:", edit_hours);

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
                int new_hours = edit_hours->value();
                manager.update_subject(id, new_name, new_hours);
                dialog.accept();
            }
            catch (const std::exception &e)
            {
                QMessageBox::warning(&dialog, "Ошибка валидации", e.what());
            } });

        if (dialog.exec() == QDialog::Accepted)
        {
            emit data_changed();
            emit status_message("Данные дисциплины обновлены");
        }
    }

    void SubjectsTab::on_delete()
    {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Внимание", "Выберите предмет в таблице.");
            return;
        }

        QString subject_name = table->item(row, 1)->text();
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Подтверждение удаления",
            QString("Удалить дисциплину «%1» и связанные оценки?").arg(subject_name),
            QMessageBox::Yes | QMessageBox::No);

        if (reply != QMessageBox::Yes)
        {
            return;
        }

        int id = table->item(row, 0)->text().toInt();
        if (manager.delete_subject(id))
        {
            emit data_changed();
            emit status_message("Предмет и связанные оценки удалены");
        }
    }
}