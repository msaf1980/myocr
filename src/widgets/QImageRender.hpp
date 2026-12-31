#pragma once

#include <QGraphicsView>
#include <QLabel>
#include <QWidget>

class QImageRender : public QObject
{
    Q_OBJECT
  public:
    QImageRender(QWidget* parent = 0);

    void set(QPixmap pixmap);
    void close();
    QWidget* widget();

  protected:
    // QGraphicsScene* _scene;
    // QGraphicsView* _view;
    QLabel* _label;
};
