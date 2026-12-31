#include "QImageSelector.hpp"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScrollBar>
#include <QVBoxLayout>

namespace
{
static const QSize WIDGET_MINIMUM_SIZE(300, 300);
const QSize INIT_SELECT_RECT = QSize();
const QSizeF INIT_PROPORTION = QSizeF(1.0, 1.0);
}  // namespace

QImageSelector::QImageSelector(QWidget* parent, const QColor& borderColor)
    : QWidget(parent)
    , _scene(new QGraphicsScene(this))
    , _view(new QGraphicsView(_scene, this))
    , _pixmapItem(_scene->addPixmap(QPixmap()))
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(_view);

    _view->setDragMode(QGraphicsView::ScrollHandDrag);
    _view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    _view->setResizeAnchor(QGraphicsView::AnchorViewCenter);
    _view->setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
    _view->setRenderHint(QPainter::SmoothPixmapTransform, true);
    _view->viewport()->installEventFilter(this);
}

QImageSelector::~QImageSelector() {}

void QImageSelector::setPixmap(const QPixmap& pixmap, bool fitToView)
{
    _pixmapItem->setPixmap(pixmap);
    _scene->setSceneRect(pixmap.rect());
    _view->resetTransform();
    if (fitToView && !pixmap.isNull()) {
        _view->fitInView(_pixmapItem, Qt::KeepAspectRatio);
    }
}

void QImageSelector::close()
{
    _isLeftMousePressed = false;
    if (_band) {
        _band->hide();
    }
    setPixmap(QPixmap());
}

QGraphicsView* QImageSelector::view() const { return _view; }

void QImageSelector::fitInView()
{
    if (!_pixmapItem->pixmap().isNull()) {
        _view->fitInView(_pixmapItem, Qt::KeepAspectRatio);
    }
}

//////////////////////////////////////
// protected
//////////////////////////////////////

void QImageSelector::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        // TODO: detect cursor in existing select areas
        _isLeftMousePressed = true;
        _startMousePos = event->position();
        _endMousePos = _startMousePos;

        if (!_band) {
            _band = new QRubberBand(QRubberBand::Rectangle, _view->viewport());
        }
        _band->setGeometry(QRect(_startMousePos.toPoint(), INIT_SELECT_RECT));
        _band->show();

        qDebug() << "start select " << _startMousePos;
    }
    // TODO
    // updateCursorIcon(event->pos());
}

void QImageSelector::mouseMoveEvent(QMouseEvent* event)
{
    QPointF mousePos = event->position();
    //

    if (_band && _band->isVisible()) {
        _band->setGeometry(QRect(_startMousePos.toPoint(), mousePos.toPoint()).normalized());
    }

    if (_isLeftMousePressed) {
        _endMousePos = mousePos;
        // updateCursorIcon(mousePos);
    }
}

void QImageSelector::mouseReleaseEvent(QMouseEvent* event)
{
    if (_band && event->button() == Qt::LeftButton) {
        _isLeftMousePressed = false;
        _endMousePos = event->pos();
        const QRect viewRect = _band->geometry().normalized();
        _band->hide();

        qDebug() << "select " << _startMousePos << _endMousePos;
        auto shift = viewScrollPoint();
        qDebug() << "select scroll " << _startMousePos + shift << _endMousePos + shift;
        auto width = _pixmapItem->pixmap().width();
        
        // auto height = _pixmapItem->pixmap().height();
        // qDebug() << "image " << width << height;
        // qDebug() << "scene bound " << _pixmapItem->sceneBoundingRect().size();
        // qDebug() << "view scnene " << view()->sceneRect().size();
        // qDebug() << "viewport " << view()->viewport()->size();

        int scrolledWidth = _view->horizontalScrollBar()->maximum() - _view->horizontalScrollBar()->minimum()
                         + _view->viewport()->width();
        // int scrolledHeight =
        //     _view->verticalScrollBar()->maximum() - _view->verticalScrollBar()->minimum() + _view->viewport()->height();

        // qDebug() << "view total " << scrolledWidth <<  scrolledHeight;

        auto scale = (float) width / scrolledWidth;
        qDebug() << "scale " << scale;
        // qDebug() << "select real " << _startMousePos * scale << _endMousePos * scale;
    }

    // updateCursorIcon(event->pos());
}

bool QImageSelector::eventFilter(QObject* watched, QEvent* event)
{
    // if (watched == _view->viewport() && event->type() == QEvent::Wheel) {
    //     auto* wheel = static_cast<QWheelEvent*>(event);
    //     const double factor = wheel->angleDelta().y() > 0 ? 1.15 : (1.0 / 1.15);
    //     _view->scale(factor, factor);
    //     return true;
    // }

    if (watched == _view->viewport()) {
        switch (event->type()) {
            case QEvent::MouseButtonPress: {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
                mousePressEvent(mouseEvent);
                return true;
            }
            case QEvent::MouseMove: {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
                mouseMoveEvent(mouseEvent);
                return true;
            }
            case QEvent::MouseButtonRelease: {
                QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
                mouseReleaseEvent(mouseEvent);
                return true;
            }
        }
    }

    return QWidget::eventFilter(watched, event);
}

//////////////////////////////////////
// private
//////////////////////////////////////

QPoint QImageSelector::viewScrollPoint()
{
    int x = _view->horizontalScrollBar()->value();
    int y = _view->verticalScrollBar()->value();

    return QPoint(x, y);
}
