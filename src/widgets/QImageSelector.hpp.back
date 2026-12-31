#pragma once

#include <QWidget>

enum CursorPosition
{
    CursorPositionUndefined,
    CursorPositionMiddle,
    CursorPositionTop,
    CursorPositionBottom,
    CursorPositionLeft,
    CursorPositionRight,
    CursorPositionTopLeft,
    CursorPositionTopRight,
    CursorPositionBottomLeft,
    CursorPositionBottomRight
};

class QImageSelector : public QWidget
{
    Q_OBJECT

public:
    QImageSelector(QWidget *parent = 0);
    ~QImageSelector();

public slots:
    // Set the image pixmap
	void setPixmap(const QPixmap& image);
	// Set the background color of the cropping widget
	void setBackgroundColor(const QColor& backgroundColor);
	// Set the border color of the crop selection area
	void setSelectRectBorderColor(const QColor& borderColor);
	// Set the aspect ratio for the selection area
	void setProportion(const QSizeF& proportion);
	// Use a fixed aspect ratio for the selection area
	void setProportionFixed(const bool isFixed);

public:


protected:
	virtual void paintEvent(QPaintEvent* event);
	virtual void mousePressEvent(QMouseEvent* event);
	virtual void mouseMoveEvent(QMouseEvent* event);
	virtual void mouseReleaseEvent(QMouseEvent* event);

private:
    // Determine the cursor's position relative to the widget
	CursorPosition cursorPosition(const QRectF& selectRect, const QPointF& mousePosition);
	// Update the cursor icon based on the mouse position
	void updateCursorIcon(const QPointF& mousePosition);
	// Calculate the widget's geometry after a mouse-driven modification
	// --------
    // Contracts:
    // 1. This method should only be called while a mouse button is held down
    //    (i.e., during widget movement or resizing)
	// --------
	// Returns a null rectangle if the calculation fails
	const QRectF calculateGeometry(
			const QRectF& sourceGeometry,
			const CursorPosition cursorPosition,
			const QPointF& mouseDelta
			);
    // Calculate the widget's geometry after a mouse-driven modification
    // This method modifies the widget without preserving its original aspect ratio
    // ------
    // Contracts:
    // 1. This method should only be called while a mouse button is held down
    //    (i.e., during widget movement or resizing)
	const QRectF calculateGeometryWithCustomProportions(
			const QRectF& sourceGeometry,
			const CursorPosition cursorPosition,
			const QPointF& mouseDelta
			);
    // Get the widget's size after it has been resized via the mouse
    // This method resizes the widget while maintaining its original aspect ratio
    // ------
    // Contracts:
    // 1. This method must only be called while a mouse button is held down
    //    (i.e., during the movement or resizing of the widget)
	const QRectF calculateGeometryWithFixedProportions(const QRectF &sourceGeometry,
												 const CursorPosition cursorPosition,
												 const QPointF &mouseDelta,
												 const QSizeF &deltas
                                                 );

private:
    // Image to be cropped
	QPixmap _image;
	// Selection area
	QRectF _selectRect;
	// Last fixed selection area
	QRectF _lastStaticSelectRect;
	// Cursor position relative to the selection area
	CursorPosition _cursorPosition;
	// Whether the left mouse button is pressed
	bool _isMousePressed;
	// Whether the selection area's aspect ratio is fixed
	bool _isProportionFixed;
	// Initial cursor position when resizing the selection area
	QPointF _startMousePos;
    // Aspect ratio
	QSizeF _proportion;
    // Increments (deltas)
    // width  - increment along the x-axis
    // height - increment along the y-axis
    QSizeF _deltas;
	// Background color behind the image
	QColor _backgroundColor;
	// Color of the selection area border
	QColor _selectRectBorderColor;
};
