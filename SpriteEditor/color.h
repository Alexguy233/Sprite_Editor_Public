#ifndef COLOR_H
#define COLOR_H

/**
 * This is a class created to contain the RGBA values of a color to be used with the sprite editor program.
 * @author Drew Broadbent and Alex Goff
 * @date March 25, 2025
 * Reviewed by: Amanda Stofey
 */

#include <QColor>
class Color {

private:
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
public:
    // ========================== Rule of threes ==========================

    /**
     * Default constructor, initializing a color object with all RGBA values set to 0.
     */
    Color();

    /**
     * Color copy constructor
     */
    Color(const Color& other);

    /**
     * Creates a color object from a QColor object
     */
    Color(const QColor& other);

    /**
     * Assignment Operator
     */
    Color& operator=(Color other);

    /**
     * Equals operator
     */
    bool operator==(const Color& other);

    /**
     * Color destructor
     */
    ~Color();

    /**
     * Color constructor, initializing a color object with the set RGBA values. Each value has a minimum of 0 and a maximum of 255. With the exception of the alpha value, which ranges from 0 to 1.
     * @param r - The color's red value.
     * @param g - The color's green value.
     * @param b - The color's blue value.
     * @param a - The color's alpha value.
     */
    Color(int r, int g, int b, int a);

    /**
     * Color json constructor
     */
    Color(std::string jsonString);

    /**
     * Color json exporter
     */
    std::string getJSON();


    // ========================== Methods ==========================

    /**
     * Blends between two colors, handling transparency
     * @param base - Existing color to blend from
     * @param top - New color to blend too
     * @return
     */
    Color blend(const Color& top);

    /**
     * Retrieves the color's red value.
     * @return int value representing the color's red value
     */
    int getRed();

    /**
     * Retrieves the color's green value.
     * @return int value representing the color's green value
     */
    int getGreen();

    /**
     * Retrieves the color's blue value.
     * @return int value representing the color's blue value
     */
    int getBlue();

    /**
     * Retrieves the color's alpha value.
     * @return int value representing the color's alpha value
     */
    int getAlpha();



};

#endif // COLOR_H
