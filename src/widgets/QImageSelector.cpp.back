#include "QImageSelector.hpp"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

namespace
{
static const QSize WIDGET_MINIMUM_SIZE(300, 300);
const QRect INIT_CROPPING_RECT = QRect();
const QSizeF INIT_PROPORTION = QSizeF(1.0, 1.0);
}  // namespace

QImageSelector::QImageSelector(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(WIDGET_MINIMUM_SIZE);
    setMouseTracking(true);
}

QImageSelector::~QImageSelector() {}

void QImageSelector::setPixmap(const QPixmap& image)
{
    _image = image;
    update();
}

void QImageSelector::setBackgroundColor(const QColor& backgroundColor)
{
    _backgroundColor = backgroundColor;
    update();
}

void QImageSelector::setSelectRectBorderColor(const QColor& borderColor)
{
    _selectRectBorderColor = borderColor;
    update();
}

void QImageSelector::setProportion(const QSizeF& proportion)
{
    // Proportions are stored as side-increment coefficients.
    // Thus, when the size of the selection area changes,
    // the dimensions of its sides are adjusted by an amount
    // that depends on these increment coefficients.

    // Store the proportional relationship of the selection area using side-increment coefficients.
    if (_proportion != proportion) {
        _proportion = proportion;
        // ... calculate the coefficients
        float heightDelta = (float)_proportion.height() / _proportion.width();
        float widthDelta = (float)_proportion.width() / _proportion.height();
        // ... store the coefficients
        _deltas.setHeight(heightDelta);
        _deltas.setWidth(widthDelta);
    }

    // Update the proportions of the selection area
    if (_isProportionFixed) {
        float selectpintRectSideRelation = (float)_selectRect.width() / _selectRect.height();
        float proportionSideRelation = (float)_proportion.width() / _proportion.height();
        // Если область выделения не соответствует необходимым пропорциям обновим её
        if (selectpintRectSideRelation != proportionSideRelation) {
            bool widthShotrerThenHeight = _selectRect.width() < _selectRect.height();
            // ... установим размер той стороны, что длиннее
            if (widthShotrerThenHeight) {
                _selectRect.setHeight(_selectRect.width() * _deltas.height());
            } else {
                _selectRect.setWidth(_selectRect.height() * _deltas.width());
            }
            // ... redraw widget
            update();
        }
    }
}

void QImageSelector::setProportionFixed(const bool isFixed)
{
    if (_isProportionFixed != isFixed) {
        _isProportionFixed = isFixed;
        setProportion(_proportion);
    }
}

// ********
// Protected section

