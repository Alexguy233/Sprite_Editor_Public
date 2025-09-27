#include "model.h"
#include <cmath>
#include <algorithm>
#include <QFile>
#include <QMessageBox>
#include <QDebug>
using namespace std;

Model::Model() {
    currentProject = new Project();
    currentFrame = currentProject->getFrame(0);
    currentLayer = currentFrame->getLayer(0);
    layerIndex = 0;
}

void Model::drawPoint(Point p, Color c, int containerWidth, int containerHeight, int horizontalPadding, int verticalPadding) {
    int xVal = (p.getX() - horizontalPadding)/(((double)containerWidth - (2*horizontalPadding))/currentProject->getWidth());
    int yVal = (p.getY() - verticalPadding)/((double)containerHeight/currentProject->getHeight());

    xVal = std::clamp(xVal, 0, currentProject->getWidth() - 1);
    yVal = std::clamp(yVal, 0, currentProject->getHeight() - 1);

    Point newPoint(xVal, yVal);
    if (fill) {
        currentLayer->fillFromPixel(newPoint, c);
    }
    else
        currentLayer->drawPixel(newPoint, c);

    update();
}

void Model::update() {
    Color** img = currentFrame->getFlattenedFrame();
    image = QImage(currentProject->getWidth(), currentProject->getHeight(), QImage::Format_ARGB32);
    for (int x = 0; x < currentProject->getWidth(); x++) {
        for (int y = 0; y < currentProject->getHeight(); y++) {
            Color* color = &img[x][y];
            QColor pixelColor = QColor(color->getRed(), color->getGreen(), color->getBlue(), color->getAlpha());
            image.setPixelColor(x, y, pixelColor);
        }
    }
    QPixmap pixmap = QPixmap::fromImage(image);
    emit newPixmap(pixmap);
}

void Model::modelLayerAdd() {
    currentFrame->addLayer();
    currentLayer = currentFrame->getTopLayer();
}

void Model::modelLayerRemove(int index) {
    int modelIndex = currentFrame->getLayerCount() - index - 1;
    currentFrame->removeLayer(modelIndex);
    currentLayer = currentFrame->getTopLayer();
    update();
}

void Model::modelLayerSetSelected(int index) {
    layerIndex = currentFrame->getLayerCount() - index - 1;
    currentLayer = currentFrame->getLayer(layerIndex);
}

void Model::modelAddFrame() {
    currentProject->addFrame();
    currentFrame = currentProject->getFrame(currentProject->getCurrentFrameIndex());
    currentLayer = currentFrame->getTopLayer();
    emit newFrameMaximum(currentProject->getNumFrames());
    update();
}
void Model::modelRemoveFrame() {
    if(currentProject->getNumFrames() == 1) {
        return;
    }
    currentProject->removeFrame();
    currentFrame = currentProject->getFrame(currentProject->getCurrentFrameIndex() - 1);
    currentLayer = currentFrame->getTopLayer();
    emit frameRemoved();
    update();
}
void Model::modelChangeFrame(int index){
    currentFrame = currentProject->getFrame(index);
    currentProject->setCurrentFrameIndex(index);
    currentLayer = currentFrame->getTopLayer();
    update();
}

void Model::setFill(bool useFill) {
    fill = useFill;
}

void Model::nextFrame() {
    if (displayIndex >= currentProject->getNumFrames())
        displayIndex = 0;

    Color** img = currentProject->getFrame(displayIndex)->getFlattenedFrame();
    image = QImage(currentProject->getWidth(), currentProject->getHeight(), QImage::Format_ARGB32);
    for (int x = 0; x < currentProject->getWidth(); x++) {
        for (int y = 0; y < currentProject->getHeight(); y++) {
            Color* color = &img[x][y];
            QColor pixelColor = QColor(color->getRed(), color->getGreen(), color->getBlue(), color->getAlpha());
            image.setPixelColor(x, y, pixelColor);
        }
    }
    QPixmap pixmap = QPixmap::fromImage(image);
    emit displayFrame(pixmap);

    displayIndex++;

}

void Model::modelResize(int width, int height) {
    currentProject->setCanvasSize(width, height);
    update();
}

void Model::loadProject(QString fileName) {
    if (fileName.isEmpty())
        return;
    else {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            // Send error message
            QMessageBox::information(nullptr, QString("Unable to open file"), file.errorString());
            return;
        }

        QDataStream in(&file);
        QString json;
        in >> json;

        qDebug() << json;

        // Reset project view
        currentProject = new Project(json.toStdString());
        currentFrame = currentProject->getFrame(0);
        currentLayer = currentFrame->getLayer(0);


        int p_width = currentProject->getWidth();
        int p_height = currentProject->getHeight();
        int frames = currentProject->getNumFrames();
        emit resetProject(p_width, p_height, frames);
        update();
        displayIndex=0;
        nextFrame();
    }
}

void Model::saveProject(QString fileName) {
    if (fileName.isEmpty())
        return;
    else {
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly)) {
            // Send error message
            QMessageBox::information(nullptr, QString("Unable to save file"), file.errorString());
            return;
        }

        QDataStream out(&file);
        out << QString::fromStdString(currentProject->getJSON());
    }
}

void Model::setLayerVisible() {
    currentLayer->setVisible(true);
    update();
}

void Model::setLayerInvisible(){
    currentLayer->setVisible(false);
    update();
}

void Model::incrementCurrentFrame() {
    if(currentProject->getCurrentFrameIndex() == currentProject->getNumFrames() - 1) {
        return;
    }
    currentProject->setCurrentFrameIndex(currentProject->getCurrentFrameIndex() + 1);
    currentFrame = currentProject->getFrame(currentProject->getCurrentFrameIndex());
    currentLayer = currentFrame->getTopLayer();
    update();
}

void Model::decrementCurrentFrame(){
    if(currentProject->getCurrentFrameIndex() == 0) {
        return;
    }
    currentProject->setCurrentFrameIndex(currentProject->getCurrentFrameIndex() - 1);
    currentFrame = currentProject->getFrame(currentProject->getCurrentFrameIndex());
    currentLayer = currentFrame->getTopLayer();
    update();
}
