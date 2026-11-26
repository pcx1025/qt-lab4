#include "sexdelegate.h"

#include <QApplication>
#include <QComboBox>
#include <QPainter>

SexDelegate::SexDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void SexDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                        const QModelIndex &index) const
{
    // 把数据库中的 0/1 显示为 女/男
    QStyleOptionViewItem opt = option;
    initStyleOption(&opt, index);
    const int v = index.data(Qt::EditRole).toInt();
    opt.text = (v == 1) ? QStringLiteral("男") : QStringLiteral("女");

    QStyle *style = opt.widget ? opt.widget->style() : QApplication::style();
    style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, opt.widget);
}

QWidget *SexDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &,
                                   const QModelIndex &) const
{
    QComboBox *editor = new QComboBox(parent);
    editor->addItem(QStringLiteral("女"));
    editor->addItem(QStringLiteral("男"));
    return editor;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QComboBox *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    combo->setCurrentIndex(index.data(Qt::EditRole).toInt() == 1 ? 1 : 0);
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    QComboBox *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    model->setData(index, combo->currentIndex(), Qt::EditRole);
}

void SexDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                                       const QModelIndex &) const
{
    editor->setGeometry(option.rect);
}
