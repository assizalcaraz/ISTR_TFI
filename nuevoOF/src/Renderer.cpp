#include "Renderer.h"

Renderer::Renderer() 
    : width(1280)
    , height(720)
    , trailEnabled(true)
    , trailFade(0.95f)
    , glowEnabled(false)
    , glowIntensity(1.0f)
    , renderMode(0) {
}

Renderer::~Renderer() {
    // Los FBOs se liberan automáticamente
}

void Renderer::setup() {
    setupFBOs();
    setupShaders();
    
    ofLogNotice("Renderer") << "Renderer inicializado";
}

void Renderer::begin() {
    // Comenzar renderizado en el FBO de partículas
    particleFbo.begin();
    
    if (trailEnabled) {
        // Renderizar efecto de estela
        renderTrails();
    } else {
        // Limpiar FBO
        ofClear(0, 0, 0, 0);
    }
}

void Renderer::end() {
    // Finalizar renderizado de partículas
    particleFbo.end();
    
    // Renderizar composición final
    renderFinal();
}

void Renderer::resize(int w, int h) {
    width = w;
    height = h;
    setupFBOs();
}

void Renderer::setupFBOs() {
    // Configurar FBO de partículas
    particleFbo.allocate(width, height, GL_RGBA);
    particleFbo.begin();
    ofClear(0, 0, 0, 0);
    particleFbo.end();
    
    // Configurar FBO del esqueleto
    skeletonFbo.allocate(width, height, GL_RGBA);
    skeletonFbo.begin();
    ofClear(0, 0, 0, 0);
    skeletonFbo.end();
    
    // Configurar FBO final
    finalFbo.allocate(width, height, GL_RGBA);
    finalFbo.begin();
    ofClear(0, 0, 0, 0);
    finalFbo.end();
}

void Renderer::setupShaders() {
    // Crear shaders básicos
    // Nota: En una implementación completa, aquí cargarías shaders desde archivos
    
    // Shader de glow (efecto de resplandor)
    string glowVertexShader = R"(
        #version 330
        in vec4 position;
        in vec2 texcoord;
        out vec2 texCoordVarying;
        void main() {
            gl_Position = position;
            texCoordVarying = texcoord;
        }
    )";
    
    string glowFragmentShader = R"(
        #version 330
        in vec2 texCoordVarying;
        out vec4 fragColor;
        uniform sampler2D tex;
        uniform float intensity;
        void main() {
            vec4 color = texture(tex, texCoordVarying);
            fragColor = color * intensity;
        }
    )";
    
    glowShader.setupShaderFromSource(GL_VERTEX_SHADER, glowVertexShader);
    glowShader.setupShaderFromSource(GL_FRAGMENT_SHADER, glowFragmentShader);
    glowShader.linkProgram();
    
    // Shader de trails (efecto de estela)
    string trailVertexShader = R"(
        #version 330
        in vec4 position;
        in vec2 texcoord;
        out vec2 texCoordVarying;
        void main() {
            gl_Position = position;
            texCoordVarying = texcoord;
        }
    )";
    
    string trailFragmentShader = R"(
        #version 330
        in vec2 texCoordVarying;
        out vec4 fragColor;
        uniform sampler2D tex;
        uniform float fade;
        void main() {
            vec4 color = texture(tex, texCoordVarying);
            fragColor = color * fade;
        }
    )";
    
    trailShader.setupShaderFromSource(GL_VERTEX_SHADER, trailVertexShader);
    trailShader.setupShaderFromSource(GL_FRAGMENT_SHADER, trailFragmentShader);
    trailShader.linkProgram();
}

void Renderer::renderTrails() {
    // Dibujar rectángulo semi-transparente para crear efecto de estela
    ofPushStyle();
    ofSetColor(0, 0, 0, (1.0f - trailFade) * 255);
    ofDrawRectangle(0, 0, width, height);
    ofPopStyle();
}

void Renderer::renderGlow() {
    if (!glowEnabled) {
        return;
    }
    
    // Aplicar shader de glow
    glowShader.begin();
    glowShader.setUniform1f("intensity", glowIntensity);
    particleFbo.draw(0, 0);
    glowShader.end();
}

void Renderer::renderFinal() {
    // Renderizar composición final
    ofPushStyle();
    
    // Dibujar partículas
    particleFbo.draw(0, 0);
    
    // Aplicar efectos de glow si están habilitados
    if (glowEnabled) {
        renderGlow();
    }
    
    ofPopStyle();
}
