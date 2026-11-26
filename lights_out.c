#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// Definimos las dimensiones máximas que puede tener el tablero
#define TAM_MAX 5

// Dimensiones válidas según el enunciado
const int TAM_3 = 3;
const int TAM_4 = 4;
const int TAM_5 = 5;

// Estructura global para las estadísticas
typedef struct {
    int jugadas;
    int ganadas;
    int perdidas;
    int abandonadas;
    int interaccionesTotal;
} Estadisticas;

// Descarta lo que quede en la línea de entrada.
// Devuelve false si se llegó al fin de la entrada (EOF), para no quedar en un bucle infinito.
bool limpiarBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n') {
        if (ch == EOF) return false;
    }
    return true;
}

// --- FUNCIONES DEL TABLERO ---

// Plantillas globales para las configuraciones predefinidas
static const bool plantilla3[3][TAM_MAX] = {
    {true, true, false, false, false},
    {false, true, true, false, false},
    {true, false, false, false, false}
};

static const bool plantilla4[4][TAM_MAX] = {
    {true, true, true, false, false},
    {false, true, false, true, false},
    {true, false, true, false, false},
    {false, false, true, true, false}
};

static const bool plantilla5[5][TAM_MAX] = {
    {true, true, false, false, true},
    {false, true, true, false, false},
    {true, false, true, false, true},
    {false, false, true, true, false},
    {true, false, false, true, true}
};

/**
 * @brief Inicializa el tablero con una configuración predefinida de luces.
 * 
 * @param tablero Matriz bidimensional de booleanos donde se guarda el estado de las luces.
 * @param dimension El tamaño real del tablero seleccionado (3, 4 o 5).
 * @param configElegida Número de patrón o configuración inicial que se desea cargar.
 */
void inicializarTablero(bool tablero[TAM_MAX][TAM_MAX], int dimension, int configElegida) {
    int centro = dimension / 2;

    switch (configElegida) {
        case 1: // Diamante centrado
            if(dimension%2!=0) { //solo funciona en impares
                for (int i = 0; i < dimension; i++) {
                    for (int j = 0; j < dimension; j++) {
                        int distancia = abs(i - centro) + abs(j - centro);
                        tablero[i][j] = (distancia <= centro);
                    }
                }
            }else{
                for (int i = 0; i < dimension; i++) { //apaga las 4 esquinas y las que estan en el centro y enciende el resto
                    for (int j = 0; j < dimension; j++) {
                        if ((i == 0 && j == 0) || (i == 0 && j == dimension - 1) ||
                            (i == dimension - 1 && j == 0) || (i == dimension - 1 && j == dimension - 1) ||
                            (i == centro && j == centro) || (i == centro && j == centro - 1) ||
                            (i == centro - 1 && j == centro) || (i == centro - 1 && j == centro - 1)) {
                            tablero[i][j] = false;
                        } else {
                            tablero[i][j] = true;
                        }
                    }
                }
            }
            break;

        case 2: // Alternado
            for (int i = 0; i < dimension; i++) {
                for (int j = 0; j < dimension; j++) {
                    tablero[i][j] = ((i + j) % 2 == 0);
                }
            }
            break;

        case 3: // Plantilla específica por dimensión
            if (dimension == 3) {
                for (int r = 0; r < 3; ++r)
                    for (int c = 0; c < 3; ++c)
                        tablero[r][c] = plantilla3[r][c];
            } else if (dimension == 4) {
                for (int r = 0; r < 4; ++r)
                    for (int c = 0; c < 4; ++c)
                        tablero[r][c] = plantilla4[r][c];
            } else if (dimension == 5) {
                for (int r = 0; r < 5; ++r)
                    for (int c = 0; c < 5; ++c)
                        tablero[r][c] = plantilla5[r][c];
            } else {
                for (int i = 0; i < dimension; i++) for (int j = 0; j < dimension; j++) tablero[i][j] = false;
            }
            break;

        default:
            for (int i = 0; i < dimension; i++) for (int j = 0; j < dimension; j++) tablero[i][j] = false;
            break;
    }
}
        

/**
 * @brief Dibuja de forma visual el tablero de juego actual en la consola de comandos.
 * 
 * Muestra los índices de las filas y columnas junto a los caracteres correspondientes:
 * '@' para una luz encendida (true) y '.' para una luz apagada (false).
 * 
 * @param tablero Matriz bidimensional con los estados actuales de las luces.
 * @param dimension El tamaño actual del tablero (3, 4 o 5) para limitar el dibujado.
 */
