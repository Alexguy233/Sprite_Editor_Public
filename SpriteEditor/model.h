#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QImage>
#include <QPixmap>
#include "point.h"
#include "color.h"
#include "project.h"

/**
 * This class creates a Model object that keeps track of the current project and methods to modify it.
 * @author Drew Broadbent, Alex Goff, Amanda Stofey
 * @date March 28th, 2025
 * Reviewed by: Drew Broadbent and Alex Goff
 */
class Model: public QObject
{
    Q_OBJECT
public:
    Model();

private:
    Project* currentProject;
    Frame* currentFrame;
    Layer* currentLayer;
    int layerIndex;
    QImage image;
    bool fill = false;
    int displayIndex = 0;

signals:
    /**
     * A signal that is emitted when a new Pixmap is created.
     * @param pixmap - The new pixmap that is created.
     */
    void newPixmap(QPixmap pixmap);

    /**
     * A signal that is emitted when the size the frames vector changes.
     * @param numFrames - The total number of frames within the vector.
     */
    void newFrameMaximum(int numFrames);

    /**
     * A signal that is emitted when a frame is removed.
     */
    void frameRemoved();

    /**
     * A signal that is emitted when a new frame needs to be displayed to the preview.
     * @param pixmap - The new pixmap created from the frame.
     */
    void displayFrame(QPixmap pixmap);

    /**
     * Signals to the view that a new project has been loaded and that
     * project info needs to be reset
     * @param width - Width of the project
     * @param height - Height of the probject
     * @param frameCount - number of frames in the project
     */
    void resetProject(int width, int height, int frameCount);

public slots:
    /**
     * This method draws a pixel at the given point with the given color relative to teh container width, height, and padding.
     * @param p - The point at which a pixel is to be drawn.
     * @param c - The color that the pixel will be drawn in.
     * @param containerWidth - The width of the container of the image.
     * @param containerHeight - The height of the container of the image.
     * @param horizontalPadding - The horizontal padding between the sides of the container and the image.
     * @param verticalPadding - The padding between the top/bottom of the container and the image.
     */
    void drawPoint(Point p, Color c, int containerWidth, int containerHeight, int horizontalPadding, int verticalPadding);

    /**
     * This method is called anytime the drawing is updated.
     */
    void update();

    /**
     * A method used to call AddLayer on the current project object.
     */
    void modelLayerAdd();

    /**
     * A method used to call removeLayer on the current project object at the given index.
     * @param index - The index of the layer to be removed.
     */
    void modelLayerRemove(int index);

    /**
     * A method used to call the setSelectedLayer on the current project to be the layer at the given index.
     * @param index - The index of the layer to be selected.
     */
    void modelLayerSetSelected(int index);

    /**
     * A method used to call the AddFrame method on the current project.
     */
    void modelAddFrame();

    /**
     * A method to call the remove frame method on the current project.
     */
    void modelRemoveFrame();

    /**
     * This method changes the currentFrame pointer to point at the frame located at the given index within the current project.
     * @param index - The index of the Frame
     */
    void modelChangeFrame(int index);

    /**
     * This method gets the next frame to send to the preview.
     */
    void nextFrame();

    /**
     * This method sets the fill value to true/false.
     * @param useFill - True or False, representing whether we want to use the fill method.
     */
    void setFill(bool useFill);

    /**
     * A method used to call the resizeCanvas method on the given project.
     * @param width - The new width of the canvas
     * @param height - The new height of the canvas
     */
    void modelResize(int width, int height);

    /**
     * Loads a project from a given file
     */
    void loadProject(QString fileName);

    /**
     * Saves the project to the given file
     */
    void saveProject(QString fileName);

    /**
     * @brief sends a signal to the current layer to set the visibility to true.
     */
    void setLayerVisible();

    /**
     * @brief setLayerInvisible sends a signal to the current layer to set the visibility to false.
     */
    void setLayerInvisible();

    /**
     * increments the current frame by one so long as it is not the last frame.
     */
    void incrementCurrentFrame();


    /**
     * decrements the current frame by one so long as it is not the first frame.
     */
    void decrementCurrentFrame();


};

#endif // MODEL_H
