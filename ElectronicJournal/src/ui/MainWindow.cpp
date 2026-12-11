#include "MainWindow.h"
#include "AppStyles.h"

#include <exception>
#include <filesystem>

#include <QDialog>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QListWidget>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

namespace journal::ui
{
    namespace
    {
        /**
         * @brief Creates a styled KPI summary card widget.
         * @param title Small caption displayed above the number.
         * @param value_label Output pointer to the QLabel holding the main number.
         * @param parent Parent widget.
         * @return Configured QFrame card widget.
         */
        QFrame *create_kpi_card(const QString &title, QLabel *&value_label, QWidget *parent)
        {
            QFrame *card = new QFrame(parent);
            card->setObjectName("kpiCard");

            QVBoxLayout *layout = new QVBoxLayout(card);
            layout->setContentsMargins(16, 12, 16, 12);
            layout->setSpacing(4);

            QLabel *title_lbl = new QLabel(title, card);
            title_lbl->setObjectName("kpiTitle");

            value_label = new QLabel("0", card);
            value_label->setObjectName("kpiValue");

            layout->addWidget(title_lbl);
            layout->addWidget(value_label);
            return card;
        }
    }

    MainWindow::MainWindow(JournalManager &journal_manager,
                           JsonStorage &json_storage,
                           const std::string &file_path,
                           QWidget *parent)
        : QMainWindow(parent),
          manager(journal_manager),
          storage(json_storage),
          default_file_path(file_path)
    {
        setup_ui();
        setStyleSheet(styles::get_main_stylesheet());

        if (std::filesystem::exists(default_file_path))
        {
            try
            {
                storage.load(manager, default_file_path);
                statusBar()->showMessage(
                    "Данные загружены из " + QString::fromStdString(default_file_path),
                    4000);
            }
            catch (const std::exception &e)
            {
                QMessageBox::warning(
                    this,
                    "Ошибка автозагрузки",
                    QString("Не удалось прочитать %1:\n%2")
                        .arg(QString::fromStdString(default_file_path))
                        .arg(e.what()));
            }
        }

        refresh_all();
    }

    void MainWindow::closeEvent(QCloseEvent *event)
    {
        try
        {
            storage.save(manager, default_file_path);
            event->accept();
        }
        catch (const std::exception &e)
        {
            QMessageBox::StandardButton reply = QMessageBox::question(
                this,
                "Ошибка автосохранения",
                QString("Не удалось сохранить данные в %1:\n%2\n\nВсё равно закрыть программу?")
                    .arg(QString::fromStdString(default_file_path))
                    .arg(e.what()),
                QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes)
            {
                event->accept();
            }
            else
            {
                event->ignore();
            }
        }
    }

    void MainWindow::setup_ui()
    {
        setWindowTitle("Электронный журнал — Панель управления");
        resize(1100, 730);
        setMinimumSize(900, 580);

        // Top menu bar
        QMenu *file_menu = menuBar()->addMenu("Файл");
        QAction *save_action = file_menu->addAction("Сохранить в JSON...");
        QAction *load_action = file_menu->addAction("Загрузить из JSON...");
        QAction *history_action = file_menu->addAction("История действий...");
        file_menu->addSeparator();
        QAction *exit_action = file_menu->addAction("Выход");

        connect(save_action, &QAction::triggered, this, &MainWindow::on_save_json);
        connect(load_action, &QAction::triggered, this, &MainWindow::on_load_json);
        connect(history_action, &QAction::triggered, this, &MainWindow::on_show_history);
        connect(exit_action, &QAction::triggered, this, &QWidget::close);

        // Root container
        QWidget *central = new QWidget(this);
        QVBoxLayout *root_layout = new QVBoxLayout(central);
        root_layout->setContentsMargins(20, 16, 20, 16);
        root_layout->setSpacing(14);
        setCentralWidget(central);

        // Header bar
        QHBoxLayout *top_bar = new QHBoxLayout();
        QVBoxLayout *header_layout = new QVBoxLayout();
        header_layout->setSpacing(2);

        QLabel *app_title = new QLabel("Электронный журнал", central);
        app_title->setObjectName("pageTitle");
        QLabel *app_subtitle = new QLabel("Учёт успеваемости студентов, групповые ведомости и аналитика", central);
        app_subtitle->setObjectName("pageSubtitle");

        header_layout->addWidget(app_title);
        header_layout->addWidget(app_subtitle);

        QPushButton *history_btn = new QPushButton("История действий", central);
        history_btn->setObjectName("secondaryBtn");
        QPushButton *global_save_btn = new QPushButton("Сохранить JSON...", central);
        global_save_btn->setObjectName("secondaryBtn");
        QPushButton *global_load_btn = new QPushButton("Загрузить JSON...", central);
        global_load_btn->setObjectName("secondaryBtn");

        top_bar->addLayout(header_layout);
        top_bar->addStretch();
        top_bar->addWidget(history_btn);
        top_bar->addWidget(global_save_btn);
        top_bar->addWidget(global_load_btn);
        root_layout->addLayout(top_bar);

        connect(history_btn, &QPushButton::clicked, this, &MainWindow::on_show_history);
        connect(global_save_btn, &QPushButton::clicked, this, &MainWindow::on_save_json);
        connect(global_load_btn, &QPushButton::clicked, this, &MainWindow::on_load_json);

        // KPI cards
        QHBoxLayout *kpi_layout = new QHBoxLayout();
        kpi_layout->setSpacing(12);
        kpi_layout->addWidget(create_kpi_card("Всего студентов", total_students_label, central));
        kpi_layout->addWidget(create_kpi_card("Дисциплин", total_subjects_label, central));
        kpi_layout->addWidget(create_kpi_card("Выставлено оценок", total_grades_label, central));
        kpi_layout->addWidget(create_kpi_card("Общий средний балл", overall_avg_label, central));
        root_layout->addLayout(kpi_layout);

        // Tabs
        QTabWidget *tabs = new QTabWidget(central);
        root_layout->addWidget(tabs, 1);

        students_tab = new StudentsTab(manager, tabs);
        subjects_tab = new SubjectsTab(manager, tabs);
        group_sheet_tab = new GroupSheetTab(manager, tabs);
        grades_tab = new GradesTab(manager, tabs);
        analytics_tab = new AnalyticsTab(manager, tabs);

        tabs->addTab(students_tab, "Студенты");
        tabs->addTab(subjects_tab, "Предметы");
        tabs->addTab(group_sheet_tab, "Ведомость группы");
        tabs->addTab(grades_tab, "Оценки");
        tabs->addTab(analytics_tab, "Рейтинг и аналитика");

        // Synchronize all tabs whenever any tab modifies data
        connect(students_tab, &StudentsTab::data_changed, this, &MainWindow::refresh_all);
        connect(subjects_tab, &SubjectsTab::data_changed, this, &MainWindow::refresh_all);
        connect(grades_tab, &GradesTab::data_changed, this, &MainWindow::refresh_all);

        // Route status messages from tabs to main statusBar
        auto show_status = [this](const QString &msg)
        { statusBar()->showMessage(msg, 3000); };
        connect(students_tab, &StudentsTab::status_message, this, show_status);
        connect(subjects_tab, &SubjectsTab::status_message, this, show_status);
        connect(grades_tab, &GradesTab::status_message, this, show_status);
        connect(analytics_tab, &AnalyticsTab::status_message, this, show_status);

        statusBar()->showMessage("Готово к работе");
    }

