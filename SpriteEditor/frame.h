#ifndef FRAME_H
#define FRAME_H

/**
 * This class is used to create a Frame object that stores the layers of a frame.
 * @author Amanda Stofey and Marcus Walker
 * @date March 26th, 2025
 * Reviewed by: Alex Goff
 */

#include <vector>
#include "layer.h"

using std::vector;

class Frame {
private:
    vector<Layer*> layers;
    int height = 10;
    int width = 10;

public:
    // ========================== Rule of threes ==========================

    /**
     * Default constructor, initializes an empty Frame with one layer in the
     * backing data type.
     */
    Frame();

    /**
     * Frame constructor, intitializes a new empty Frame with the given length and width.
     * @param length
     * @param width
     */
    Frame(int length, int width);

    /**
     * Frame Copy constructor, initializing a new frame with matching layers, length, and width.
     */
    Frame(const Frame& other);

    /**
     * Frame destructor.
     */
    ~Frame();

    /**
     * Frame json constructor
     */
    Frame(std::string jsonString);

    /**
     * Frame json exporter
     */
    std::string getJSON();

    // ========================== Methods ==========================

    /**
     * Updates all layers to match a new canvas size. Should only be called from the project.
     */
    void updateFrameSize(int length, int width);

    /**
     * Adds a new empty layer to the top of the layer list.
     */
    void addLayer();

    /**
     * Removes a layer located at the given index.
     */
    void removeLayer(int index);

    /**
     * Copies a layer located at the given index and adds it to the top of the original layer.
     */
    void copyLayer(int index);

    /**
     * Gets a layer at a specific index.
     * @param index of the targetted layer.
     * @return desired layer
     */
    Layer* getLayer(int index);

    /**
     * Gets all the layers and compiles it down to a color array that can be used for rendering
     * the final image. Also to show a preview in the frame timeline.
     * @return resulting flatteded frame result
     */
    Color** getFlattenedFrame();

    /**
     * Retrieves the amount of layers in the frame.
     */
    int getLayerCount();

    /**
     * This method gets the top most layer of this frame object.
     * @return a pointer to the top most layer
     */
    Layer* getTopLayer();

};

#endif // FRAME_H
