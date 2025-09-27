#ifndef DRAWINGCANVAS_H
#define DRAWINGCANVAS_H
#include <QWidget>
#include <QLabel>
#include <QColor>
#include "point.h"
#include "color.h"
#include "frame.h"

/**
 * This is a class made to enable a QLabel object to draw and display an image.
 * @author Amanda Stofey
 * @date March 27th, 2025
 * Reviewed by: Drew Broadbent
 */
class DrawingCanvas : public QLabel
{
    Q_OBJECT
public:
    /**
     * The constructor for the drawing canvas
     */
    explicit DrawingCanvas(QWidget *parent = nullptr);
    /**
     * Detects when a mouse is clicked within this widget.
     */
    void mousePressEvent(QMouseEvent* event);

signals:

    /**
     * Draws a pixel at the given location based off the containers width/height and the padding between the container and the
     * image.
     * @param p - The point to draw
     * @param c - The color to draw at that point
     * @param containerWidth - The width of the container for the image
     * @param containerHeight - The height of the container for the image
     * @param horizontalPadding - The padding between the sides of the container and the sides of the image
     * @param verticalPadding - The padding between the top and bottom of the container and the top and bottom of the image.
     */
    void pixelDrawn(Point p, Color c, int containerWidth, int containerHeight, int horizontalPadding, int verticalPadding);

private:
    QColor currentColor;
    int horizontalPadding;
    int verticalPadding;



public slots:
    /**
     * Changes the current Color to a new QColor object
     */
    void changeCurrentColor(QColor newColor);

    /**
     * Changes the horizontal and vertical padding of the QImage that is drawn.
     */
    void changePadding(int imageWidth, int imageHeight);

};

#endif // DRAWINGCANVAS_H
