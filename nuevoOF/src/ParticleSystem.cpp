#include "ParticleSystem.h"
#include "PhysicsWorld.h"

ParticleSystem::ParticleSystem() 
    : physicsWorld(nullptr)
    , maxParticles(500)
    , emissionRate(10.0f)
    , particleSize(3.0f)
    , particleLifetime(10.0f)
    , gravity(20.0f)
    , timeSinceLastEmission(0.0f)
    , emissionInterval(1.0f / 60.0f) // 60 FPS
    , rainEnabled(true)
    , rainIntensity(0.5f)
    , rainWidth(1.0f)
    , timeSinceLastRain(0.0f)
    , rainInterval(0.01f) { // Lluvia más frecuente
}

ParticleSystem::~ParticleSystem() {
    reset();
}

void ParticleSystem::setup(PhysicsWorld* physicsWorld) {
    this->physicsWorld = physicsWorld;
    
    // Configurar intervalo de emisión
    emissionInterval = 1.0f / emissionRate;
    
    // Inicializar paleta de colores
    initializeColorPalette();
    
    ofLogNotice("ParticleSystem") << "Sistema de partículas inicializado";
}

void ParticleSystem::update() {
    // Generar lluvia automática si está habilitada
    if (rainEnabled) {
        emitRain();
    }
    
    // Emitir partículas automáticamente (menos frecuente)
    timeSinceLastEmission += ofGetLastFrameTime();
    if (timeSinceLastEmission >= emissionInterval && particles.size() < maxParticles) {
        emitBurst(1);
        timeSinceLastEmission = 0.0f;
    }
    
    // Actualizar física de partículas
    updateParticlePhysics();
    
    // Remover partículas viejas
    removeOldParticles();
}

void ParticleSystem::draw() {
    ofPushStyle();
    
    for (int i = 0; i < particles.size(); i++) {
        if (particles[i] && particles[i]->isBody()) {
            // Obtener posición en píxeles
            ofVec2f pos = particles[i]->getPosition() * PhysicsWorld::PIXELS_PER_METER;
            
            // Calcular alpha basado en la edad
            float age = particleAges[i];
            float alpha = ofMap(age, 0, particleLifetime, 255, 0, true);
            
            // Dibujar partícula
            ofSetColor(particleColors[i], alpha);
            ofDrawCircle(pos, particleSize);
        }
    }
    
    ofPopStyle();
}

void ParticleSystem::reset() {
    // Destruir todas las partículas
    for (auto& particle : particles) {
        if (particle && particle->isBody()) {
            particle->destroy();
        }
    }
    
    particles.clear();
    particleAges.clear();
    particleColors.clear();
    
    ofLogNotice("ParticleSystem") << "Sistema de partículas reiniciado";
}

void ParticleSystem::resize(int w, int h) {
    // No hay nada específico que hacer aquí
    // Las partículas se manejan en el mundo de Box2D
}

void ParticleSystem::emitBurst(int count) {
    for (int i = 0; i < count && particles.size() < maxParticles; i++) {
        // Emitir desde la parte superior de la pantalla
        float x = ofRandom(ofGetWidth());
        float y = -10; // Fuera de la pantalla, arriba
        emitParticle(x, y);
    }
}

void ParticleSystem::emitAtPosition(float x, float y) {
    if (particles.size() < maxParticles) {
        emitParticle(x, y);
    }
}

void ParticleSystem::applyWindForce(const ofVec2f& windForce) {
    // Aplicar fuerza de viento a todas las partículas
    for (auto& particle : particles) {
        if (particle && particle->isBody()) {
            // Convertir fuerza de píxeles a metros
            ofVec2f forceInMeters = windForce / PhysicsWorld::PIXELS_PER_METER;
            particle->addForce(forceInMeters, 1.0f);
        }
    }
}

