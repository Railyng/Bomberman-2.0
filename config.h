#ifndef CONFIG_H
#define CONFIG_H

// Constantes de dimensiones (constexpr-like para C++98)
enum { filas = 13, columnas = 15 };

// --- el resto de tus extern ---
extern bool bombaActiva;
extern int  bombaX, bombaY;
extern int  tiempoBomba;
extern bool bloquesDestruidos;
extern bool juegoTerminado;
extern bool juegoGanado;
extern bool enPantallaInicio;

extern int  opcionSeleccionada;
extern const char* opcionesMenu[2];
extern const int totalOpciones;

extern int jugadorX, jugadorY;
extern int enemigo1X, enemigo1Y;
extern int enemigo2X, enemigo2Y;
extern int enemigo3X, enemigo3Y;
extern int dir1, dir2, dir3;
extern int ultimoMovimientoEnemigo1, ultimoMovimientoEnemigo2, ultimoMovimientoEnemigo3;
extern const int intervaloMovimiento;

extern int mapa[filas][columnas];

extern int jugador2X, jugador2Y;
extern bool battleMode;
extern bool bomba2Activa;
extern int  bomba2X, bomba2Y;
extern int  tiempoBomba2;
extern bool bloquesDestruidos2;
extern int  jugadorGanador;

extern int puertaX, puertaY;
extern bool puertaVisible;

extern int nivelActual;
void cargarNivel2();

extern int mapaNivel2[filas][columnas];

extern bool enPantallaFinNivel;
extern int  opcionFinSeleccionada;
extern const char* opcionesFinNivel[3];
extern const int totalOpcionesFin;

extern bool enPantallaGameOver;
extern int  opcionGOSeleccionada;
extern const char* opcionesGameOver[2];
extern const int totalOpcionesGO;

extern bool enPantallaVictoriaFinal;

#endif // CONFIG_H

