#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"
#include "ofxOsc.h"
#include "SkeletonInput.h"
#include "PhysicsWorld.h"
#include "ParticleSystem.h"
#include "AudioReactive.h"
#include "Renderer.h"

class ofApp : public ofBaseApp {
public:
    void setup();
    void update();
    void draw();
    void exit();
    
    void keyPressed(int key);
    void keyReleased(int key);
    void mouseMoved(int x, int y);
    void mouseDragged(int x, int y, int button);
    void mousePressed(int x, int y, int button);
    void mouseReleased(int x, int y, int button);
    void mouseEntered(int x, int y);
    void mouseExited(int x, int y);
    void windowResized(int w, int h);
    void dragEvent(ofDragInfo dragInfo);
    void gotMessage(ofMessage msg);
    
    void drawDebugInfo();
    
private:
    // Módulos principales
    SkeletonInput skeletonInput;
    PhysicsWorld physicsWorld;
    ParticleSystem particleSystem;
    AudioReactive audioReactive;
    Renderer renderer;
    
    // Configuración
    bool showDebugInfo;
    bool showPhysicsBodies;
    
    // Escala píxeles-metros para Box2D
    static constexpr float PIXELS_PER_METER = 30.0f;
};
