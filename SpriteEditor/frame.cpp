#include "frame.h"
#include "layer.h"
#include "qDebug.h"

Frame::Frame(): height(10), width(10) {
    layers.push_back(new Layer(10, 10));
}

Frame::Frame(int width, int height): height(height), width(width) {
    layers.push_back(new Layer(width, height));
}

Frame::Frame(const Frame& other) {
    qDebug() << "Frame copied";
    for(Layer* layer : other.layers){
        layers.push_back(new Layer(*layer));
    }
    width = other.width;
    height = other.height;
}

Frame::~Frame() {
}

void Frame::updateFrameSize(int width, int height) {
    this->width = width;
    this->height = height;

    for (Layer* layer : layers) {
        layer->setLayerSize(width, height);
    }
}

void Frame::removeLayer(int index) {
    // erase the index using .begin (for the iterator)
    // and then just add the desired index. This doesn't
    // change capacity
    layers.erase(layers.begin() + index);

    // this *will* change the capacity
    layers.shrink_to_fit();
}

void Frame::addLayer() {
    layers.push_back(new Layer(width, height));
}

Layer* Frame::getLayer(int index) {
    return layers.at(index);
}

Color** Frame::getFlattenedFrame() {
    Color** image = new Color*[width];
    for (int i = 0; i < width; ++i) {
        image[i] = new Color[height];
    }

    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            if((i + j) % 2 == 0) {
                image[i][j] = Color(77, 77, 77, 255);
            }
            else{
                image[i][j] = Color(43, 43, 43, 255);
            }
        }
    }

    // Add all frames together into image array
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Point pixel(x, y);
            for (Layer* layer : layers) {
                if(layer->getVisible() == true && layer->getColor(pixel).getAlpha() != 0)
                    image[x][y] = layer->getColor(pixel);
            }
        }

    }
    return image;
}

int Frame::getLayerCount() {
    return layers.size();
}

Layer* Frame::getTopLayer() {
    return layers.at(layers.size() - 1);
};

Frame::Frame(std::string jsonString) {
    std::string layerString = "";
    std::string lengthString = "";
    std::string heightString = "";

    int index = 0;
    while(index < jsonString.length() && jsonString[index]!=':')
        index++;
    while((index<jsonString.length()) && (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        lengthString += jsonString[index];
        index++;
    }

    if(lengthString != "")
        width= std::stoi(lengthString);
    else
        width=10;

    while(index < jsonString.length() && jsonString[index]!=':')
        index++;
    while((index<jsonString.length()) && (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        heightString += jsonString[index];
        index++;
    }

    if(heightString != "")
        height = std::stoi(heightString);
    else
        height=10;

    while(index < jsonString.length()){
        if(index < jsonString.length() && jsonString[index]=='{'){
            while(index < jsonString.length() && jsonString.length() != '}'){
                layerString += jsonString[index];
                index++;
            }
            if(index < jsonString.length()){
                layerString += jsonString[index];
            }
            layers.push_back(new Layer(layerString));
            layerString="";
        }
        index++;
    }
}

std::string Frame::getJSON(){
    std::string jsonString = "";
    jsonString.append("{\"length\":");
    jsonString.append(std::to_string(width));
    jsonString.append(", \"height\":");
    jsonString.append(std::to_string(height));
    jsonString.append(", \"layers\":[");
    for(int x = 0; x < layers.size(); x++){
        jsonString.append(layers[x]->getJSON());
        if(jsonString[x]<layers.size()-1)
            jsonString.append(", ");
    }
    jsonString.append("]");
    jsonString.append("}");
    return jsonString;
}