void QImageSelector::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    //
    QPainter widgetPainter(this);
    // Draw the image centered within the widget
    {
        // ... scale the image to fit the widget's dimensions
        QPixmap scaledImage = _image.scaled(this->size(), Qt::KeepAspectRatio, Qt::FastTransformation);
        // ... fill the background
        widgetPainter.fillRect(this->rect(), _backgroundColor);
        // ... draw the image centered within the widget
        if (this->size().height() == scaledImage.height()) {
            widgetPainter.drawPixmap((this->width() - scaledImage.width()) / 2, 0, scaledImage);
        } else {
            widgetPainter.drawPixmap(0, (this->height() - scaledImage.height()) / 2, scaledImage);
        }
    }
    // Draw the selecting area
    {
        // ... if this is the first render after initialization, center the selecting area
        if (_selectRect.isNull()) {
            const int width = WIDGET_MINIMUM_SIZE.width() / 2;
            const int height = WIDGET_MINIMUM_SIZE.height() / 2;
            _selectRect.setSize(QSize(width, height));
            float x = (this->width() -  _selectRect.width()) / 2;
            float y = (this->height() - _selectRect.height()) / 2;
            _selectRect.moveTo(x, y);
        }

        // ... draw the darkened area
        QPainterPath p;
        p.addRect(_selectRect);
        p.addRect(this->rect());
        widgetPainter.setBrush(QBrush(QColor(0, 0, 0, 120)));
        widgetPainter.setPen(Qt::transparent);
        widgetPainter.drawPath(p);
        // Border and control points
        widgetPainter.setPen(_selectRectBorderColor);
        // ... draw the select area rectangle
        {
            widgetPainter.setBrush(QBrush(Qt::transparent));
            widgetPainter.drawRect(_selectRect);
        }
        // ... draw the control points
        {
            widgetPainter.setBrush(QBrush(_selectRectBorderColor));
            // Auxiliary X coordinates
            int leftXCoord = _selectRect.left() - 2;
            int centerXCoord = _selectRect.center().x() - 3;
            int rightXCoord = _selectRect.right() - 2;
            // Auxiliary Y coordinates
            int topYCoord = _selectRect.top() - 2;
            int middleYCoord = _selectRect.center().y() - 3;
            int bottomYCoord = _selectRect.bottom() - 2;
            //
            const QSize pointSize(6, 6);
            //
            QVector<QRect> points;
            points
                // left side
                << QRect(QPoint(leftXCoord, topYCoord), pointSize) << QRect(QPoint(leftXCoord, middleYCoord), pointSize)
                << QRect(QPoint(leftXCoord, bottomYCoord), pointSize)
                // center
                << QRect(QPoint(centerXCoord, topYCoord), pointSize)
                << QRect(QPoint(centerXCoord, middleYCoord), pointSize)
                << QRect(QPoint(centerXCoord, bottomYCoord), pointSize)
                // right side
                << QRect(QPoint(rightXCoord, topYCoord), pointSize)
                << QRect(QPoint(rightXCoord, middleYCoord), pointSize)
                << QRect(QPoint(rightXCoord, bottomYCoord), pointSize);
            //
            widgetPainter.drawRects(points);
        }
        // ... draw dashed lines
        {
            QPen dashPen(_selectRectBorderColor);
            dashPen.setStyle(Qt::DashLine);
            widgetPainter.setPen(dashPen);
            // ... vertical
            widgetPainter.drawLine(QPoint(_selectRect.center().x(), _selectRect.top()),
                                   QPoint(_selectRect.center().x(), _selectRect.bottom()));
            // ... horizontal
            widgetPainter.drawLine(QPoint(_selectRect.left(), _selectRect.center().y()),
                                   QPoint(_selectRect.right(), _selectRect.center().y()));
        }
    }
    //
    widgetPainter.end();
}

void QImageSelector::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        _isMousePressed = true;
        _startMousePos = event->pos();
        _lastStaticSelectRect = _selectRect;
    }
    //
    updateCursorIcon(event->pos());
}

void QImageSelector::mouseMoveEvent(QMouseEvent* event)
{
    QPointF mousePos = event->pos();  // относительно себя (виджета)
    //
    if (!_isMousePressed) {
        // Handling the default state—i.e., the select area's size remains unchanged,
        // and it does not move within the widget
        _cursorPosition = cursorPosition(_selectRect, mousePos);
        updateCursorIcon(mousePos);
    } else if (_cursorPosition != CursorPositionUndefined) {
        // Handling actions performed on the select area
        // ... determine the mouse cursor offset
        QPointF mouseDelta;
        mouseDelta.setX(mousePos.x() - _startMousePos.x());
        mouseDelta.setY(mousePos.y() - _startMousePos.y());
        //
        if (_cursorPosition != CursorPositionMiddle) {
            // ... resize the select area
            QRectF newGeometry = calculateGeometry(_lastStaticSelectRect, _cursorPosition, mouseDelta);
            // ... check if the user is attempting to "flip" the select area inside out
            if (!newGeometry.isNull()) {
                _selectRect = newGeometry;
            }
        } else {
            // ... move the select area
            _selectRect.moveTo(_lastStaticSelectRect.topLeft() + mouseDelta);
        }
        // Redraw the widget
        update();
    }
}

