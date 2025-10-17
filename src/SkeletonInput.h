#pragma once

#include "ofMain.h"
#include "ofxOsc.h"

// Estructura para almacenar datos del esqueleto
struct SkeletonData {
    std::map<std::string, ofVec2f> joints;
    std::map<std::string, float> confidence;
    bool isDetected;
    float overallConfidence;
    
    SkeletonData() : isDetected(false), overallConfidence(0.0f) {}
};

class SkeletonInput {
public:
    SkeletonInput();
    ~SkeletonInput();
    
    void setup();
    void update();
    
    bool isSkeletonDetected() const { return currentSkeleton.isDetected; }
    SkeletonData getSkeletonData() const { return currentSkeleton; }
    
    // Configuración OSC
    void setOscPort(int port) { oscPort = port; }
    int getOscPort() const { return oscPort; }
    
    // Filtros de suavizado
    void setSmoothingEnabled(bool enabled) { smoothingEnabled = enabled; }
    bool isSmoothingEnabled() const { return smoothingEnabled; }
    
private:
    ofxOscReceiver oscReceiver;
    SkeletonData currentSkeleton;
    SkeletonData previousSkeleton;
    
    // Configuración
    int oscPort;
    bool smoothingEnabled;
    
    // Filtros de suavizado (EMA - Exponential Moving Average)
    std::map<std::string, ofVec2f> smoothedJoints;
    float smoothingFactor;
    
    // Mapeo de keypoints de MediaPipe
    std::map<int, std::string> landmarkMapping;
    
    void processOscMessage(const ofxOscMessage& message);
    void applySmoothing();
    ofVec2f smoothJoint(const std::string& jointName, const ofVec2f& newPosition);
    void initializeLandmarkMapping();
};
