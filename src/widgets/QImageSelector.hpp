#pragma once

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMouseEvent>
#include <QRubberBand>
#include <QWidget>

class QImageSelector : public QWidget
{
    Q_OBJECT

  public:
    QImageSelector(QWidget* parent = 0, const QColor& borderColor = QColorConstants::Red);
    ~QImageSelector();

  public slots:

  public:
    // Set the image pixmap
    void setPixmap(const QPixmap& pixmap, bool fitToView = true);
    // Set the border color of the crop selection area
    void setSelectRectBorderColor(const QColor& borderColor);
    // Close image
    void close();

    QGraphicsView* view() const;
    void fitInView();

  protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
    virtual void mouseReleaseEvent(QMouseEvent* event);

  private:
    // Whether the left mouse button is pressed
    bool _isLeftMousePressed;
    // Initial cursor position when start the selection area
    QPointF _startMousePos;
    // End cursor position when start the selection area
    QPointF _endMousePos;

    QGraphicsScene* _scene;
    QGraphicsView* _view;
    QGraphicsPixmapItem* _pixmapItem;
    QRubberBand* _band = nullptr;

    QPoint viewScrollPoint();
};
