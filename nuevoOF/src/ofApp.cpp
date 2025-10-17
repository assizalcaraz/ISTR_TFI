#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
    ofSetWindowTitle("Skeleton Particle Middleware");
    ofSetFrameRate(60);
    ofSetBackgroundColor(0, 0, 0);
    
    // Configuración inicial
    showDebugInfo = true;
    showPhysicsBodies = false;
    
    // Inicializar módulos
    physicsWorld.setup();
    skeletonInput.setup();
    particleSystem.setup(&physicsWorld);
    audioReactive.setup();
    renderer.setup();
    
    ofLogNotice("ofApp") << "Middleware inicializado correctamente";
}

//--------------------------------------------------------------
void ofApp::update(){
    // Actualizar entrada del esqueleto
    skeletonInput.update();
    
    // Actualizar mundo físico
    physicsWorld.update();
    
    // Actualizar sistema de partículas
    particleSystem.update();
    
    // Actualizar reactividad de audio
    audioReactive.update();
    
    // Aplicar fuerzas de audio a las partículas
    if (audioReactive.isReady()) {
        ofVec2f windForce = audioReactive.getWindForce();
        particleSystem.applyWindForce(windForce);
        
        float emissionRate = audioReactive.getEmissionRate();
        particleSystem.setEmissionRate(emissionRate);
    }
}

//--------------------------------------------------------------
void ofApp::draw(){
    // Comenzar renderizado con FBO
    renderer.begin();
    
    // Dibujar partículas
    particleSystem.draw();
    
    // Dibujar esqueleto si está disponible
    if (skeletonInput.isSkeletonDetected()) {
        SkeletonData skeletonData = skeletonInput.getSkeletonData();
        physicsWorld.updateSkeletonBodies(skeletonData);
        physicsWorld.drawSkeleton();
    }
    
    // Finalizar renderizado
    renderer.end();
    
    // Dibujar información de debug
    if (showDebugInfo) {
        drawDebugInfo();
    }
}

//--------------------------------------------------------------
void ofApp::drawDebugInfo(){
    ofPushStyle();
    ofSetColor(255, 255, 255);
    
    int y = 20;
    ofDrawBitmapString("=== SKELETON PARTICLE MIDDLEWARE ===", 10, y);
    y += 20;
    
    ofDrawBitmapString("FPS: " + ofToString(ofGetFrameRate(), 1), 10, y);
    y += 15;
    
    ofDrawBitmapString("Partículas: " + ofToString(particleSystem.getParticleCount()), 10, y);
    y += 15;
    
    ofDrawBitmapString("Esqueleto detectado: " + string(skeletonInput.isSkeletonDetected() ? "SÍ" : "NO"), 10, y);
    y += 15;
    
    if (audioReactive.isReady()) {
        ofDrawBitmapString("Audio: " + ofToString(audioReactive.getAudioLevel(), 2), 10, y);
        y += 15;
        ofDrawBitmapString("Viento: " + ofToString(audioReactive.getWindForce().length(), 2), 10, y);
        y += 15;
    }
    
    ofDrawBitmapString("", 10, y);
    y += 15;
    ofDrawBitmapString("CONTROLES:", 10, y);
    y += 15;
    ofDrawBitmapString("D - Mostrar/Ocultar Debug", 10, y);
    y += 15;
    ofDrawBitmapString("P - Mostrar/Ocultar Cuerpos Físicos", 10, y);
    y += 15;
    ofDrawBitmapString("R - Reiniciar Partículas", 10, y);
    y += 15;
    ofDrawBitmapString("SPACE - Emitir Partículas", 10, y);
    y += 15;
    ofDrawBitmapString("CLICK - Lanzar Tren de Partículas", 10, y);
    y += 15;
    ofDrawBitmapString("L - Activar/Desactivar Lluvia", 10, y);
    
    ofPopStyle();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
    switch(key) {
        case 'd':
        case 'D':
            showDebugInfo = !showDebugInfo;
            break;
            
        case 'p':
        case 'P':
            showPhysicsBodies = !showPhysicsBodies;
            physicsWorld.setDrawBodies(showPhysicsBodies);
            break;
            
        case 'r':
        case 'R':
            particleSystem.reset();
            ofLogNotice("ofApp") << "Sistema de partículas reiniciado";
            break;
            
        case ' ':
            particleSystem.emitBurst(10);
            break;
            
        case 'l':
        case 'L':
            // Alternar lluvia automática
            static bool rainEnabled = true;
            rainEnabled = !rainEnabled;
            particleSystem.setRainEnabled(rainEnabled);
            ofLogNotice("ofApp") << "Lluvia " << (rainEnabled ? "activada" : "desactivada");
            break;
            
        case OF_KEY_ESC:
            ofExit();
            break;
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){
    
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y){
    
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){
    
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
    // Lanzar tren de partículas vertical desde arriba hacia abajo
    int numParticles = 20; // Número de partículas en el tren
    float spacing = 8.0f; // Espaciado entre partículas
    
    for (int i = 0; i < numParticles; i++) {
        float trainY = -50 - (i * spacing); // Empezar arriba de la pantalla
        particleSystem.emitAtPosition(x, trainY);
    }
    
    ofLogNotice("ofApp") << "Tren de partículas lanzado en (" << x << ", " << y << ")";
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){
    
}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){
    
}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){
    
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){
    physicsWorld.resize(w, h);
    particleSystem.resize(w, h);
    renderer.resize(w, h);
}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){
    
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){
    
}

//--------------------------------------------------------------
void ofApp::exit(){
    ofLogNotice("ofApp") << "Cerrando middleware...";
}
