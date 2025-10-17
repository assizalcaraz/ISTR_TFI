#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"
#include "SkeletonInput.h"

class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();
    
    void setup();
    void update();
    void draw();
    void drawSkeleton();
    void resize(int w, int h);
    
    // Gestión del esqueleto
    void updateSkeletonBodies(const SkeletonData& skeletonData);
    void clearSkeletonBodies();
    
    // Configuración
    void setDrawBodies(bool draw) { drawBodies = draw; }
    void setGravity(float x, float y);
    
    // Acceso al mundo Box2D
    ofxBox2d& getBox2d() { return box2d; }
    
    // Escala píxeles-metros
    static constexpr float PIXELS_PER_METER = 30.0f;
    
private:
    ofxBox2d box2d;
    
    // Cuerpos del esqueleto (kinematic)
    std::vector<shared_ptr<ofxBox2dCircle>> skeletonCircles;
    std::vector<shared_ptr<ofxBox2dRect>> skeletonRects;
    
    // Configuración
    bool drawBodies;
    bool skeletonCreated;
    
    // Creación de cuerpos del esqueleto
    void createHeadBody(const ofVec2f& position);
    void createTorsoBody(const ofVec2f& leftShoulder, const ofVec2f& rightShoulder, 
                        const ofVec2f& leftHip, const ofVec2f& rightHip);
    void createLimbBody(const ofVec2f& start, const ofVec2f& end, float radius, 
                       const string& name);
    
    // Conversión de coordenadas
    ofVec2f pixelsToMeters(const ofVec2f& pixels);
    float pixelsToMeters(float pixels);
    ofVec2f metersToPixels(const ofVec2f& meters);
    float metersToPixels(float meters);
    
    // Utilidades
    ofVec2f calculateMidpoint(const ofVec2f& p1, const ofVec2f& p2);
    float calculateDistance(const ofVec2f& p1, const ofVec2f& p2);
    float calculateAngle(const ofVec2f& p1, const ofVec2f& p2);
};
