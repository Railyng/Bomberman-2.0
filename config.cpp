#include "config.h"

// ====== Estado general ======
bool bombaActiva = false;
int  bombaX = 0, bombaY = 0;
int  tiempoBomba = 0;
bool bloquesDestruidos = false;
bool juegoTerminado = false;
bool juegoGanado = false;
bool enPantallaInicio = true;

int  opcionSeleccionada = 0;
const char* opcionesMenu[2] = { "NORMAL GAME", "BATTLE MODE" };
const int totalOpciones = 2;

// ====== Jugadores / enemigos (solo comunes) ======
int jugadorX = 1, jugadorY = 1;
// OJO: enemigo1X, enemigo2X, enemigo3X defínelos en UN SOLO archivo.
// Si ya los tienes en game.cpp, NO los declares aquí.
int dir1 = 1, dir2 = 1, dir3 = 1;
int ultimoMovimientoEnemigo1 = 0;
int ultimoMovimientoEnemigo2 = 0;
int ultimoMovimientoEnemigo3 = 0;
const int intervaloMovimiento = 1000;

int jugador2X = 13, jugador2Y = 11;
bool battleMode = false;
bool bomba2Activa = false;
int  bomba2X = 0, bomba2Y = 0;
int  tiempoBomba2 = 0;
bool bloquesDestruidos2 = false;
int  jugadorGanador = 0;

// ====== Puerta ======
int  puertaX = -1, puertaY = -1;
bool puertaVisible = false;

// ====== Nivel actual ======
int nivelActual = 1;

// ====== Menú Fin de Nivel ======
bool enPantallaFinNivel = false;
int  opcionFinSeleccionada = 0;
const char* opcionesFinNivel[3] = { "CONTINUAR", "REPETIR NIVEL", "VOLVER AL INICIO" };
const int totalOpcionesFin = 3;

// ====== Menú Game Over ======
bool enPantallaGameOver = false;
int  opcionGOSeleccionada = 0;
const char* opcionesGameOver[2] = { "REINTENTAR", "VOLVER AL INICIO" };
const int totalOpcionesGO = 2;

// ====== Mapas ======
// Pega AQUÍ tus mapas completos (nivel 1 y nivel 2) como DEFINICIONES:
int mapa[filas][columnas] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,2,2,2,2,0,0,2,2,0,0,1},
    {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,0,2,2,2,0,0,0,0,2,0,1},
    {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,2,0,2,2,0,0,2,2,0,2,1},
    {1,0,1,0,1,0,1,2,1,2,1,0,1,0,1},
    {1,2,0,2,0,0,0,0,0,2,0,0,0,2,1},
    {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,2,0,2,0,2,0,2,0,2,0,1},
    {1,0,1,2,1,2,1,2,1,0,1,0,1,0,1},
    {1,0,0,2,2,2,0,2,2,0,0,2,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

int mapaNivel2[filas][columnas] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,2,2,1,2,2,1,2,2,1,0,0,0,1},
    {1,0,1,2,1,2,1,1,1,2,1,0,1,2,1},
    {1,0,2,2,2,2,2,0,2,2,0,0,0,2,1},
    {1,1,1,2,1,1,1,1,1,1,1,2,1,1,1},
    {1,2,2,2,2,0,2,1,2,2,2,2,2,2,1},
    {1,2,1,1,1,0,1,1,1,2,1,1,1,2,1},
    {1,2,2,0,0,0,0,0,2,2,2,2,2,2,1},
    {1,1,1,2,1,1,1,1,1,1,1,2,1,1,1},
    {1,2,2,2,2,2,2,1,2,2,2,2,2,2,1},
    {1,0,1,2,1,2,1,1,1,2,1,2,1,2,1},
    {1,0,0,2,1,2,2,1,2,2,1,2,2,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

// ====== Helper ======
void volverAlInicio() {
    enPantallaInicio = true;
    opcionSeleccionada = 0;
    battleMode = false;
    nivelActual = 1;
}
bool enPantallaVictoriaFinal = false;


