# Configuración personalizada para TFI
# Resolver problema con framework AGL

# Configuración de addons
ADDONS = ofxBox2d ofxOsc

# Configuración específica del proyecto
DEBUG_CFLAGS += -g -O0 -DDEBUG
RELEASE_CFLAGS += -O3 -DNDEBUG

# Configuración de compilación
CFLAGS += -std=c++11

# Configuración de enlazado - remover AGL que no existe en macOS moderno
LDFLAGS = -framework Accelerate -framework AppKit -framework ApplicationServices -framework AVFoundation -framework AudioToolbox -framework Cocoa -framework CoreVideo -framework CoreAudio -framework CoreMedia -framework CoreFoundation -framework CoreServices -framework Metal -framework Foundation -framework IOKit -framework OpenGL -framework QuartzCore -framework Security -framework SystemConfiguration