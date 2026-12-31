#include "QTableSelector.hpp"

#include <QMouseEvent>
#include <QKeyEvent>

void QTableSelector::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QModelIndex index = indexAt(event->pos());
        if (index.isValid()) {
            emit leftDoubleClicked(index);
        }
    }
    QTableView::mouseDoubleClickEvent(event);
}

void QTableSelector::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        QModelIndex index = currentIndex();
        if (index.isValid()) {
            emit enterPressed(index);
        }
    }
    QTableView::keyPressEvent(event);
}
