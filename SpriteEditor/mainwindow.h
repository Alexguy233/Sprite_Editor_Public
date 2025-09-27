#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/**
 * This class represents the MainWindow of the sprite editor and creates the connections between model and view.
 * @author Amanda Stofey, Marcus Walker, Drew Broadbent, Alex Goff
 * @date March 31st, 2025
 * Reviewed by: Amanda Stofey and Drew Broadbent
 */

#include <QMainWindow>
#include <QListWidgetItem>
#include <QPixmap>
#include <QMouseEvent>
#include <QPoint>
#include "model.h"
#include "color.h"
#include "point.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Model* model, QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QColor selectedColor;
    QListWidgetItem* lastSwatch = nullptr;
    int layerCount = 1;
    bool fill = false;
    QTimer *frameTimer;
    int frameRate = 2;

    /**
     * Updates selected color to a new color
     */
    void updateSelectedColor(QColor c);

signals:
    /**
     * A signal that is emitted when a pixel is drawn
     * @param p - the point where the pixel is drawn
     * @param c - the color that will be drawn at the pixel
     * @param containerWidth - the width of the container that contains the image
     * @param containerHeight - the height of the container that draws the image
     */
    void pixelDrawn(Point p, Color c, int containerWidth, int containerHeight);

    /**
     * A signal that is sent when a layer needs to be added.
     */
    void addLayerSignal();

    /**
     * A signal that is sent when a layer needs to be removed.
     * @param index - the index of the layer to remove
     */
    void removeLayerSignal(int index);

    /**
     * A signal to select the layer at the given index.
     * @param index - the index of the layer to be selected.
     */
    void selectLayer(int index);

    /**
     * A signal emitted when the current color is changed.
     * @param color - A QColor object to update the color to.
     */
    void colorChanged(QColor color);

    /**
     * A signal emitted when the image dimensions have changed.
     * @param width - the new width of the image
     * @param height - the new height of the image
     */
    void imageDimensions(int width, int height);

    /**
     * A signal sent when the view needs to updated.
     */
    void updateApp();

    /**
     * A signal sent when the option to use fill has changed.
     * @param useFill - A boolean value representing whether to use the fill bucket.
     */
    void updateFill(bool useFill);

    /**
     * A signal sent when the drawing canvas needs to be resized.
     * @param width - The width of the new canvas
     * @param height - the height of the new canvas.
     */
    void resize(int width, int height);

    /**
     * Loads a file using the given QString object.
     * @param file - the name of file to be loaded
     */
    void loadFile(QString file);

    /**
     * saves a file with the name of the given QString object.
     * @param file - The name of the file to be saved
     */
    void saveFile(QString file);

private slots:
    /**
     * A slot that updates the view when the alpha value has changed.
     */
    void alphaChanged();

    /**
     * A method that opens the color dialogue when the select Color button is clicked
     */
    void on_pickColor_clicked();

    /**
     * This method updates the drawing canvas to show the new pixmap.
     * @param pixmap - The pixmap to be applied to the label.
     */
    void updateCanvas(QPixmap pixmap);

    /**
     * This method updates the preview with a new pixmap image.
     * @param pixmap - The pixmap to be displayed.
     */
    void updatePreview(QPixmap pixmap);

    /**
     * This method adds a swatch when the plus button is clicked above the swatch menu.
     */
    void on_addSwatch_clicked();

    /**
     * This method changes the color to the clicked swatch.
     * @param item - The swatch that was clicked.
     */
    void on_swatchList_itemClicked(QListWidgetItem *item);

    /**
     * This method removes the selected swatch from the swatches.
     */
    void on_removeSwatch_clicked();

    /**
     * This method adds a new layer to the canvas
     */
    void on_addLayer_clicked();

    /**
     * This method removes the currently selected layer from the canvas.
     */
    void on_removeLayer_clicked();

    /**
     * This method changes the current layer to be the layer that is clicked.
     */
    void on_layerList_itemSelectionChanged();

    /**
     * This method changes the maximum value the frame slider can go to.
     * @param max - The new maximum for the slider.
     */
    void changeFrameSliderMax(int max);

    /**
     * This method increments the spinbox value that holds the number for the current frame.
     */
    void updateCurrentFrame();

    /**
     * This method sets the brush to have full transparency.
     */
    void setEraseMode();

    /**
     * This method sets the brush to have full opacity.
     */
    void setDrawMode();

    /**
     * This method sets the Fill mode the true, turning on the paint bucket.
     */
    void setFillMode();

    /**
     * This method decrements the maximum of the frame slider by 1.
     */
    void decrementFrameSliderMax();

    /**
     * This method starts the timer that will play the preview.
     */
    void playPreview();

    /**
     * This method changes the current frame rate for the preview.
     * @param fps - The new frame rate.
     */
    void changeFrameRate(int fps);

    /**
     * This emits a signal to resize the drawing canvas to the values held within the width/height spin boxes.
     */
    void resizeDrawingCanvas();

    /**
     * @brief This method updates the width and height spinboxes to hold the new values.
     * @param width - The new width for the width spinbox
     * @param height - The new height for the height spinbox
     */
    void updateSpinBoxDimensions(int width, int height);

    /**
     * Allows you to pick a file to load.
     */
    void pickLoadFile();


    /**
     * Allows you to save a file and give it a name
     */
    void pickSaveFile();

    /**
     * Loads the new project from the file.
     * @param width - The width of the project to be loaded
     * @param height - The height of the project to be loaded
     * @param frameCount - The frameCount of the project
     */
    void loadNewProject(int width, int height, int frameCount);
};
#endif // MAINWINDOW_H
