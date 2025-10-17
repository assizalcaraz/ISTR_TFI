# Makefile para Skeleton Particle Middleware

# Configuración básica
PROJECT_NAME = skeleton_particle_middleware
PROJECT_OS = osx

# Incluir configuración de openFrameworks
include $(OF_ROOT)/libs/openFrameworksCompiled/project/makefileCommon/compile.project.mk

# Configuración específica del proyecto
DEBUG_CFLAGS += -g -O0 -DDEBUG
RELEASE_CFLAGS += -O3 -DNDEBUG

# Configuración de addons
ADDONS = ofxBox2d ofxOsc

# Configuración de compilación
CFLAGS += -std=c++11
LDFLAGS += -framework OpenGL -framework GLUT

# Reglas de compilación
all: $(PROJECT_NAME)

$(PROJECT_NAME): $(OBJ)
	@echo "Linking $(PROJECT_NAME)..."
	$(LD) $(LDFLAGS) -o $(PROJECT_NAME) $(OBJ) $(LIBS)

clean:
	@echo "Cleaning $(PROJECT_NAME)..."
	rm -rf $(OBJ) $(PROJECT_NAME)

install: $(PROJECT_NAME)
	@echo "Installing $(PROJECT_NAME)..."
	cp $(PROJECT_NAME) $(OF_ROOT)/apps/$(PROJECT_NAME)/

.PHONY: all clean install
