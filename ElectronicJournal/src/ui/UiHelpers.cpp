#include "UiHelpers.h"

#include <QAbstractItemView>
#include <QColor>
#include <QFont>
#include <QHeaderView>

namespace journal::ui::helpers
{
    void configure_modern_table(QTableWidget *table)
    {
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->horizontalHeader()->setHighlightSections(false);
        table->verticalHeader()->setVisible(false);
        table->verticalHeader()->setDefaultSectionSize(42);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setAlternatingRowColors(true);
        table->setShowGrid(false);
        table->setFocusPolicy(Qt::NoFocus);
    }

    QTableWidgetItem *create_grade_badge_item(double value)
    {
        QTableWidgetItem *item = new QTableWidgetItem(QString::number(value, 'f', 2));
        item->setTextAlignment(Qt::AlignCenter);

        QFont bold_font = item->font();
        bold_font.setBold(true);
        item->setFont(bold_font);

        if (value >= 4.5)
        {
            item->setBackground(QColor("#DCFCE7"));
            item->setForeground(QColor("#166534"));
        }
        else if (value >= 3.5)
        {
            item->setBackground(QColor("#DBEAFE"));
            item->setForeground(QColor("#1E40AF"));
        }
        else if (value >= 2.5)
        {
            item->setBackground(QColor("#FEF9C3"));
            item->setForeground(QColor("#854D0E"));
        }
        else if (value > 0.0)
        {
            item->setBackground(QColor("#FEE2E2"));
            item->setForeground(QColor("#991B1B"));
        }
        else
        {
            item->setForeground(QColor("#94A3B8"));
        }

        return item;
    }

    void filter_table(QTableWidget *table, const QString &query)
    {
        QString trimmed = query.trimmed();
        for (int row = 0; row < table->rowCount(); ++row)
        {
            if (trimmed.isEmpty())
            {
                table->setRowHidden(row, false);
                continue;
            }

            bool match = false;
            for (int col = 0; col < table->columnCount(); ++col)
            {
                QTableWidgetItem *item = table->item(row, col);
                if (item != nullptr && item->text().contains(trimmed, Qt::CaseInsensitive))
                {
                    match = true;
                    break;
                }
            }
            table->setRowHidden(row, !match);
        }
    }
}