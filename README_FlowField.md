# Flow Field Simple

Este proyecto implementa un sistema de Flow Field simplificado basado en "The Nature of Code" de Daniel Shiffman, adaptado para openFrameworks.

## ¿Qué es un Flow Field?

Un Flow Field es un campo de vectores que define la dirección y fuerza del movimiento en cada punto del espacio. Las partículas siguen este campo, creando patrones de movimiento orgánicos y fluidos.

## Características Implementadas

### Clase FlowField
- Genera un campo de vectores basado en noise de Perlin
- Parámetros predefinidos para simplicidad
- Visualización opcional del campo de vectores
- Lookup eficiente para obtener fuerzas en posiciones específicas

### Clase Particle (Simplificada)
- Partículas básicas con posición, velocidad y aceleración
- Colores aleatorios para cada partícula
- Método `followFlowField()` para seguir el campo
- Envolvimiento automático en los bordes de la pantalla

### Controles Simples
- **F**: Mostrar/Ocultar la visualización del Flow Field
- **R**: Reiniciar todas las partículas
- **Click**: Agregar una nueva partícula en la posición del mouse

## Parámetros Predefinidos

- **Resolution**: 25 píxeles (densidad del grid)
- **Noise Scale**: 0.1 (escala del noise de Perlin)
- **Noise Strength**: 1.0 (fuerza de los vectores)
- **Time Scale**: 0.01 (velocidad de cambio temporal)
- **Partículas iniciales**: 50

## Cómo Funciona

1. El FlowField genera una grilla de vectores basada en noise de Perlin
2. Cada partícula consulta el vector en su posición actual
3. La partícula aplica esta fuerza como aceleración
4. El campo se actualiza continuamente, creando movimiento fluido
5. Las partículas se envuelven automáticamente en los bordes

## Características Visuales

- **Partículas coloridas**: Cada partícula tiene un color aleatorio
- **Fade sutil**: Las partículas dejan un rastro sutil
- **Flow field opcional**: Se puede visualizar el campo de vectores
- **Interactividad**: Click para agregar partículas

## Inspiración

Basado en el capítulo 5 de "The Nature of Code" de Daniel Shiffman:
https://natureofcode.com/autonomous-agents/#flow-fields

## Compilación y Ejecución

### Opción 1: Usando Make
```bash
# Compilar
make clean && make

# Ejecutar
./bin/Clase
```

### Opción 2: Usando el script de conveniencia
```bash
# Hacer ejecutable (solo la primera vez)
chmod +x run.sh

# Ejecutar
./run.sh
```

### Opción 3: Usando Xcode
Abre el archivo `Clase 2_flow_fields.xcodeproj` en Xcode y ejecuta el proyecto.

## Solución de Problemas

Si encuentras errores de compilación:
1. Verifica que openFrameworks esté instalado correctamente
2. Asegúrate de que la ruta en `config.make` sea correcta
3. Ejecuta `make clean` antes de compilar nuevamente
