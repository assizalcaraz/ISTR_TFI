# Makefile para TFI - Integración Skeleton + Flow Fields

# Configuración básica
PROJECT_NAME = TFI

# Incluir configuración personalizada
include config.make

# Incluir configuración de openFrameworks
include $(OF_ROOT)/libs/openFrameworksCompiled/project/makefileCommon/compile.project.mk

# Reglas de compilación
all: $(PROJECT_NAME)

$(PROJECT_NAME): $(OBJ)
	@echo "Linking $(PROJECT_NAME)..."
	$(LD) $(LDFLAGS) -o $(PROJECT_NAME) $(OBJ) $(LIBS)

clean:
	@echo "Cleaning $(PROJECT_NAME)..."
	rm -rf $(OBJ) $(PROJECT_NAME)

.PHONY: all clean
