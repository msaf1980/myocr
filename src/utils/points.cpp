#include "points.hpp"

int limit(int a, int min, int max) {
    if (a < min) {
        a = min;        
    } else if (a > max) {
        a = max;
    }

    return a;
}

int abs(int a, int b) {
    if (a < b) {
        return b - a;
    } else {
        return a - b;
    }
}

QRect selectedRect(QPoint a, QPoint b, int maxWidth, int maxHeight)
{
    int aX = limit(a.x(), 0, maxWidth);
    int aY = limit(a.y(), 0, maxHeight);

    int bX = limit(b.x(), 0, maxWidth);
    int bY = limit(b.y(), 0, maxHeight);

    if (aX < bY) {
        return QRect(QPoint(aX, aY), QPoint(bX, bY));
    } else {
        return QRect(QPoint(bX, bY), QPoint(aX, aY));
    }
}