void QImageSelector::mouseReleaseEvent(QMouseEvent* event)
{
    _isMousePressed = false;
    updateCursorIcon(event->pos());
}

// ********
// Private section

namespace
{
// Checks whether a point is near a side coordinate
static bool isPointNearSide(const int sideCoordinate, const int pointCoordinate)
{
    static const int indent = 10;
    return (sideCoordinate - indent) < pointCoordinate && pointCoordinate < (sideCoordinate + indent);
}
}  // namespace

CursorPosition QImageSelector::cursorPosition(const QRectF& selectRect, const QPointF& mousePosition)
{
    CursorPosition cursorPosition = CursorPositionUndefined;
    //
    if (selectRect.contains(mousePosition)) {
        // Two-sided direction
        if (isPointNearSide(selectRect.top(), mousePosition.y())
            && isPointNearSide(selectRect.left(), mousePosition.x()))
        {
            cursorPosition = CursorPositionTopLeft;
        } else if (isPointNearSide(selectRect.bottom(), mousePosition.y())
                   && isPointNearSide(selectRect.left(), mousePosition.x()))
        {
            cursorPosition = CursorPositionBottomLeft;
        } else if (isPointNearSide(selectRect.top(), mousePosition.y())
                   && isPointNearSide(selectRect.right(), mousePosition.x()))
        {
            cursorPosition = CursorPositionTopRight;
        } else if (isPointNearSide(selectRect.bottom(), mousePosition.y())
                   && isPointNearSide(selectRect.right(), mousePosition.x()))
        {
            cursorPosition = CursorPositionBottomRight;
            // One way direction
        } else if (isPointNearSide(selectRect.left(), mousePosition.x())) {
            cursorPosition = CursorPositionLeft;
        } else if (isPointNearSide(selectRect.right(), mousePosition.x())) {
            cursorPosition = CursorPositionRight;
        } else if (isPointNearSide(selectRect.top(), mousePosition.y())) {
            cursorPosition = CursorPositionTop;
        } else if (isPointNearSide(selectRect.bottom(), mousePosition.y())) {
            cursorPosition = CursorPositionBottom;
            // No direction
        } else {
            cursorPosition = CursorPositionMiddle;
        }
    }
    //
    return cursorPosition;
}

void QImageSelector::updateCursorIcon(const QPointF& mousePosition)
{
    QCursor cursorIcon;
    //
    switch (cursorPosition(_selectRect, mousePosition)) {
        case CursorPositionTopRight:
        case CursorPositionBottomLeft:
            cursorIcon = QCursor(Qt::SizeBDiagCursor);
            break;
        case CursorPositionTopLeft:
        case CursorPositionBottomRight:
            cursorIcon = QCursor(Qt::SizeFDiagCursor);
            break;
        case CursorPositionTop:
        case CursorPositionBottom:
            cursorIcon = QCursor(Qt::SizeVerCursor);
            break;
        case CursorPositionLeft:
        case CursorPositionRight:
            cursorIcon = QCursor(Qt::SizeHorCursor);
            break;
        case CursorPositionMiddle:
            cursorIcon = _isMousePressed ? QCursor(Qt::ClosedHandCursor) : QCursor(Qt::OpenHandCursor);
            break;
        case CursorPositionUndefined:
        default:
            cursorIcon = QCursor(Qt::ArrowCursor);
            break;
    }
    //
    this->setCursor(cursorIcon);
}

const QRectF QImageSelector::calculateGeometry(const QRectF& sourceGeometry, const CursorPosition cursorPosition,
                                               const QPointF& mouseDelta)
{
    QRectF resultGeometry;
    //
    if (_isProportionFixed) {
        resultGeometry =
            calculateGeometryWithFixedProportions(sourceGeometry, cursorPosition, mouseDelta, _deltas);
    } else {
        resultGeometry = calculateGeometryWithCustomProportions(sourceGeometry, cursorPosition, mouseDelta);
    }
    // If the user attempts to flip the select area inside out,
    // return a null rectangle
    if ((resultGeometry.left() >= resultGeometry.right()) || (resultGeometry.top() >= resultGeometry.bottom())) {
        resultGeometry = QRect();
    }
    //
    return resultGeometry;
}