void mostrarTablero(bool tablero[TAM_MAX][TAM_MAX], int dimension) {
    printf("\n    ");
    for (int j = 0; j < dimension; j++) {
        printf("%d ", j);
    }
    printf("\n   ");
    for (int j = 0; j < dimension * 2; j++) {
        printf("-");
    }
    printf("\n");

    for (int i = 0; i < dimension; i++) {
        printf("%d | ", i);
        for (int j = 0; j < dimension; j++) {
            printf(tablero[i][j] ? "@ " : ". ");
        }
        printf("\n");
    }
    printf("\n");
}

/**
 * @brief Verifica si el jugador logró apagar todas las luces del tablero (condición de victoria).
 * 
 * Recorre la matriz buscando si queda alguna celda en 'true'. Si encuentra al menos una,
 * el juego continúa. Si todas están en 'false', el usuario gana.
 * 
 * @param tablero Matriz bidimensional a evaluar.
 * @param dimension Tamaño actual del tablero de juego.
 * @return true Si todas las luces están apagadas (victoria).
 * @return false Si queda al menos una luz encendida.
 */
bool comprobarVictoria(bool tablero[TAM_MAX][TAM_MAX], int dimension) {
    for (int i = 0; i < dimension; i++) {
        for (int j = 0; j < dimension; j++) {
            if (tablero[i][j]) return false;
        }
    }
    return true;
}

/**
 * @brief Invierte el estado de una única celda del tablero.
 * 
 * Realiza una operación lógica NOT sobre el valor booleano. Antes de hacerlo, valida
 * que las coordenadas ingresadas estén dentro de los límites del tablero para evitar desbordamientos.
 * 
 * @param tablero Matriz bidimensional que se va a modificar.
 * @param dimension Tamaño del tablero para realizar la validación de límites.
 * @param f Índice de la fila de la celda.
 * @param c Índice de la columna de la celda.
 */
void conmutarCelda(bool tablero[TAM_MAX][TAM_MAX], int dimension, int f, int c) {
    if (f >= 0 && f < dimension && c >= 0 && c < dimension) { //si está dentro de los límites del tablero
        tablero[f][c] = !tablero[f][c];
    }
}

/**
 * @brief invierte la celda seleccionada y sus cuatro vecinas directas.
 * 
 * Llama a la función 'conmutarCelda' para la posición del centro, arriba, abajo, izquierda y derecha
 * 
 * @param tablero Matriz bidimensional sobre la cual se aplica el movimiento en cruz.
 * @param dimension Tamaño del tablero de juego.
 * @param f Fila elegida por el jugador.
 * @param c Columna elegida por el jugador.
 */
void realizarJugada(bool tablero[TAM_MAX][TAM_MAX], int dimension, int f, int c) {
    conmutarCelda(tablero, dimension, f, c);     // Centro
    conmutarCelda(tablero, dimension, f - 1, c); // Arriba
    conmutarCelda(tablero, dimension, f + 1, c); // Abajo
    conmutarCelda(tablero, dimension, f, c - 1); // Izquierda
    conmutarCelda(tablero, dimension, f, c + 1); // Derecha
}

// --- FLUJO PRINCIPAL DE LA PARTIDA ---

/**
 * @brief Controla el bucle principal de una partida individual del juego.
 * 
 * Inicializa el tablero, gestiona los turnos del usuario pidiendo coordenadas por consola,
 * contabiliza las interacciones y determina si el juego finaliza por victoria, derrota
 * (límite de movimientos) o abandono (-1, -1). Modifica las estadísticas generales del juego.
 * 
 * @param dimension El tamaño de la matriz en la que se va a jugar (3, 4 o 5).
 * @param est Puntero a la estructura Estadisticas correspondiente al tamaño elegido para actualizar sus datos directamente.
 */
