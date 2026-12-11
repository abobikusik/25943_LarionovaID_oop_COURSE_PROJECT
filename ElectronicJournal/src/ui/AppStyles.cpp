#include "AppStyles.h"

namespace journal::ui::styles
{
    QString get_main_stylesheet()
    {
        return R"(
            QMainWindow, QDialog {
                background-color: #F8FAFC;
            }
            QWidget {
                font-family: "Segoe UI", "Ubuntu", "Inter", sans-serif;
                font-size: 13px;
                color: #1E293B;
            }
            QMenuBar {
                background-color: #FFFFFF;
                border-bottom: 1px solid #E2E8F0;
                padding: 4px 8px;
            }
            QMenuBar::item {
                padding: 6px 12px;
                border-radius: 6px;
            }
            QMenuBar::item:selected {
                background-color: #EEF2FF;
                color: #4F46E5;
            }
            QMenu {
                background-color: #FFFFFF;
                border: 1px solid #E2E8F0;
                border-radius: 8px;
                padding: 4px;
            }
            QMenu::item {
                padding: 6px 24px;
                border-radius: 4px;
            }
            QMenu::item:selected {
                background-color: #EEF2FF;
                color: #4F46E5;
            }
            #pageTitle {
                font-size: 22px;
                font-weight: 700;
                color: #0F172A;
            }
            #pageSubtitle {
                font-size: 13px;
                color: #64748B;
            }
            #kpiCard, #formCard {
                background-color: #FFFFFF;
                border: 1px solid #E2E8F0;
                border-radius: 10px;
            }
            #kpiTitle {
                font-size: 12px;
                font-weight: 600;
                color: #64748B;
            }
            #kpiValue {
                font-size: 22px;
                font-weight: 700;
                color: #4F46E5;
            }
            #badgeInfo {
                background-color: #EEF2FF;
                color: #4338CA;
                font-weight: 600;
                padding: 7px 12px;
                border-radius: 6px;
            }
            QTabWidget::pane {
                background-color: #FFFFFF;
                border: 1px solid #E2E8F0;
                border-radius: 10px;
                top: -1px;
            }
            QTabBar::tab {
                background-color: transparent;
                color: #64748B;
                font-weight: 600;
                padding: 10px 18px;
                margin-right: 4px;
                border-top-left-radius: 8px;
                border-top-right-radius: 8px;
            }
            QTabBar::tab:hover {
                color: #1E293B;
                background-color: #F1F5F9;
            }
            QTabBar::tab:selected {
                background-color: #FFFFFF;
                color: #4F46E5;
                border: 1px solid #E2E8F0;
                border-bottom: 2px solid #4F46E5;
            }
            QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit {
                background-color: #FFFFFF;
                border: 1px solid #CBD5E1;
                border-radius: 6px;
                padding: 6px 10px;
                min-height: 20px;
            }
            QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus, QDateEdit:focus {
                border: 1px solid #4F46E5;
            }
            QComboBox QAbstractItemView {
                background-color: #FFFFFF;
                color: #1E293B;
                border: 1px solid #E2E8F0;
                border-radius: 8px;
                padding: 4px;
                selection-background-color: #EEF2FF;
                selection-color: #4F46E5;
                outline: 0;
            }
            QComboBox QAbstractItemView::item {
                padding: 6px 10px;
                border-radius: 4px;
            }
            QComboBox QAbstractItemView::item:hover {
                background-color: #EEF2FF;
                color: #4F46E5;
            }
            QCalendarWidget QWidget {
                background-color: #FFFFFF;
                color: #1E293B;
            }
            QCalendarWidget QToolButton {
                color: #1E293B;
                background-color: #F1F5F9;
                border: 1px solid #E2E8F0;
                border-radius: 4px;
                padding: 4px 8px;
                font-weight: 600;
            }
            QCalendarWidget QToolButton:hover {
                background-color: #EEF2FF;
                color: #4F46E5;
            }
            QCalendarWidget QMenu {
                background-color: #FFFFFF;
                color: #1E293B;
            }
            QCalendarWidget QSpinBox {
                background-color: #FFFFFF;
                color: #1E293B;
            }
            QCalendarWidget QAbstractItemView:enabled {
                background-color: #FFFFFF;
                color: #1E293B;
                selection-background-color: #4F46E5;
                selection-color: #FFFFFF;
            }
            QCalendarWidget QAbstractItemView:disabled {
                color: #CBD5E1;
            }
            #searchInput {
                background-color: #F8FAFC;
                border: 1px solid #E2E8F0;
            }
            #searchInput:focus {
                background-color: #FFFFFF;
                border: 1px solid #4F46E5;
            }
            QPushButton {
                border-radius: 6px;
                padding: 8px 16px;
                font-weight: 600;
            }
            #primaryBtn {
                background-color: #4F46E5;
                color: #FFFFFF;
                border: none;
            }
            #primaryBtn:hover {
                background-color: #4338CA;
            }
            #primaryBtn:pressed {
                background-color: #3730A3;
            }
            #dangerBtn {
                background-color: #FEE2E2;
                color: #DC2626;
                border: 1px solid #FECACA;
            }
            #dangerBtn:hover {
                background-color: #FECACA;
            }
            #secondaryBtn {
                background-color: #F1F5F9;
                color: #334155;
                border: 1px solid #CBD5E1;
            }
            #secondaryBtn:hover {
                background-color: #E2E8F0;
            }
            QTableWidget {
                background-color: #FFFFFF;
                alternate-background-color: #F8FAFC;
                border: 1px solid #E2E8F0;
                border-radius: 8px;
                selection-background-color: #EEF2FF;
                selection-color: #1E293B;
            }
            QTableWidget::item {
                padding: 6px 10px;
                border-bottom: 1px solid #F1F5F9;
            }
            QListWidget {
                background-color: #FFFFFF;
                color: #1E293B;
                border: 1px solid #E2E8F0;
                border-radius: 8px;
                padding: 4px;
                selection-background-color: #EEF2FF;
                selection-color: #1E293B;
                outline: 0;
            }
            QListWidget::item {
                color: #1E293B;
                padding: 6px 8px;
                border-bottom: 1px solid #F1F5F9;
                border-radius: 4px;
            }
            QListWidget::item:hover {
                background-color: #F8FAFC;
                color: #1E293B;
            }
            QListWidget::item:selected {
                background-color: #EEF2FF;
                color: #1E293B;
            }
            QHeaderView::section {
                background-color: #F8FAFC;
                color: #475569;
                font-weight: 700;
                font-size: 12px;
                padding: 10px;
                border: none;
                border-bottom: 1px solid #E2E8F0;
            }
            QStatusBar {
                background-color: #FFFFFF;
                border-top: 1px solid #E2E8F0;
                color: #64748B;
            }
        )";
    }
}