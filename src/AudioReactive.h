#pragma once

#include "ofMain.h"

class AudioReactive : public ofBaseSoundOutput {
public:
    AudioReactive();
    ~AudioReactive();
    
    void setup();
    void update();
    
    // Análisis de audio
    bool isReady() const { return audioReady; }
    float getAudioLevel() const { return audioLevel; }
    
    // Fuerzas basadas en audio
    ofVec2f getWindForce() const { return windForce; }
    float getEmissionRate() const { return emissionRate; }
    
    // Bandas de frecuencia
    float getLowFreq() const { return lowFreq; }
    float getMidFreq() const { return midFreq; }
    float getHighFreq() const { return highFreq; }
    
    // Configuración
    void setSensitivity(float sensitivity) { this->sensitivity = sensitivity; }
    void setWindStrength(float strength) { windStrength = strength; }
    void setEmissionBaseRate(float rate) { emissionBaseRate = rate; }
    
private:
    // Estado del audio
    bool audioReady;
    float audioLevel;
    ofSoundStream soundStream;
    
    // Análisis de espectro
    vector<float> spectrum;
    int spectrumSize;
    
    // Bandas de frecuencia
    float lowFreq;    // 0-200 Hz
    float midFreq;    // 200-2000 Hz
    float highFreq;   // 2000+ Hz
    
    // Fuerzas generadas
    ofVec2f windForce;
    float emissionRate;
    
    // Configuración
    float sensitivity;
    float windStrength;
    float emissionBaseRate;
    
    // Suavizado
    float smoothedAudioLevel;
    ofVec2f smoothedWindForce;
    
    void analyzeSpectrum();
    void calculateFrequencyBands();
    void updateWindForce();
    void updateEmissionRate();
    float smoothValue(float current, float target, float factor);
    
public:
    // Implementación de ofBaseSoundOutput
    void audioOut(ofSoundBuffer& output) override;
};
