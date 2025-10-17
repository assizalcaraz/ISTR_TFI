#pragma once

#include "ofMain.h"
#include "ofxBox2d.h"
#include <memory>

class PhysicsWorld;

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem();
    
    void setup(PhysicsWorld* physicsWorld);
    void update();
    void draw();
    void reset();
    void resize(int w, int h);
    
    // Emisión de partículas
    void emitBurst(int count);
    void emitAtPosition(float x, float y);
    void emitRain(); // Nueva función para generar lluvia automática
    void setEmissionRate(float rate) { emissionRate = rate; }
    float getEmissionRate() const { return emissionRate; }
    
    // Configuración de lluvia
    void setRainEnabled(bool enabled) { rainEnabled = enabled; }
    void setRainIntensity(float intensity) { rainIntensity = intensity; }
    void setRainWidth(float width) { rainWidth = width; }
    
    // Fuerzas externas
    void applyWindForce(const ofVec2f& windForce);
    void setGravity(float gravity) { this->gravity = gravity; }
    
    // Información
    int getParticleCount() const { return particles.size(); }
    
    // Configuración
    void setMaxParticles(int max) { maxParticles = max; }
    void setParticleSize(float size) { particleSize = size; }
    void setParticleLifetime(float lifetime) { particleLifetime = lifetime; }
    
private:
    PhysicsWorld* physicsWorld;
    
    // Partículas
    std::vector<shared_ptr<ofxBox2dCircle>> particles;
    std::vector<float> particleAges;
    std::vector<ofColor> particleColors;
    
    // Configuración
    int maxParticles;
    float emissionRate;
    float particleSize;
    float particleLifetime;
    float gravity;
    
    // Emisión
    float timeSinceLastEmission;
    float emissionInterval;
    
    // Lluvia automática
    bool rainEnabled;
    float rainIntensity;
    float rainWidth;
    float timeSinceLastRain;
    float rainInterval;
    
    // Colores
    std::vector<ofColor> colorPalette;
    
    void initializeColorPalette();
    ofColor getRandomColor();
    void removeOldParticles();
    void emitParticle(float x, float y);
    void updateParticlePhysics();
};
