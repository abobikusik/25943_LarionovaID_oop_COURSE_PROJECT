/**
 * @file AppStyles.h
 * @brief Application-wide Qt Style Sheet (QSS) definitions
 */

#pragma once

#include <QString>

namespace journal::ui::styles
{
    /**
     * @brief Returns the main light-theme QSS stylesheet for the application
     * @return QString containing CSS rules for widgets, tables, tabs, and dialogs
     */
    QString get_main_stylesheet();
}