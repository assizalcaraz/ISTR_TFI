#include "SkeletonInput.h"

SkeletonInput::SkeletonInput() 
    : oscPort(12345)
    , smoothingEnabled(true)
    , smoothingFactor(0.3f) {
}

SkeletonInput::~SkeletonInput() {
    oscReceiver.stop();
}

void SkeletonInput::setup() {
    // Configurar receptor OSC
    oscReceiver.setup(oscPort);
    
    // Inicializar mapeo de landmarks
    initializeLandmarkMapping();
    
    // Inicializar datos del esqueleto
    currentSkeleton = SkeletonData();
    previousSkeleton = SkeletonData();
    
    ofLogNotice("SkeletonInput") << "Configurado para recibir OSC en puerto " << oscPort;
}

void SkeletonInput::update() {
    // Procesar mensajes OSC
    while(oscReceiver.hasWaitingMessages()) {
        ofxOscMessage message;
        oscReceiver.getNextMessage(message);
        processOscMessage(message);
    }
    
    // Aplicar suavizado si está habilitado
    if (smoothingEnabled) {
        applySmoothing();
    }
}

void SkeletonInput::processOscMessage(const ofxOscMessage& message) {
    // Esperamos mensajes con formato: /skeleton/joint_name x y confidence
    string address = message.getAddress();
    
    if (address.find("/skeleton/") == 0) {
        string jointName = address.substr(9); // Remover "/skeleton/"
        
        if (message.getNumArgs() >= 3) {
            float x = message.getArgAsFloat(0);
            float y = message.getArgAsFloat(1);
            float conf = message.getArgAsFloat(2);
            
            ofVec2f position(x, y);
            
            // Actualizar datos del esqueleto
            currentSkeleton.joints[jointName] = position;
            currentSkeleton.confidence[jointName] = conf;
            currentSkeleton.isDetected = true;
            
            // Calcular confianza general (promedio de todas las articulaciones)
            float totalConfidence = 0.0f;
            int validJoints = 0;
            
            for (const auto& pair : currentSkeleton.confidence) {
                totalConfidence += pair.second;
                validJoints++;
            }
            
            if (validJoints > 0) {
                currentSkeleton.overallConfidence = totalConfidence / validJoints;
            }
        }
    }
}

void SkeletonInput::applySmoothing() {
    for (auto& joint : currentSkeleton.joints) {
        const string& jointName = joint.first;
        const ofVec2f& newPosition = joint.second;
        
        // Aplicar filtro EMA
        ofVec2f smoothedPosition = smoothJoint(jointName, newPosition);
        joint.second = smoothedPosition;
    }
}

ofVec2f SkeletonInput::smoothJoint(const string& jointName, const ofVec2f& newPosition) {
    // Si es la primera vez que vemos esta articulación, inicializar
    if (smoothedJoints.find(jointName) == smoothedJoints.end()) {
        smoothedJoints[jointName] = newPosition;
        return newPosition;
    }
    
    // Aplicar filtro EMA: smoothed = alpha * new + (1 - alpha) * previous
    ofVec2f& previous = smoothedJoints[jointName];
    ofVec2f smoothed = smoothingFactor * newPosition + (1.0f - smoothingFactor) * previous;
    
    // Actualizar para la siguiente iteración
    previous = smoothed;
    
    return smoothed;
}

void SkeletonInput::initializeLandmarkMapping() {
    // Mapeo de los 33 keypoints de MediaPipe Pose
    landmarkMapping = {
        {0, "nose"},
        {1, "leftEyeInner"}, {2, "leftEye"}, {3, "leftEyeOuter"},
        {4, "rightEyeInner"}, {5, "rightEye"}, {6, "rightEyeOuter"},
        {7, "leftEar"}, {8, "rightEar"},
        {9, "mouthLeft"}, {10, "mouthRight"},
        {11, "leftShoulder"}, {12, "rightShoulder"},
        {13, "leftElbow"}, {14, "rightElbow"},
        {15, "leftWrist"}, {16, "rightWrist"},
        {17, "leftPinky"}, {18, "rightPinky"},
        {19, "leftIndex"}, {20, "rightIndex"},
        {21, "leftThumb"}, {22, "rightThumb"},
        {23, "leftHip"}, {24, "rightHip"},
        {25, "leftKnee"}, {26, "rightKnee"},
        {27, "leftAnkle"}, {28, "rightAnkle"},
        {29, "leftHeel"}, {30, "rightHeel"},
        {31, "leftFootIndex"}, {32, "rightFootIndex"}
    };
}
