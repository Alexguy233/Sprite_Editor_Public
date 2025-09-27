#include "drawingcanvas.h"
#include "point.h"
#include "color.h"
#include "qevent.h"
DrawingCanvas::DrawingCanvas(QWidget *parent) : QLabel(parent)
{

}

void DrawingCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        QPoint localPos = event->pos();
        Point lastPoint = Point(localPos.x(), localPos.y());
        emit pixelDrawn(lastPoint, currentColor, this->width(), this->height(), horizontalPadding, verticalPadding);
    }
}

void DrawingCanvas::changeCurrentColor(QColor newColor) {
    currentColor = newColor;
}

void DrawingCanvas::changePadding(int imageWidth, int imageHeight) {
    horizontalPadding = (this->width() - imageWidth)/2;
    verticalPadding = (this->height() - imageHeight)/2;
}