void jugarPartida(int dimension, Estadisticas* est) {
    static int ultimaConfig = -1;
    int configinicial=0;
    do {
        configinicial = 1 + rand() % 3;
    } while (configinicial == ultimaConfig);

    ultimaConfig = configinicial;
  
    bool tablero[TAM_MAX][TAM_MAX];
    inicializarTablero(tablero, dimension, configinicial);

    int maxInteracciones = dimension * 5;
    int interacciones = 0;
    bool abandono = false;

    est->jugadas++;
    printf("Configuracion inicial seleccionada: %d\n", configinicial);
    while (interacciones < maxInteracciones && !comprobarVictoria(tablero, dimension)) {
        mostrarTablero(tablero, dimension);
        
        printf("Movimientos: %d / %d\n", interacciones, maxInteracciones);
        printf("Ingrese fila y columna (o -1 -1 para abandonar): ");
        
        int f, c;
        if (scanf("%d %d", &f, &c) != 2) {
            // Limpiar el búfer en caso de entrada inválida no numérica para evitar bucles infinitos
            if (!limpiarBuffer()) {   // EOF: se toma como abandono
                abandono = true;
                break;
            }
            printf("Entrada no valida.\n");
            continue;
        }

        if (f == -1 && c == -1) {
            abandono = true;
            break;
        }

        if (f >= 0 && f < dimension && c >= 0 && c < dimension) {
            realizarJugada(tablero, dimension, f, c);
            interacciones++;
        } else {
            printf("¡Coordenadas invalidas! Intente de nuevo.\n");
        }
    }

    est->interaccionesTotal += interacciones;
    if (abandono) {
        printf("Partida abandonada\n");
        est->abandonadas++;
    } else if (comprobarVictoria(tablero, dimension)) {
        mostrarTablero(tablero, dimension);
        printf("Felicitaciones! Dejaste la habitacion a oscuras\a\n");
        est->ganadas++;
    } else {
        printf("Te quedaste sin movimientos :( Perdiste!\n");
        est->perdidas++;
    }
}

/**
 * @brief Imprime en la consola el informe completo con el rendimiento acumulado del usuario.
 * 
 * Muestra de forma organizada las partidas jugadas, ganadas, perdidas e interacciones
 * realizadas para cada una de las tres dimensiones disponibles (3x3, 4x4 y 5x5), así como los abandonos globales.
 * 
 * @param e3 Estructura de estadísticas acumuladas en tableros de 3x3.
 * @param e4 Estructura de estadísticas acumuladas en tableros de 4x4.
 * @param e5 Estructura de estadísticas acumuladas en tableros de 5x5.
 */
void mostrarEstadisticas(Estadisticas e3, Estadisticas e4, Estadisticas e5) {
    printf("\n=== ESTADISTICAS FINALES DE DESEMPEÑO ===\n");
    printf("Partidas en 3x3 - Ganadas: %d vs Perdidas: %d - Jugadas: %d - Interacciones: %d\n",
           e3.ganadas, e3.perdidas, e3.jugadas, e3.interaccionesTotal);
    printf("Partidas en 4x4 - Ganadas: %d vs Perdidas: %d - Jugadas: %d - Interacciones: %d\n",
           e4.ganadas, e4.perdidas, e4.jugadas, e4.interaccionesTotal);
    printf("Partidas en 5x5 - Ganadas: %d vs Perdidas: %d - Jugadas: %d - Interacciones: %d\n",
           e5.ganadas, e5.perdidas, e5.jugadas, e5.interaccionesTotal);

    int totalAbandonos = e3.abandonadas + e4.abandonadas + e5.abandonadas;
    if (totalAbandonos > 0) {
        printf("Partidas Abandonadas totales: %d\n", totalAbandonos);
    }
}

/**
 * @brief Punto de entrada principal de la aplicación.
 * 
 * Declara las variables globales de estadísticas, muestra el menú inicial de Lights Out,
 * recibe las opciones del usuario y direcciona el flujo del programa hacia las partidas correspondientes
 * o hacia el cierre definitivo mostrando el panel estadístico.
 * 
 * @return int Código de salida del programa (0 si se ejecuta sin errores).
 */
int main() {
    // Inicializamos la semilla aleatoria
    srand((unsigned int)time(NULL));
    // Inicializamos las estructuras en 0
    Estadisticas est3 = {0}, est4 = {0}, est5 = {0};
    int opcion;

    do {
        printf("--- LIGHTS OUT ---\n");
        printf("Seleccione dimension de la matriz o ingrese 4 para salir y ver estadisticas:\n");
        printf("1. 3x3\n2. 4x4\n3. 5x5\n4. Salir y ver estadisticas\n");
        printf("Opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            opcion = limpiarBuffer() ? 0 : 4;   // EOF: salir y mostrar estadisticas
        }

        if (opcion >= 1 && opcion <= 3) {
            int dim = (opcion == 1) ? TAM_3 : (opcion == 2) ? TAM_4 : TAM_5;
            Estadisticas* estActual = (opcion == 1) ? &est3 : (opcion == 2) ? &est4 : &est5;

            jugarPartida(dim, estActual);
        }
    } while (opcion != 4);

    mostrarEstadisticas(est3, est4, est5);
    return 0;
}