#include "AudioReactive.h"

AudioReactive::AudioReactive() 
    : audioReady(false)
    , audioLevel(0.0f)
    , spectrumSize(1024)
    , lowFreq(0.0f)
    , midFreq(0.0f)
    , highFreq(0.0f)
    , windForce(0, 0)
    , emissionRate(10.0f)
    , sensitivity(1.0f)
    , windStrength(50.0f)
    , emissionBaseRate(10.0f)
    , smoothedAudioLevel(0.0f)
    , smoothedWindForce(0, 0) {
}

AudioReactive::~AudioReactive() {
    // No hay recursos que liberar
}

void AudioReactive::setup() {
    // Inicializar espectro
    spectrum.resize(spectrumSize);
    
    // Configurar audio
    ofSoundStreamSettings settings;
    settings.setOutListener(this);
    settings.sampleRate = 44100;
    settings.bufferSize = 512;
    settings.numInputChannels = 0;
    settings.numOutputChannels = 2;
    
    // Intentar inicializar el stream de audio
    try {
        soundStream.setup(settings);
        audioReady = true;
        ofLogNotice("AudioReactive") << "Audio inicializado correctamente";
    } catch (const std::exception& e) {
        audioReady = false;
        ofLogWarning("AudioReactive") << "No se pudo inicializar el audio: " << e.what();
        ofLogWarning("AudioReactive") << "El sistema funcionará sin reactividad de audio";
    }
}

void AudioReactive::update() {
    if (!audioReady) {
        return;
    }
    
    // Analizar espectro de audio
    analyzeSpectrum();
    
    // Calcular bandas de frecuencia
    calculateFrequencyBands();
    
    // Actualizar fuerzas basadas en audio
    updateWindForce();
    updateEmissionRate();
}

void AudioReactive::analyzeSpectrum() {
    // Obtener espectro de audio
    ofSoundGetSpectrum(spectrumSize);
    
    // Calcular nivel de audio general
    float sum = 0.0f;
    for (int i = 0; i < spectrumSize; i++) {
        sum += spectrum[i];
    }
    audioLevel = sum / spectrumSize;
    
    // Suavizar nivel de audio
    smoothedAudioLevel = smoothValue(smoothedAudioLevel, audioLevel, 0.1f);
}

void AudioReactive::calculateFrequencyBands() {
    // Dividir el espectro en bandas de frecuencia
    int lowEnd = spectrumSize * 0.1f;    // 0-10% del espectro
    int midEnd = spectrumSize * 0.5f;    // 10-50% del espectro
    
    // Calcular energía en cada banda
    lowFreq = 0.0f;
    for (int i = 0; i < lowEnd; i++) {
        lowFreq += spectrum[i];
    }
    lowFreq /= lowEnd;
    
    midFreq = 0.0f;
    for (int i = lowEnd; i < midEnd; i++) {
        midFreq += spectrum[i];
    }
    midFreq /= (midEnd - lowEnd);
    
    highFreq = 0.0f;
    for (int i = midEnd; i < spectrumSize; i++) {
        highFreq += spectrum[i];
    }
    highFreq /= (spectrumSize - midEnd);
}

void AudioReactive::updateWindForce() {
    // Usar frecuencias bajas para generar viento horizontal
    float windIntensity = lowFreq * sensitivity * windStrength;
    
    // Añadir variación basada en frecuencias medias
    float windVariation = midFreq * sensitivity * 0.5f;
    
    // Crear fuerza de viento
    ofVec2f targetWindForce(windIntensity + windVariation, 0);
    
    // Suavizar fuerza de viento
    windForce.x = smoothValue(smoothedWindForce.x, targetWindForce.x, 0.05f);
    windForce.y = smoothValue(smoothedWindForce.y, targetWindForce.y, 0.05f);
    smoothedWindForce = windForce;
}

void AudioReactive::updateEmissionRate() {
    // Usar frecuencias altas para controlar la tasa de emisión
    float highFreqInfluence = highFreq * sensitivity;
    
    // Calcular tasa de emisión basada en audio
    emissionRate = emissionBaseRate + (highFreqInfluence * 20.0f);
    
    // Limitar tasa de emisión
    emissionRate = ofClamp(emissionRate, 1.0f, 50.0f);
}

float AudioReactive::smoothValue(float current, float target, float factor) {
    return current + (target - current) * factor;
}

// Implementación de ofBaseSoundOutput (requerida por ofSoundStream)
void AudioReactive::audioOut(ofSoundBuffer& output) {
    // No necesitamos generar audio, solo analizarlo
    // Esta función debe estar presente para satisfacer la interfaz
}
