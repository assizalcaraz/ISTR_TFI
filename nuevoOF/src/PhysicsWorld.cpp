#include "PhysicsWorld.h"

PhysicsWorld::PhysicsWorld() {
    // Constructor vacío
}

PhysicsWorld::~PhysicsWorld() {
    // Destructor vacío
}

void PhysicsWorld::setup() {
    // Configurar mundo Box2D
    box2d.init();
    box2d.setGravity(0, 0); // Sin gravedad para partículas flotantes
    box2d.setFPS(60.0);
    box2d.createGround();
    box2d.createBounds();
}

void PhysicsWorld::update() {
    box2d.update();
}

void PhysicsWorld::draw() {
    ofPushStyle();
    ofSetColor(255, 0, 0, 100);
    
    // Dibujar círculos del esqueleto
    for (auto& circle : skeletonCircles) {
        if (circle && circle->isBody()) {
            ofVec2f pos = metersToPixels(circle->getPosition());
            float radius = metersToPixels(circle->getRadius());
            ofDrawCircle(pos, radius);
        }
    }
    
    // Dibujar rectángulos del esqueleto
    for (auto& rect : skeletonRects) {
        if (rect && rect->isBody()) {
            ofVec2f pos = metersToPixels(rect->getPosition());
            ofVec2f size = metersToPixels(ofVec2f(rect->getWidth(), rect->getHeight()));
            ofDrawRectangle(pos - size/2, size.x, size.y);
        }
    }
    
    ofPopStyle();
}

void PhysicsWorld::updateSkeletonBodies(const SkeletonData& skeletonData) {
    // Limpiar esqueleto anterior
    clearSkeletonBodies();
    
    // Crear cabeza
    auto noseIt = skeletonData.joints.find("nose");
    if (noseIt != skeletonData.joints.end()) {
        createHeadBody(noseIt->second);
    }
    
    // Crear torso
    auto leftShoulderIt = skeletonData.joints.find("leftShoulder");
    auto rightShoulderIt = skeletonData.joints.find("rightShoulder");
    auto leftHipIt = skeletonData.joints.find("leftHip");
    auto rightHipIt = skeletonData.joints.find("rightHip");
    
    if (leftShoulderIt != skeletonData.joints.end() &&
        rightShoulderIt != skeletonData.joints.end() &&
        leftHipIt != skeletonData.joints.end() &&
        rightHipIt != skeletonData.joints.end()) {
        createTorsoBody(leftShoulderIt->second,
                       rightShoulderIt->second,
                       leftHipIt->second,
                       rightHipIt->second);
    }
}

void PhysicsWorld::clearSkeletonBodies() {
    skeletonCircles.clear();
    skeletonRects.clear();
}

void PhysicsWorld::createHeadBody(const ofVec2f& position) {
    auto circle = make_shared<ofxBox2dCircle>();
    circle->setPhysics(0.0, 0.0, 0.0); // Kinematic body
    circle->setup(box2d.getWorld(), position.x, position.y, 15.0f);
    skeletonCircles.push_back(circle);
}

void PhysicsWorld::createTorsoBody(const ofVec2f& leftShoulder, const ofVec2f& rightShoulder, 
                                  const ofVec2f& leftHip, const ofVec2f& rightHip) {
    // Crear rectángulo para el torso
    auto rect = make_shared<ofxBox2dRect>();
    rect->setPhysics(0.0, 0.0, 0.0); // Kinematic body
    
    ofVec2f center = calculateMidpoint(leftShoulder, rightHip);
    ofVec2f size = ofVec2f(30.0f, 50.0f);
    
    rect->setup(box2d.getWorld(), center.x, center.y, size.x, size.y);
    skeletonRects.push_back(rect);
}

void PhysicsWorld::createLimbBody(const ofVec2f& start, const ofVec2f& end, float radius, 
                                 const string& name) {
    // Crear círculo para el miembro
    auto circle = make_shared<ofxBox2dCircle>();
    circle->setPhysics(0.0, 0.0, 0.0); // Kinematic body
    
    ofVec2f center = calculateMidpoint(start, end);
    circle->setup(box2d.getWorld(), center.x, center.y, radius);
    skeletonCircles.push_back(circle);
}

void PhysicsWorld::setGravity(float x, float y) {
    box2d.setGravity(x, y);
}

// Conversión de coordenadas
ofVec2f PhysicsWorld::pixelsToMeters(const ofVec2f& pixels) {
    return pixels / PIXELS_PER_METER;
}

float PhysicsWorld::pixelsToMeters(float pixels) {
    return pixels / PIXELS_PER_METER;
}

ofVec2f PhysicsWorld::metersToPixels(const ofVec2f& meters) {
    return meters * PIXELS_PER_METER;
}

float PhysicsWorld::metersToPixels(float meters) {
    return meters * PIXELS_PER_METER;
}

// Utilidades
ofVec2f PhysicsWorld::calculateMidpoint(const ofVec2f& p1, const ofVec2f& p2) {
    return (p1 + p2) / 2.0f;
}

float PhysicsWorld::calculateDistance(const ofVec2f& p1, const ofVec2f& p2) {
    return p1.distance(p2);
}

float PhysicsWorld::calculateAngle(const ofVec2f& p1, const ofVec2f& p2) {
    return atan2(p2.y - p1.y, p2.x - p1.x);
}

void PhysicsWorld::drawSkeleton() {
    ofPushStyle();
    ofSetColor(255, 0, 0, 100); // Red for skeleton bodies
    
    // Dibujar círculos del esqueleto
    for (auto& circle : skeletonCircles) {
        if (circle && circle->isBody()) {
            ofVec2f pos = metersToPixels(circle->getPosition());
            float radius = metersToPixels(circle->getRadius());
            ofDrawCircle(pos, radius);
        }
    }
    
    // Dibujar rectángulos del esqueleto
    for (auto& rect : skeletonRects) {
        if (rect && rect->isBody()) {
            ofVec2f pos = metersToPixels(rect->getPosition());
            ofVec2f size = metersToPixels(ofVec2f(rect->getWidth(), rect->getHeight()));
            ofDrawRectangle(pos - size/2, size.x, size.y);
        }
    }
    
    ofPopStyle();
}

void PhysicsWorld::resize(int width, int height) {
    // Recrear los límites del mundo Box2D
    box2d.createBounds(0, 0, width, height);
}