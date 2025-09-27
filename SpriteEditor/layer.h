#ifndef LAYER_H
#define LAYER_H

/**
 * This class creates a layer object that stores a 2D array of color objects that represent each pixel to be drawn.
 * @author Drew Broadbent and Alex Goff
 * @date March 26th, 2025
 * Reviewed by: Marcus Walker
 */

#include "color.h"
#include "point.h"

class Layer {
private:
    int length;
    int height;
    bool visible = true;

    /**
     * Represents the image information for the layer. The pixel at (0,0) is assumed to be the top-left most pixel.
     */
    Color** pixelArray;
public:
    // ========================== Rule of threes ==========================

    /**
     * Default constructor, initializes an empty layer with a length and width of 0.
     */
    Layer();

    /**
     * Layer constructor, initializes a new empty layer with the specified length and width. Each pixel is set to a default color of (0,0,0,0).
     * @param length - The length of the layer
     * @param width - The width of the layer
     */
    Layer(int length, int width);

    /**
     * Layer copy constructor, initializing a new layer with the same length, width, and pixels.
     */
    Layer(const Layer& other);

    /**
     * Layer destructor.
     */
    ~Layer();

    /**
     * Layer json constructor
     */
    Layer(std::string jsonString);

    /**
     * Layer json exporter
     */
    std::string getJSON();

    // ========================== Methods ==========================

    /**
     * draws the pixel located at the specified point, adding a color to it.
     * @param pt - The pixel to set the color of.
     * @param c - The color to set the pixel to.
     */
    void drawPixel(Point pt, Color c);

    /**
     * Erases the pixel located at the specified point by setting it to an empty color (0, 0, 0, 0).
     * @param pt - The pixel to remove the color of.
     */
    void erasePixel(Point pt);

    /**
     * Fills in the pixels from the specified point and outward to all adjacent pixels that have the matching colors.
     * @param pt - The point to fill from.
     * @param c - The color to fill with.
     */
    void fillFromPixel(Point pt, Color c);

    /**
     * Retrieves a color value from a specific pixel in the layer.
     * @param pt - The point where the pixel exists in the layer.
     * @return - The color of the pixel. Will be an empty color if no pixel is found.
     */
    Color getColor(Point pt);

    /**
     * Resizes the layer to match the canvas's length/width. Should only be called from the Frame.
     * @param length - The new length of the canvas.
     * @param width - The new width of the canvas.
     */
    void setLayerSize(int length, int width);

    /**
     * returns the width of the current layer
     * @return an int value representing the width of the layer
     */
    int getLayerWidth();

    /**
     * sets the visibility of the current layer to a new value.
     * @param newVisible = A boolean value to set the current layer's visibility too.
     */
    void setVisible(bool newVisible);

    /**
     * returns the boolean value representing the visibility of the layer.
     * @return true if layer is visible, false if not.
     */
    bool getVisible();
};

#endif // LAYER_H
