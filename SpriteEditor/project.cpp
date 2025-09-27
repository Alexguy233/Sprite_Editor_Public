#include "project.h"
#include "frame.h"

Project::Project() {
    currentFrameIndex = 0;
    canvasLength = 10;
    canvasHeight = 10;
    // default of 1 frame for a new project for the user to edit
    frames.push_back(new Frame(canvasLength, canvasHeight));
}

Project::Project(int length, int width): canvasLength(length), canvasHeight(width) {
    currentFrameIndex = 0;

    // default of 1 frame for a new project for the user to edit
    frames.push_back(new Frame(canvasLength, canvasHeight));
}

Project::~Project() {
}

void Project::setCanvasSize(int length, int width) {
    for (Frame* frame : frames) {
        // Call frame resize.
        frame->updateFrameSize(length, width);
    }

    canvasLength = length;
    canvasHeight = width;
}

void Project::addFrame() {
    frames.insert(frames.begin() + currentFrameIndex, new Frame(*frames.at(currentFrameIndex)));
    currentFrameIndex += 1;
}

void Project::removeFrame() {
    if(frames.size() <= 1)
        return;
    // erase the index using .begin (for the iterator)
    // and then just add the desired index. This doesn't
    // change capacity
    frames.erase(frames.begin() + currentFrameIndex);

    // this *will* change the capacity
    frames.shrink_to_fit();
}

void Project::setCurrentFrameIndex(int index) {
    currentFrameIndex = index;
}

int Project::getCurrentFrameIndex() {
    return currentFrameIndex;
}

Frame* Project::getFrame(int index) {
    return frames.at(index);
}

int Project::getNumFrames() {
    return frames.size();
}

int Project::getWidth() {
    return canvasLength;
}

int Project::getHeight() {
    return canvasHeight;
}

std::string Project::getJSON(){
    std::string jsonString = "";
    jsonString.append("{\"canvasLength\":");
    jsonString.append(std::to_string(canvasLength));
    jsonString.append(", \"canvasHeight\":");
    jsonString.append(std::to_string(canvasHeight));
    jsonString.append(", \"frames\":[");
    for(int x = 0; x < frames.size(); x++){
        jsonString.append(frames[x]->getJSON());
        if(jsonString[x]<frames.size()-1)
            jsonString.append(", ");
    }
    jsonString.append("]");
    jsonString.append("}");
    return jsonString;
}



Project::Project(std::string jsonString){
    std::string frameString = "";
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
        canvasLength= std::stoi(lengthString);
    else
        canvasLength=10;

    while(index < jsonString.length() && jsonString[index]!=':')
        index++;
    while((index<jsonString.length()) && (!std::isdigit(jsonString[index])))
        index++;
    while((index<jsonString.length()) & (std::isdigit(jsonString[index]))){
        heightString += jsonString[index];
        index++;
    }

    if(heightString != "")
        canvasHeight = std::stoi(heightString);
    else
        canvasHeight=10;

    while(index < jsonString.length()){
        if(index < jsonString.length() && jsonString[index]=='{'){
            while(index < jsonString.length() && jsonString.length() != '}'){
                frameString += jsonString[index];
                index++;
            }
            if(index < jsonString.length()){
                frameString += jsonString[index];
            }
            frames.push_back(new Frame(frameString));
            frameString="";
        }
        index++;
    }
    currentFrameIndex = 0;
}
