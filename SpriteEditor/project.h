#ifndef PROJECT_H
#define PROJECT_H

/**
 * This class creates a project object that stores a vector of frames that make up the animation of the
 * sprite.
 * @author Amanda Stofey and Marcus Walker
 * @date March 27th, 2025
 * Reviewed by: Drew Broadbent
 */

#include <vector>
#include "frame.h"
#include "color.h"

using std::vector;

class Project{
private:
    vector<Frame*> frames;
    int canvasLength = 0;
    int canvasHeight = 0;

    /**
     * Zero-based indexer to show what frame is currently being edited.
     */
    int currentFrameIndex;
public:
    // ========================== Rule of threes ==========================

    /**
     * Default constructor, initializes an empty project with one frame
     * in the backing data type(s).
     */
    Project();

    /**
     * Project constructor, initializes a new empty project with the specified length and width for the canvas.
     * @param length - Starting length of the canvas.
     * @param width - Starting width of the canvas.
     */
    Project(int length, int width);

    /**
     * Project copy constructor.
     */
    Project(const Project& other);
    /**
     * Project destructor.
     */
    ~Project();

    /**
     * Project Json constructor
     */
    Project(std::string jsonString);

    /**
     * Project Json exporter
     */
    std::string getJSON();

    // ========================== Methods ==========================

    /**
     * Resizes the canvas to a new length and width.
     * @param length - The new length of the canvas.
     * @param width - The new width of the canvas.
     */
    void setCanvasSize(int length, int width);

    /**
     * Adds a color to the swatch list.
     */
    void addSwatch(Color c);

    /**
     * Removes a swatch at the given index from the swatch list.
     */
    void removeSwatch(int index);

    /**
     * Adds a new frame to the end of the frame list, created as a duplicate of the current frame.
     */
    void addFrame();

    /**
     * Removes the current frame from the frame list.
     */
    void removeFrame();

    /**
     * Sets the current frame to the given index.
     */
    void setCurrentFrameIndex(int index);

    /**
     * Gets the index of the currentFrame being edited.
     * @return an int value
     */
    int getCurrentFrameIndex();

    /**
     * Retrieves the frame at the given index.
     */
    Frame* getFrame(int index);

    /**
     * Exports all frames into individual files so the user can handle the files
     * themselves.
     */
    void exportAllFrames();

    /**
     * Gets the current total number of frames.
     * @return an int representing the total number of frames within the project.
     */
    int getNumFrames();

    /**
     * Retrieves the project's canvas length.
     */
    int getWidth();

    /**
     * Retrieves the project's canvas width.
     */
    int getHeight();
};

#endif // PROJECT_H
