#include "color.h"
#include "QDebug"
#include <utility>

using std::swap;

// Color range from 0 - 255 (1 byte)
// Alpha at 0 = fully transparent, 255 = solid
Color::Color(): red(255), green(255), blue(255), alpha(0) {}

Color::Color(int r, int g, int b, int a): red(r), green(g), blue(b), alpha(a) {}

Color::Color(const Color& other): red(other.red), green(other.green), blue(other.blue), alpha(other.alpha) {}

Color::Color(const QColor& other): red(other.red()), green(other.green()), blue(other.blue()), alpha(other.alpha()) {}

Color& Color::operator=(Color other){
    swap(red, other.red);
    swap(green, other.green);
    swap(blue, other.blue);
    swap(alpha, other.alpha);
    return *this;
}

bool Color::operator==(const Color& other) {
    return (red == other.red && green == other.green && blue == other.blue && alpha == other.alpha);
}

Color::~Color() {}

Color Color::blend(const Color& top) {
    int alpha = top.alpha + alpha * (255 - top.alpha);

    // Convert alpha to double for easier calculations
    double newAlpha = alpha/255.0;

    // Red
    int r = top.red*top.alpha + red*alpha*(1 - top.alpha);
    r = r / newAlpha;
    // Green
    int g = top.green*top.alpha + green*alpha*(1 - top.alpha);
    g = g / newAlpha;
    // Blue
    int b = top.blue*top.alpha + blue*alpha*(1 - top.alpha);
    b = b / newAlpha;

    return Color(r, g, b, alpha);
}

int Color::getRed() {
    return red;
}

int Color::getGreen() {
    return green;
}

int Color::getBlue() {
    return blue;
}

int Color::getAlpha() {
    return alpha;
}

Color::Color(std::string jsonString){
    int index = 0;
    char objKey = ':';
    std::string redValue = "";
    std::string greenValue = "";
    std::string blueValue = "";
    std::string alphaValue = "";
    //Requires json object order rgba
    while((index<jsonString.length()) & (jsonString[index] != objKey))
        index++;
    while((index<jsonString.length()) & (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        redValue += jsonString[index];
        index++;
    }

    while((index<jsonString.length()) & (jsonString[index] != objKey))
        index++;
    while((index<jsonString.length()) & (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        greenValue += jsonString[index];
        index++;
    }

    while((index<jsonString.length()) & (jsonString[index] != objKey))
        index++;
    while((index<jsonString.length()) & (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        blueValue += jsonString[index];
        index++;
    }

    while((index<jsonString.length()) & (jsonString[index] != objKey))
        index++;
    while((index<jsonString.length()) & (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        alphaValue += jsonString[index];
        index++;
    }

    if(redValue=="")
        redValue = "0";
    if(greenValue=="")
        greenValue="0";
    if(blueValue=="")
        blueValue="0";
    if(alphaValue=="")
        alphaValue="255";

    red = std::stoi(redValue);
    green = std::stoi(greenValue);
    blue = std::stoi(blueValue);
    alpha = std::stoi(alphaValue);
}



std::string Color::getJSON() {
    std::string jsonString = "";
    jsonString.append("{\"red\":");
    jsonString.append(std::to_string(red));
    jsonString.append(",\"green\":");
    jsonString.append(std::to_string(green));
    jsonString.append(",\"blue\":");
    jsonString.append(std::to_string(blue));
    jsonString.append(",\"alpha\":");
    jsonString.append(std::to_string(alpha));
    jsonString.append("}");
    return jsonString;
}
