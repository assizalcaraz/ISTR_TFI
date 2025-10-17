# Configuración del proyecto Skeleton Particle Middleware

# Configuración de compilación
PROJECT_NAME = skeleton_particle_middleware
PROJECT_OS = osx

# Configuración de addons
ADDONS = ofxBox2d ofxOsc

# Configuración de compilación
DEBUG_CFLAGS = -g -O0
RELEASE_CFLAGS = -O3

# Configuración específica de macOS
ifeq ($(PROJECT_OS),osx)
    ARCH = x86_64
    CFLAGS += -arch $(ARCH)
    LDFLAGS += -arch $(ARCH)
endif
