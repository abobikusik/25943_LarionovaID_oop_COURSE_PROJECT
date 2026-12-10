/**
 * @file UiHelpers.h
 * @brief Shared UI helper functions for configuring tables, badges, and search filtering
 */

#pragma once

#include <QString>
#include <QTableWidget>
#include <QTableWidgetItem>

namespace journal::ui::helpers
{
    /**
     * @brief Applies unified modern styling and behavior settings to a QTableWidget
     * @param table Pointer to the table widget to configure
     */
    void configure_modern_table(QTableWidget *table);

    /**
     * @brief Creates a centered table cell styled as a pastel badge based on grade value
     * @param value Numeric grade value
     * @return Newly allocated QTableWidgetItem
     */
    QTableWidgetItem *create_grade_badge_item(double value);

    /**
     * @brief Hides or shows table rows depending on whether any cell contains the search query
     * @param table Pointer to the table widget to filter
     * @param query Search substring
     */
    void filter_table(QTableWidget *table, const QString &query);
}