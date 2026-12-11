/**
 * @file MainWindow.h
 * @brief Header file for the MainWindow class
 */

#pragma once

#include <string>

#include <QCloseEvent>
#include <QLabel>
#include <QMainWindow>

#include "AnalyticsTab.h"
#include "GradesTab.h"
#include "GroupSheetTab.h"
#include "StudentsTab.h"
#include "SubjectsTab.h"
#include "core/JournalManager.h"
#include "storage/JsonStorage.h"

namespace journal::ui
{
    /**
     * @class MainWindow
     * @brief Main graphical window of the Electronic Journal application
     *
     * Coordinates KPI summary cards, modular tabs, and JSON file persistence
     */
    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    private:
        JournalManager &manager;       ///< Reference to the core business logic facade
        JsonStorage &storage;          ///< Reference to the JSON storage handler
        std::string default_file_path; ///< Path to the default JSON data file

        // Summary KPI labels
        QLabel *total_students_label = nullptr; ///< Displays total number of students
        QLabel *total_subjects_label = nullptr; ///< Displays total number of subjects
        QLabel *total_grades_label = nullptr;   ///< Displays total number of grades
        QLabel *overall_avg_label = nullptr;    ///< Displays overall average grade

        // Modular tabs
        StudentsTab *students_tab = nullptr;      ///< Students management tab
        SubjectsTab *subjects_tab = nullptr;      ///< Subjects management tab
        GroupSheetTab *group_sheet_tab = nullptr; ///< Group grade sheet tab
        GradesTab *grades_tab = nullptr;          ///< Grades management tab
        AnalyticsTab *analytics_tab = nullptr;    ///< Analytics and ranking tab

        /**
         * @brief Builds the window layout, KPI cards, tabs, and signal-slot connections
         */
        void setup_ui();

        /**
         * @brief Refreshes KPI cards and all tab widgets
         */
        void refresh_all();

        /**
         * @brief Updates the four top KPI summary cards with fresh statistics
         */
        void refresh_kpi_cards();

    protected:
        /**
         * @brief Saves journal data to JSON before closing the main window
         * @param event Close event pointer
         */
        void closeEvent(QCloseEvent *event) override;

    private slots:
        /**
         * @brief Opens a file dialog and saves current journal data to a JSON file
         */
        void on_save_json();

        /**
         * @brief Opens a file dialog and loads journal data from a JSON file
         */
        void on_load_json();

        /**
         * @brief Opens a dialog displaying the polymorphic ActionLogger history
         */
        void on_show_history();

    public:
        /**
         * @brief Constructs the main window and loads existing data if available
         * @param journal_manager Reference to the JournalManager instance
         * @param json_storage Reference to the JsonStorage instance
         * @param file_path Default JSON file path for auto-load and auto-save
         * @param parent Optional parent widget
         */
        explicit MainWindow(JournalManager &journal_manager,
                            JsonStorage &json_storage,
                            const std::string &file_path = "journal_data.json",
                            QWidget *parent = nullptr);

        /**
         * @brief Default virtual destructor
         */
        ~MainWindow() override = default;
    };
}