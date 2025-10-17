#pragma once

#include "ofMain.h"

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    void setup();
    void begin();
    void end();
    void resize(int w, int h);
    
    // Configuración de efectos
    void setTrailEnabled(bool enabled) { trailEnabled = enabled; }
    void setTrailFade(float fade) { trailFade = fade; }
    void setGlowEnabled(bool enabled) { glowEnabled = enabled; }
    void setGlowIntensity(float intensity) { glowIntensity = intensity; }
    
    // Modos de renderizado
    void setRenderMode(int mode) { renderMode = mode; }
    
    // Información
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
private:
    // FBOs para renderizado
    ofFbo particleFbo;
    ofFbo skeletonFbo;
    ofFbo finalFbo;
    
    // Configuración
    int width, height;
    bool trailEnabled;
    float trailFade;
    bool glowEnabled;
    float glowIntensity;
    int renderMode;
    
    // Shaders para efectos
    ofShader glowShader;
    ofShader trailShader;
    
    // Configuración de shaders
    void setupShaders();
    void setupFBOs();
    void renderTrails();
    void renderGlow();
    void renderFinal();
};
