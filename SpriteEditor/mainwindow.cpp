#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QColorDialog>
#include <QTimer>
#include <QAction>
#include <QFileDialog>

MainWindow::MainWindow(Model* model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    frameTimer = new QTimer(this);

    connect(model,
            &Model::newPixmap,
            this,
            &MainWindow::updateCanvas);

    connect(model,
            &Model::newFrameMaximum,
            this,
            &MainWindow::changeFrameSliderMax);

    connect(model,
            &Model::frameRemoved,
            this,
            &MainWindow::decrementFrameSliderMax);

    // View to model
    connect(this,
            &MainWindow::updateApp,
            model,
            &Model::update);

    connect(this,
            &MainWindow::addLayerSignal,
            model,
            &Model::modelLayerAdd);

    connect(this,
            &MainWindow::removeLayerSignal,
            model,
            &Model::modelLayerRemove);

    connect(this,
            &MainWindow::selectLayer,
            model,
            &Model::modelLayerSetSelected);

    connect(ui->addFrameButton,
            &QPushButton::clicked,
            model,
            &Model::modelAddFrame);

    connect(ui->addFrameButton,
            &QPushButton::clicked,
            this,
            &MainWindow::updateCurrentFrame);

    connect(ui->removeFrameButton,
            &QPushButton::clicked,
            model,
            &Model::modelRemoveFrame);

    connect(ui->eraser,
            &QPushButton::clicked,
            this,
            &MainWindow::setEraseMode);

    connect(ui->pencil,
            &QPushButton::clicked,
            this,
            &MainWindow::setDrawMode);

    connect(ui->bucket,
            &QPushButton::clicked,
            this,
            &MainWindow::setFillMode);

    connect(this,
            &MainWindow::updateFill,
            model,
            &Model::setFill);

    // Color picker & swatches

    connect(ui->addSwatchButton,
            &QPushButton::clicked,
            this,
            &MainWindow::on_addSwatch_clicked);

    connect(ui->removeSwatchButton,
            &QPushButton::clicked,
            this,
            &MainWindow::on_removeSwatch_clicked);

    connect(ui->swatchList,
            &QListWidget::itemClicked,
            this,
            &MainWindow::on_swatchList_itemClicked);

    connect(ui->incrementCurrentFrameButton,
            &QPushButton::clicked,
            model,
            &Model::incrementCurrentFrame);

    connect(ui->decrementCurrentFrameButton,
            &QPushButton::clicked,
            model,
            &Model::decrementCurrentFrame);
    // Layer connections

    connect(ui->addLayerButton,
            &QPushButton::clicked,
            this,
            &MainWindow::on_addLayer_clicked);

    connect(ui->removeLayerButton,
            &QPushButton::clicked,
            this,
            &MainWindow::on_removeLayer_clicked);

    connect(ui->alphaBox,
            &QSpinBox::valueChanged,
            this,
            &MainWindow::alphaChanged);

    connect(ui->viewLayerButton,
            &QPushButton::clicked,
            model,
            &Model::setLayerVisible);

    connect(ui->hideLayerButton,
            &QPushButton::clicked,
            model,
            &Model::setLayerInvisible);

    //Drawing canvas
    connect(ui->drawnImage,
            &DrawingCanvas::pixelDrawn,
            model,
            &Model::drawPoint);

    connect(this,
            &MainWindow::colorChanged,
            ui->drawnImage,
            &DrawingCanvas::changeCurrentColor);

    connect(this,
            &MainWindow::imageDimensions,
            ui->drawnImage,
            &DrawingCanvas::changePadding);

    connect(ui->currentFrameBox,
            &QSpinBox::valueChanged,
            model,
            &Model::modelChangeFrame);

    // Sprite preview

    connect(ui->playButton,
            &QPushButton::clicked,
            this,
            &MainWindow::playPreview);

    connect(ui->pauseButton,
            &QPushButton::clicked,
            frameTimer,
            &QTimer::stop);

    connect(frameTimer,
            &QTimer::timeout,
            model,
            &Model::nextFrame);

    connect(model,
            &Model::displayFrame,
            this,
            &MainWindow::updatePreview);

    connect(ui->fpsSpinBox,
            &QSpinBox::valueChanged,
            this,
            &MainWindow::changeFrameRate);

    connect(ui->applySize,
            &QPushButton::clicked,
            this,
            &MainWindow::resizeDrawingCanvas);

    connect(this,
            &MainWindow::resize,
            model,
            &Model::modelResize);

    // TODO: Save/load connections

    connect(ui->actionLoad,
            &QAction::triggered,
            this,
            &MainWindow::pickLoadFile);

    connect(ui->actionSave,
            &QAction::triggered,
            this,
            &MainWindow::pickSaveFile);

    connect(this,
            &MainWindow::loadFile,
            model,
            &Model::loadProject);

    connect(this,
            &MainWindow::saveFile,
            model,
            &Model::saveProject);

    connect(model,
            &Model::resetProject,
            this,
            &MainWindow::loadNewProject);

    emit updateApp();

    // Show starting layer
    QListWidgetItem* newLayer = new QListWidgetItem(QString::fromStdString("Background"));
    ui->layerList->insertItem(0, newLayer);
    ui->layerList->setCurrentItem(newLayer);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::alphaChanged(){
    updateSelectedColor(selectedColor);
}

void MainWindow::updateSelectedColor(QColor c) {
    selectedColor = QColor(c.red(), c.green(), c.blue(), ui->alphaBox->value());
    // Update selected Color display
    emit colorChanged(selectedColor);
    QString colorString = QString("QLabel {background-color:rgb(%1, %2, %3);}").arg(selectedColor.red()).arg(selectedColor.green()).arg(selectedColor.blue());
    ui->colorDisplay->setStyleSheet(colorString);
}


void MainWindow::on_pickColor_clicked()
{
    // Set color to the set color
    updateSelectedColor(QColorDialog::getColor(selectedColor, nullptr, "Select a Color", QColorDialog::NoEyeDropperButton));
}

void MainWindow::on_addSwatch_clicked() {
    QListWidgetItem* newSwatch = new QListWidgetItem("    ");
    QFont font;
    font.setPixelSize(20);
    newSwatch->setFont(font);
    newSwatch->setBackground(QBrush(selectedColor));
    QString colorString = QString("QListView::item:selected {background-color:rgb(%1, %2, %3);}").arg(selectedColor.red()).arg(selectedColor.green()).arg(selectedColor.blue());
    ui->swatchList->setStyleSheet(colorString);
    ui->swatchList->addItem(newSwatch);
    ui->swatchList->setCurrentItem(newSwatch);
}

void MainWindow::on_swatchList_itemClicked(QListWidgetItem *item) {
    lastSwatch = item;
    updateSelectedColor(item->background().color());
    emit colorChanged(selectedColor);
    QString colorString = QString("QListView::item:selected {background-color:rgb(%1, %2, %3);}").arg(selectedColor.red()).arg(selectedColor.green()).arg(selectedColor.blue());
    ui->swatchList->setStyleSheet(colorString);
}


void MainWindow::on_removeSwatch_clicked() {
    if(lastSwatch != nullptr)
            ui->swatchList->takeItem(ui->swatchList->row(lastSwatch));
}

void MainWindow::updateCanvas(QPixmap pixmap) {
    frameTimer->stop();
    QPixmap newPix = pixmap.scaled(ui->drawnImage->width() , ui->drawnImage->height(), Qt::KeepAspectRatio, Qt::FastTransformation);
    emit imageDimensions(newPix.width(), newPix.height());
    ui->drawnImage->setPixmap(newPix);
}

void MainWindow::on_addLayer_clicked() {
    frameTimer->stop();
    QListWidgetItem* newLayer = new QListWidgetItem(QString::fromStdString("Layer "+std::to_string(layerCount)));
    ui->layerList->insertItem(0, newLayer);
    ui->layerList->setCurrentItem(newLayer);
    emit addLayerSignal();
    layerCount++;
}

void MainWindow::on_removeLayer_clicked() {
    frameTimer->stop();
    if(ui->layerList->count()>1){
        int currentRow = ui->layerList->currentRow();
        ui->layerList->takeItem(currentRow);
        emit removeLayerSignal(currentRow);
        layerCount--;
    }
}

void MainWindow::on_layerList_itemSelectionChanged()
{
    int selectedItem = ui->layerList->currentRow();
    qDebug() << "Layer changed to " + QString::number(selectedItem);
    emit selectLayer(selectedItem);
}

void MainWindow::changeFrameSliderMax(int max) {
    ui->currentFrameSlider->setMaximum(max - 1);
}

void MainWindow::decrementFrameSliderMax(){
    ui->currentFrameSlider->setMaximum(ui->currentFrameSlider->maximum() - 1);
}

void MainWindow::updateCurrentFrame(){
    frameTimer->stop();
    ui->currentFrameBox->setValue(ui->currentFrameBox->value() + 1);
    emit updateApp();
}

void MainWindow::setEraseMode() {
    ui->alphaBox->setValue(0);
    alphaChanged();
    emit updateFill(false);
}

void MainWindow::setDrawMode() {
    ui->alphaBox->setValue(255);
    alphaChanged();
    emit updateFill(false);
}

void MainWindow::setFillMode() {
    emit updateFill(true);
}

void MainWindow::playPreview() {
    frameTimer->start(1000/frameRate);
}

void MainWindow::updatePreview(QPixmap pixmap) {
    QPixmap newPix = pixmap.scaled(ui->previewLabel->width() , ui->previewLabel->height(), Qt::KeepAspectRatio, Qt::FastTransformation);
    ui->previewLabel->setPixmap(newPix);
}

void MainWindow::changeFrameRate(int fps){
    frameRate = fps;
    if(frameTimer->isActive()) {
        emit playPreview();
    }
}

void MainWindow::resizeDrawingCanvas(){
    frameTimer->stop();
    emit resize(ui->widthSpinBox->value(), ui->heightSpinBox->value());
}

void MainWindow::updateSpinBoxDimensions(int width, int height){
    ui->widthSpinBox->setValue(width);
    ui->heightSpinBox->setValue(height);
}

void MainWindow::pickLoadFile() {
    emit loadFile(QFileDialog::getOpenFileName(this, "Choose project to load", "", "Project files (*.ssp)"));
}

void MainWindow::pickSaveFile() {
    emit saveFile(QFileDialog::getSaveFileName(this, "Choose Save Location", "", "Project files (*.ssp)"));
}

void MainWindow::loadNewProject(int width, int height, int frameCount) {
    ui->widthSpinBox->setValue(width);
    ui->heightSpinBox->setValue(height);
    ui->currentFrameSlider->setMaximum(frameCount - 1);
    ui->currentFrameSlider->setValue(frameCount);
}
