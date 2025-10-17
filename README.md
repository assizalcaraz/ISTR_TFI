# 🎯 Skeleton Particle Middleware

## 📋 Descripción

Middleware en openFrameworks que integra un sistema de seguimiento de esqueleto (MediaPipe) con un sistema de partículas audio-reactivo. Las partículas colisionan de forma realista con la silueta del usuario capturada en tiempo real, tratando la silueta como un cuerpo físico sólido.

## 🚀 Características

- ✅ **Seguimiento de Esqueleto**: Recepción de 33 keypoints vía OSC
- ✅ **Física Realista**: Motor de física Box2D para colisiones
- ✅ **Partículas Interactivas**: Sistema de partículas que chocan con el esqueleto
- ✅ **Lluvia Automática**: Generación continua de partículas de lluvia en toda la pantalla
- ✅ **Trenes de Partículas**: Click para lanzar trenes verticales de partículas
- ✅ **Reactividad de Audio**: Análisis de espectro para modular parámetros
- ✅ **Renderizado Avanzado**: FBOs para efectos visuales
- ✅ **Arquitectura Modular**: Clases separadas para cada funcionalidad

## 🏗️ Arquitectura

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   SkeletonInput │    │   PhysicsWorld  │    │  ParticleSystem │
│   (OSC/MediaPipe)│    │   (ofxBox2d)    │    │   (Partículas)  │
└─────────────────┘    └─────────────────┘    └─────────────────┘
         │                       │                       │
         ▼                       ▼                       ▼
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   AudioReactive │    │     Renderer    │    │   ofApp (Main)  │
│   (FFT/Audio)   │    │   (FBO/Shaders) │    │   (Coordinador) │
└─────────────────┘    └─────────────────┘    └─────────────────┘
```

## 🛠️ Instalación

### Prerrequisitos

1. **OpenFrameworks 0.12+** instalado
2. **ofxBox2d** addon
3. **ofxOsc** addon
4. **Compilador C++11** compatible

### Pasos de Instalación

1. **Clonar addons necesarios**:
   ```bash
   cd openframeworks/addons
   git clone https://github.com/vanderlin/ofxBox2d.git
   git clone https://github.com/arturoc/ofxOsc.git
   ```

2. **Compilar el proyecto**:
   ```bash
   make
   ```

3. **Ejecutar la aplicación**:
   ```bash
   ./bin/TFI
   ```

## ✅ Estado del Proyecto

**COMPILACIÓN EXITOSA** - El proyecto TFI compila correctamente y está listo para pruebas de funcionalidad.

### Módulos Implementados
- ✅ Estructura base del proyecto
- ✅ Configuración de ofxBox2d
- ✅ Configuración de ofxOsc
- ✅ Configuración de ofxMediaPipePython
- ✅ Sistema de física básico
- ✅ Sistema de partículas básico
- ✅ Sistema de audio reactivo
- ✅ Sistema de renderizado con FBO
- ✅ Migración a nuevo proyecto openFrameworks
- ✅ Compilación completa (framework AGL resuelto)
- ✅ Métodos faltantes implementados (drawSkeleton, resize)
- ⚠️ Integración con esqueleto (pendiente)
- ⚠️ Pruebas de funcionalidad (pendiente)

### Comandos de Compilación

```bash
# Navegar al directorio del proyecto
cd nuevoOF/

# Compilar el proyecto
make

# Compilar en modo Release
make Release

# Limpiar archivos compilados
make clean

# Ejecutar la aplicación
cd bin/nuevoOF.app/Contents/MacOS/
./nuevoOF

# O alternativamente
make RunRelease
```

## 🎮 Uso

### Controles

- **D**: Mostrar/Ocultar información de debug
- **P**: Mostrar/Ocultar cuerpos físicos
- **R**: Reiniciar sistema de partículas
- **SPACE**: Emitir ráfaga de partículas
- **L**: Activar/Desactivar lluvia automática
- **CLICK**: Lanzar tren de partículas vertical
- **ESC**: Salir de la aplicación

### Configuración OSC

El middleware recibe datos del esqueleto vía OSC en el puerto **12345** por defecto.

**Formato de mensajes OSC**:
```
/skeleton/joint_name x y confidence
```

**Ejemplo**:
```
/skeleton/leftShoulder 320.5 240.2 0.95
/skeleton/rightShoulder 400.1 245.8 0.92
```

## 🔧 Configuración

### Parámetros Ajustables

- **Escala Física**: 30 píxeles = 1 metro (Box2D)
- **Gravedad**: 20 unidades hacia abajo
- **Tasa de Emisión**: 10 partículas/segundo (base)
- **Tamaño de Partícula**: 3 píxeles
- **Tiempo de Vida**: 10 segundos

### Audio

- **Frecuencias Bajas**: Controlan fuerza del viento
- **Frecuencias Medias**: Añaden variación al viento
- **Frecuencias Altas**: Controlan tasa de emisión

## 📚 Clases Principales

### SkeletonInput
- Recepción de datos OSC
- Filtros de suavizado (EMA)
- Mapeo de 33 keypoints de MediaPipe

### PhysicsWorld
- Gestión del mundo Box2D
- Creación de cuerpos cinemáticos
- Conversión píxeles-metros

### ParticleSystem
- Gestión de partículas físicas
- Emisión automática y manual
- Aplicación de fuerzas externas

### AudioReactive
- Análisis de espectro de audio
- Generación de fuerzas basadas en audio
- Modulación de parámetros

### Renderer
- Renderizado con FBOs
- Efectos de estela y resplandor
- Composición final

## 🎨 Efectos Visuales

- **Estelas de Partículas**: FBO con fade para efecto de rastro
- **Colisiones Realistas**: Rebote y deslizamiento sobre el esqueleto
- **Reactividad de Audio**: Viento y emisión modulados por sonido
- **Cuerpos Cinemáticos**: El esqueleto no es afectado por las partículas

## 🐛 Solución de Problemas

### Audio No Funciona
- Verificar que el sistema tenga entrada de audio
- Comprobar permisos de micrófono
- El sistema funcionará sin audio (modo silencioso)

### Partículas No Colisionan
- Verificar que se estén recibiendo datos OSC
- Comprobar que el esqueleto esté siendo detectado
- Revisar configuración de escala píxeles-metros

### Rendimiento Bajo
- Reducir número máximo de partículas
- Deshabilitar efectos visuales
- Ajustar tasa de emisión

## 📝 Logs

El sistema genera logs detallados en la consola:
- Inicialización de módulos
- Recepción de datos OSC
- Errores de audio
- Información de debug

## 🔄 Integración con Proyectos Existentes

### Con Skeleton Tracker
1. Modificar el tracker para enviar datos vía OSC
2. Configurar puerto OSC (12345 por defecto)
3. Enviar mensajes con formato especificado

### Con Flow Fields
1. Reutilizar lógica de partículas
2. Adaptar sistema de fuerzas
3. Integrar con motor de física

## 📄 Licencia

Este proyecto es parte del trabajo de investigación del TFI.

## 👥 Autor: Assiz Alcaraz Baxter

Desarrollado como parte del Trabajo Final de Investigación (TFI) en la Universidad Nacional de las Artes.

---

**Nota**: Este middleware está diseñado para integrar sistemas existentes de seguimiento de esqueleto y partículas, proporcionando una interfaz física realista entre ambos.