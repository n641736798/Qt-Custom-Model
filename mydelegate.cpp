#include "mydelegate.h"
#include "mytablemodel.h"
#include <QPainter>
#include <QStyleOptionProgressBar>

MyDelegate::MyDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{}

void MyDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();

    // 绘制选中背景
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect, option.palette.highlight());
        painter->setPen(option.palette.highlightedText().color());
    } else {
        painter->setPen(option.palette.text().color());
    }

    if (index.column() == 1) { // 状态列
        bool status = index.data(MyTableModel::StatusRole).toBool();
        QRect indicatorRect = option.rect.adjusted(5, 5, -option.rect.width() + 20, -5);
        painter->setBrush(status ? Qt::green : Qt::red);
        painter->setPen(Qt::black);
        painter->drawEllipse(indicatorRect);

        // 绘制文本
        QString text = status ? "正常" : "报警";
        painter->drawText(option.rect.adjusted(30, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, text);
    } else if (index.column() == 2) { // 温度列
        int temp = index.data(MyTableModel::TemperatureRole).toInt();
        // 绘制进度条背景
        QRect progressRect = option.rect.adjusted(5, 5, -5, -5);
        painter->setBrush(Qt::lightGray);
        painter->drawRect(progressRect);

        // 绘制进度条
        int progressWidth = progressRect.width() * qBound(0, temp, 100) / 100;
        QRect fillRect = progressRect.adjusted(0, 0, progressWidth - progressRect.width(), 0);
        QColor color = temp < 60 ? Qt::green : (temp < 80 ? Qt::yellow : Qt::red);
        painter->setBrush(color);
        painter->drawRect(fillRect);

        // 绘制温度文本
        painter->drawText(progressRect, Qt::AlignCenter, QString("%1 ℃").arg(temp));
    } else { // 其他列正常绘制文本
        painter->drawText(option.rect.adjusted(5, 0, -5, 0), Qt::AlignVCenter | Qt::AlignLeft, index.data().toString());
    }

    painter->restore();
}
