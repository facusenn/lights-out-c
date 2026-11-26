# Lights Out en C

Juego de consola **Lights Out** ("¡Apagá las luces!"), trabajo final de Taller de Programación I (Analista Universitario en Sistemas).

El tablero es una matriz de luces encendidas (`@`) y apagadas (`.`). Al elegir una celda se invierte su estado y el de sus vecinas de arriba, abajo, izquierda y derecha. El objetivo es dejar todo apagado antes de quedarse sin movimientos.

```
    0 1 2
   ------
0 | @ @ .
1 | . @ @
2 | @ . .

Movimientos: 0 / 15
Ingrese fila y columna (o -1 -1 para abandonar):
```

## Funcionalidades

- Tableros de **3x3, 4x4 y 5x5**, con un límite de movimientos de 5 × dimensión.
- **Tres configuraciones iniciales** (diamante, alternado y plantilla por tamaño). Se elige una al azar y nunca se repite la de la partida anterior.
- **Estadísticas por tamaño**: partidas jugadas, ganadas, perdidas, abandonadas e interacciones.
- **Validación de entrada**: coordenadas fuera de rango, texto no numérico y fin de entrada (EOF) sin colgar el programa.

## Compilar y jugar

Requiere `gcc` y `make` (en Windows: WSL, MSYS2 o MinGW).

```bash
make run
```

## Diseño

Todo está en `lights_out.c`, separado en funciones con una sola responsabilidad: `inicializarTablero`, `mostrarTablero`, `conmutarCelda`, `realizarJugada`, `comprobarVictoria`, `jugarPartida` y `mostrarEstadisticas`. Cada una está documentada con comentarios estilo Doxygen. El tablero es una matriz estática de `bool`, sin memoria dinámica.