const QRectF QImageSelector::calculateGeometryWithCustomProportions(const QRectF& sourceGeometry,
                                                                    const CursorPosition cursorPosition,
                                                                    const QPointF& mouseDelta)
{
    QRectF resultGeometry = sourceGeometry;
    //
    switch (cursorPosition) {
        case CursorPositionTopLeft:
            resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
            break;
        case CursorPositionTopRight:
            resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
            resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            break;
        case CursorPositionBottomLeft:
            resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
            resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            break;
        case CursorPositionBottomRight:
            resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
            resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            break;
        case CursorPositionTop:
            resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
            break;
        case CursorPositionBottom:
            resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
            break;
        case CursorPositionLeft:
            resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            break;
        case CursorPositionRight:
            resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            break;
        default:
            break;
    }
    //
    return resultGeometry;
}

const QRectF QImageSelector::calculateGeometryWithFixedProportions(const QRectF& sourceGeometry,
                                                                   const CursorPosition cursorPosition,
                                                                   const QPointF& mouseDelta, const QSizeF& deltas)
{
    QRectF resultGeometry = sourceGeometry;
    //
    switch (cursorPosition) {
        case CursorPositionLeft:
            resultGeometry.setTop(sourceGeometry.top() + mouseDelta.x() * deltas.height());
            resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            break;
        case CursorPositionRight:
            resultGeometry.setTop(sourceGeometry.top() - mouseDelta.x() * deltas.height());
            resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            break;
        case CursorPositionTop:
            resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
            resultGeometry.setRight(sourceGeometry.right() - mouseDelta.y() * deltas.width());
            break;
        case CursorPositionBottom:
            resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
            resultGeometry.setRight(sourceGeometry.right() + mouseDelta.y() * deltas.width());
            break;
        case CursorPositionTopLeft:
            if ((mouseDelta.x() * deltas.height()) < (mouseDelta.y())) {
                resultGeometry.setTop(sourceGeometry.top() + mouseDelta.x() * deltas.height());
                resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            } else {
                resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
                resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.y() * deltas.width());
            }
            break;
        case CursorPositionTopRight:
            if ((mouseDelta.x() * deltas.height() * -1) < (mouseDelta.y())) {
                resultGeometry.setTop(sourceGeometry.top() - mouseDelta.x() * deltas.height());
                resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            } else {
                resultGeometry.setTop(sourceGeometry.top() + mouseDelta.y());
                resultGeometry.setRight(sourceGeometry.right() - mouseDelta.y() * deltas.width());
            }
            break;
        case CursorPositionBottomLeft:
            if ((mouseDelta.x() * deltas.height()) < (mouseDelta.y() * -1)) {
                resultGeometry.setBottom(sourceGeometry.bottom() - mouseDelta.x() * deltas.height());
                resultGeometry.setLeft(sourceGeometry.left() + mouseDelta.x());
            } else {
                resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
                resultGeometry.setLeft(sourceGeometry.left() - mouseDelta.y() * deltas.width());
            }
            break;
        case CursorPositionBottomRight:
            if ((mouseDelta.x() * deltas.height()) > (mouseDelta.y())) {
                resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.x() * deltas.height());
                resultGeometry.setRight(sourceGeometry.right() + mouseDelta.x());
            } else {
                resultGeometry.setBottom(sourceGeometry.bottom() + mouseDelta.y());
                resultGeometry.setRight(sourceGeometry.right() + mouseDelta.y() * deltas.width());
            }
            break;
        default:
            break;
    }
    //
    return resultGeometry;
}