    void MainWindow::refresh_all()
    {
        refresh_kpi_cards();
        students_tab->refresh();
        subjects_tab->refresh();
        group_sheet_tab->refresh();
        grades_tab->refresh();
        analytics_tab->refresh();

        std::string last_action = manager.get_last_action();
        if (!last_action.empty())
        {
            statusBar()->showMessage(QString::fromStdString(last_action), 5000);
        }
    }

    void MainWindow::refresh_kpi_cards()
    {
        total_students_label->setText(QString::number(manager.get_all_students().size()));
        total_subjects_label->setText(QString::number(manager.get_all_subjects().size()));
        total_grades_label->setText(QString::number(manager.get_all_grades().size()));

        if (manager.get_all_grades().empty())
        {
            overall_avg_label->setText("—");
            return;
        }

        double overall_avg = manager.get_overall_avg_grade();
        overall_avg_label->setText(QString::number(overall_avg, 'f', 2));
    }

    void MainWindow::on_save_json()
    {
        QString selected_path = QFileDialog::getSaveFileName(
            this,
            "Сохранить журнал в JSON",
            QString::fromStdString(default_file_path),
            "JSON файлы (*.json);;Все файлы (*)");

        if (selected_path.isEmpty())
        {
            return;
        }

        if (!selected_path.endsWith(".json", Qt::CaseInsensitive))
        {
            selected_path += ".json";
        }

        try
        {
            std::string path_str = selected_path.toStdString();
            storage.save(manager, path_str);
            default_file_path = path_str;
            statusBar()->showMessage("Сохранено в " + selected_path, 4000);
        }
        catch (const std::exception &e)
        {
            QMessageBox::critical(this, "Ошибка сохранения", e.what());
        }
    }

    void MainWindow::on_load_json()
    {
        QString selected_path = QFileDialog::getOpenFileName(
            this,
            "Загрузить журнал из JSON",
            QString::fromStdString(default_file_path),
            "JSON файлы (*.json);;Все файлы (*)");

        if (selected_path.isEmpty())
        {
            return;
        }

        try
        {
            std::string path_str = selected_path.toStdString();
            storage.load(manager, path_str);
            default_file_path = path_str;
            refresh_all();
            statusBar()->showMessage("Загружено из " + selected_path, 4000);
        }
        catch (const std::exception &e)
        {
            QMessageBox::critical(this, "Ошибка загрузки", e.what());
        }
    }

    void MainWindow::on_show_history()
    {
        QDialog dialog(this);
        dialog.setWindowTitle("История действий");
        dialog.resize(650, 420);

        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);

        QLabel *caption = new QLabel("Журнал операций над сущностями (ActionLogger):", &dialog);
        QListWidget *list_widget = new QListWidget(&dialog);

        const auto &history = manager.get_action_history();
        if (history.empty())
        {
            list_widget->addItem("История действий за текущую сессию пока пуста.");
        }
        else
        {
            for (auto it = history.rbegin(); it != history.rend(); ++it)
            {
                list_widget->addItem(QString::fromStdString(*it));
            }
        }

        QHBoxLayout *btn_layout = new QHBoxLayout();
        QPushButton *close_btn = new QPushButton("Закрыть", &dialog);
        close_btn->setObjectName("secondaryBtn");
        btn_layout->addStretch();
        btn_layout->addWidget(close_btn);

        layout->addWidget(caption);
        layout->addWidget(list_widget, 1);
        layout->addLayout(btn_layout);

        connect(close_btn, &QPushButton::clicked, &dialog, &QDialog::accept);
        dialog.exec();
    }
}