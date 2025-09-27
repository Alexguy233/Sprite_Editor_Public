#include "layer.h"
#include <algorithm>
#include <stack>

using std::clamp;
using std::stack;


Layer::Layer(): length(64), height(64) {
    pixelArray = new Color*[length];
    visible = true;
    for(int i = 0; i < length; i++) {
        pixelArray[i] = new Color[height] {};
    }
}

Layer::Layer(int length, int height): length(length), height(height) {
    pixelArray = new Color*[length];
    visible = true;
    for(int i = 0; i < length; i++) {
        pixelArray[i] = new Color[height] {};
    }
}

Layer::Layer(const Layer& other):length(other.length), height(other.height) {
    pixelArray = new Color*[length];
    visible = true;
    for(int i = 0; i < length; i++)
        pixelArray[i] = new Color[height];
    // Retrieve original pixels
    for(int x = 0; x < length; x++)
        for(int y = 0; y < height; y++){
            // Copy color into array.
            pixelArray[x][y] = other.pixelArray[x][y];
        }
}

Layer::~Layer() {
    delete[] pixelArray;
}

void Layer::drawPixel(Point pt, Color c) {
    // It's assumed the point given is within the canvas
    // Replace color at point
    pixelArray[pt.getX()][pt.getY()] = c;
}

void Layer::erasePixel(Point pt) {
    // draw with empty color
    drawPixel(pt, Color(0, 0, 0, 0));
}

void Layer::fillFromPixel(Point pt, Color c) {
    stack<Point*> fillPixels;
    Color startColor = getColor(pt);
    fillPixels.push(&pt);

    while (!fillPixels.empty()) {
        Point* pixel = fillPixels.top();
        fillPixels.pop();
        // Check if inside and matches start color
        if (pixel->getX() >= 0 && pixel->getX() < length &&
            pixel->getY() >= 0 && pixel->getY() < height &&
            getColor(*pixel) == startColor)
        {
            drawPixel(*pixel, c);
            // Add adjacent pixels
            fillPixels.push(pixel->left());
            fillPixels.push(pixel->right());
            fillPixels.push(pixel->above());
            fillPixels.push(pixel->below());
        }

    }
}

Color Layer::getColor(Point pt) {
    // It's assumed the point given is within the canvas
    return pixelArray[pt.getX()][pt.getY()];
}

void Layer::setLayerSize(int newWidth, int newHeight) {
    // Create new pixel array with default values, and import original pixels
    Color** newPixelArray = new Color*[newWidth];
    for(int x = 0; x < newWidth; x++) {
        newPixelArray[x] = new Color[newHeight] {Color()};
        // Only copy values if we're within the bounds.
        int xBound = std::min(newWidth, length);
        int yBound = std::min(newHeight, height);

        if (x < xBound) {
            for (int y = 0; y < yBound; y++)
                newPixelArray[x][y] = pixelArray[x][y];
        }
    }

    // Replace old array pointer
    delete[] pixelArray;
    pixelArray = newPixelArray;

    // Save new length/width values
    length = newWidth;
    height = newHeight;

    // Note that this has the effect of anchoring the older pixels to the top left while resizing.
}

int Layer::getLayerWidth() {
    return height;
}

void Layer::setVisible(bool newVisible) {
    visible = newVisible;
}

bool Layer::getVisible() {
    return visible;
}

Layer::Layer(std::string jsonString){
    pixelArray = new Color*[length];
    std::string colorString = "";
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
        length= std::stoi(lengthString);
    else
        length=10;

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

    for(int i = 0; i < length; i++) {
        pixelArray[i] = new Color[height] {};
    }

    int x = 0;
    int y = 0;
    while(index < jsonString.length()){
        if(index < jsonString.length() && jsonString[index]=='{'){
            while(index < jsonString.length() && jsonString.length() != '}'){
                colorString += jsonString[index];
                index++;
            }
            if(index < jsonString.length())
                colorString += jsonString[index];
            if(x < length & y < height){
                pixelArray[x][y] = Color(colorString);
                if(x < length){
                    x++;
                }
                else{
                    x=0;
                    y++;
                }
            }
            colorString="";
        }
        index++;
    }
}

std::string Layer::getJSON(){
    std::string jsonString = "";
    jsonString.append("{\"length\":");
    jsonString.append(std::to_string(length));
    jsonString.append(", \"height\":");
    jsonString.append(std::to_string(height));
    jsonString.append(", \"pixelArray\":[");
    for(int x = 0; x < length; x++){
        jsonString.append("[");
        for(int y = 0; y < height; y++){
            jsonString.append(pixelArray[x][y].getJSON());
            if(y<height-1)
                jsonString.append(",");
        }
        jsonString.append("]");
        if (x<length-1)
            jsonString.append(",");
    }
    jsonString.append("}");
    //{"pixelArray":[[{COLOR}, {COLOR}, {COLOR}], [{COLOR}, {COLOR}, {COLOR}]]}
    return jsonString;
}
