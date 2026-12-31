#include "QImageRender.hpp"

#include <QGraphicsScene>
#include <QtWidgets/QWidget>

QImageRender::QImageRender(QWidget* parent)
{
    // _scene = new QGraphicsScene(parent);
    // _view = new QGraphicsView(_scene, parent);
    _label = new QLabel(parent);
}

void QImageRender::set(QPixmap pixmap)
{
    _label->setPixmap(pixmap);
    // _label->setText("test");
    // _view->scene()->addPixmap(pixmap);
    // _view->show();
}

void QImageRender::close()
{
    _label->setPixmap(QPixmap());
}

QWidget* QImageRender::widget() { return _label; }