void ParticleSystem::initializeColorPalette() {
    colorPalette.clear();
    
    // Paleta de colores vibrantes
    colorPalette.push_back(ofColor(255, 100, 100)); // Rojo
    colorPalette.push_back(ofColor(100, 255, 100)); // Verde
    colorPalette.push_back(ofColor(100, 100, 255)); // Azul
    colorPalette.push_back(ofColor(255, 255, 100)); // Amarillo
    colorPalette.push_back(ofColor(255, 100, 255)); // Magenta
    colorPalette.push_back(ofColor(100, 255, 255)); // Cian
    colorPalette.push_back(ofColor(255, 150, 100)); // Naranja
    colorPalette.push_back(ofColor(150, 100, 255)); // Púrpura
}

ofColor ParticleSystem::getRandomColor() {
    if (colorPalette.empty()) {
        return ofColor(255, 255, 255);
    }
    
    int index = ofRandom(colorPalette.size());
    return colorPalette[index];
}

void ParticleSystem::removeOldParticles() {
    for (int i = particles.size() - 1; i >= 0; i--) {
        particleAges[i] += ofGetLastFrameTime();
        
        // Remover partículas viejas o que ya no existen
        if (particleAges[i] > particleLifetime || 
            !particles[i] || !particles[i]->isBody()) {
            
            if (particles[i] && particles[i]->isBody()) {
                particles[i]->destroy();
            }
            
            particles.erase(particles.begin() + i);
            particleAges.erase(particleAges.begin() + i);
            particleColors.erase(particleColors.begin() + i);
        }
    }
}

void ParticleSystem::emitParticle(float x, float y) {
    if (!physicsWorld) {
        ofLogError("ParticleSystem") << "PhysicsWorld no está inicializado";
        return;
    }
    
    // Crear nueva partícula
    auto particle = make_shared<ofxBox2dCircle>();
    particle->setPhysics(1.0f, 0.3f, 0.1f); // Masa, fricción, rebote
    particle->setup(physicsWorld->getBox2d().getWorld(), 
                   x / PhysicsWorld::PIXELS_PER_METER, 
                   y / PhysicsWorld::PIXELS_PER_METER, 
                   particleSize / PhysicsWorld::PIXELS_PER_METER);
    
    // Aplicar velocidad inicial hacia abajo
    particle->setVelocity(0, gravity / PhysicsWorld::PIXELS_PER_METER);
    
    // Añadir a la lista
    particles.push_back(particle);
    particleAges.push_back(0.0f);
    particleColors.push_back(getRandomColor());
}

void ParticleSystem::updateParticlePhysics() {
    // La física se actualiza automáticamente por Box2D
    // Aquí podríamos añadir lógica adicional si fuera necesario
}

void ParticleSystem::emitRain() {
    timeSinceLastRain += ofGetLastFrameTime();
    
    if (timeSinceLastRain >= rainInterval && particles.size() < maxParticles) {
        // Generar partículas de lluvia en toda la parte superior de la pantalla
        int numRainDrops = (int)(rainIntensity * 10.0f); // Intensidad de lluvia
        
        for (int i = 0; i < numRainDrops && particles.size() < maxParticles; i++) {
            // Posición aleatoria en la parte superior de la pantalla
            float x = ofRandom(0, ofGetWidth());
            float y = -10; // Empezar arriba de la pantalla
            
            // Crear partícula de lluvia
            auto particle = make_shared<ofxBox2dCircle>();
            particle->setPhysics(0.5f, 0.1f, 0.05f); // Más liviana que las partículas normales
            particle->setup(physicsWorld->getBox2d().getWorld(), 
                           x / PhysicsWorld::PIXELS_PER_METER, 
                           y / PhysicsWorld::PIXELS_PER_METER, 
                           (particleSize * 0.7f) / PhysicsWorld::PIXELS_PER_METER); // Más pequeña
            
            // Aplicar velocidad hacia abajo (más rápida que las partículas normales)
            float rainSpeed = gravity * 1.5f; // Lluvia más rápida
            particle->setVelocity(0, rainSpeed / PhysicsWorld::PIXELS_PER_METER);
            
            // Añadir a la lista
            particles.push_back(particle);
            particleAges.push_back(0.0f);
            
            // Color azul/gris para la lluvia
            ofColor rainColor = ofColor(100, 150, 255, 180);
            particleColors.push_back(rainColor);
        }
        
        timeSinceLastRain = 0.0f;
    }
}
