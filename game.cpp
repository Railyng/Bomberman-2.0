#include <GL/freeglut.h>
#include "config.h"
#include "render.h"
#include "logic.h"
#include "enemy.h"
#include "game.h"
#include <vector>
#include <utility>
#include <cstdlib>
#include <cmath>
#include "audio.h"
#include <cstring>  // strcmp para helper de música

// === Ruta ÚNICA de tu MP3 ===
#ifndef MUSIC_PATH
#define MUSIC_PATH "menu.mp3"   // cámbiala por ruta absoluta si quieres
#endif

// === Helper de música: evita reinicios por frame ===
static bool gMusicStoppedOnGameOver = false;
static const char* gCurrentTrack = 0;
static void playMusicOnce(const char* path) {
    if (!path) return;
    if (!gCurrentTrack || std::strcmp(gCurrentTrack, path) != 0) {
        reproducirMusica(path);
        gCurrentTrack = path;
    }
}
static void stopMusicAll() {
    detenerMusica();
    gCurrentTrack = 0;
}

// === Enemigos (definiciones) ===
int enemigo1X = 1, enemigo1Y = 3;
int enemigo2X = 5, enemigo2Y = 5;
int enemigo3X = 9, enemigo3Y = 9;
int enemigo4X = 5, enemigo4Y = 11;
int enemigo5X = 7, enemigo5Y = 3;
int enemigo6X = 9, enemigo6Y = 9;
int enemigo7X = 11, enemigo7Y = 13;
int enemigo8X = 3, enemigo8Y = 5;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Pantalla de inicio
    if (enPantallaInicio) {
        dibujarPantallaInicio();
        // Inicia la música UNA sola vez
        playMusicOnce(MUSIC_PATH);
        return;
    }

    // Victoria final
    if (enPantallaVictoriaFinal) {
        // fondo: mundo congelado
        dibujarMundo();
        dibujarJugador(jugadorX, jugadorY);
        if (battleMode) dibujarJugador(jugador2X, jugador2Y, true);
        if (enemigo1X >= 0 && enemigo1Y >= 0) dibujarEnemigo(enemigo1X, enemigo1Y);
        if (enemigo2X >= 0 && enemigo2Y >= 0) dibujarEnemigo(enemigo2X, enemigo2Y);
        if (enemigo3X >= 0 && enemigo3Y >= 0) dibujarEnemigo(enemigo3X, enemigo3Y);

        dibujarPantallaVictoriaFinal();
        glutSwapBuffers();
        return;
    }

    //  Fin de Nivel (nivel 1) – overlay con el mundo de fondo
    if (enPantallaFinNivel) {
        if (nivelActual == 1) glClearColor(0.0f, 0.6f, 1.0f, 1.0f);
        else if (nivelActual == 2) glClearColor(0.6f, 0.2f, 0.0f, 1.0f);

        dibujarMundo();
        dibujarJugador(jugadorX, jugadorY);
        if (battleMode) dibujarJugador(jugador2X, jugador2Y, true);
        if (enemigo1X >= 0 && enemigo1Y >= 0) dibujarEnemigo(enemigo1X, enemigo1Y);
        if (enemigo2X >= 0 && enemigo2Y >= 0) dibujarEnemigo(enemigo2X, enemigo2Y);
        if (enemigo3X >= 0 && enemigo3Y >= 0) dibujarEnemigo(enemigo3X, enemigo3Y);

        dibujarPantallaFinNivel();
        glutSwapBuffers();
        return;
    }

    // Si el jugador entra por la puerta
    if (puertaVisible && mapa[filas - jugadorY - 1][jugadorX] == 0 &&
        jugadorX == puertaX && jugadorY == puertaY) {

        if (nivelActual == 1) {
            enPantallaFinNivel = true;
        } else {
            enPantallaVictoriaFinal = true;
        }
    }

    // Color de fondo según nivel
    if (nivelActual == 1) glClearColor(0.0f, 0.6f, 1.0f, 1.0f);
    else if (nivelActual == 2) glClearColor(0.6f, 0.2f, 0.0f, 1.0f);

    // Puerta del J2 (battle)
    if (battleMode && puertaVisible &&
        jugador2X == puertaX && jugador2Y == puertaY &&
        mapa[filas - jugador2Y - 1][jugador2X] == 0) {
        juegoGanado = true;
        juegoTerminado = true;
    }

    // Mundo
    dibujarMundo();

    // Entidades
    if (!juegoTerminado) {
        dibujarJugador(jugadorX, jugadorY);
        if (battleMode) dibujarJugador(jugador2X, jugador2Y, true);

        if (enemigo1X >= 0 && enemigo1Y >= 0) dibujarEnemigo(enemigo1X, enemigo1Y);
        if (enemigo2X >= 0 && enemigo2Y >= 0) dibujarEnemigo(enemigo2X, enemigo2Y);
        if (enemigo3X >= 0 && enemigo3Y >= 0) dibujarEnemigo(enemigo3X, enemigo3Y);
    }

    // --- Bomba del Jugador 1 ---
    if (bombaActiva) {
        int tiempoActual = glutGet(GLUT_ELAPSED_TIME);
        int tiempoPasado = tiempoActual - tiempoBomba;

        if (tiempoPasado < 2000) {
            dibujarBomba(bombaX, bombaY);
            bloquesDestruidos = false;
        } else if (tiempoPasado < 3000) {
            dibujarExplosion(bombaX, bombaY);

            if (!bloquesDestruidos) {
                sfxExplosion();
                destruirBloque(bombaX + 1, bombaY);
                destruirBloque(bombaX - 1, bombaY);
                destruirBloque(bombaX, bombaY + 1);
                destruirBloque(bombaX, bombaY - 1);

                // Matar jugador 2 (si battle mode)
                if (battleMode && (
                    (jugador2X == bombaX && jugador2Y == bombaY) ||
                    (jugador2X == bombaX + 1 && jugador2Y == bombaY) ||
                    (jugador2X == bombaX - 1 && jugador2Y == bombaY) ||
                    (jugador2X == bombaX && jugador2Y == bombaY + 1) ||
                    (jugador2X == bombaX && jugador2Y == bombaY - 1)
                )) {
                    juegoTerminado = true;
                }

                // Matar jugador 1 (con su propia bomba)
                if ((jugadorX == bombaX && jugadorY == bombaY) ||
                    (jugadorX == bombaX + 1 && jugadorY == bombaY) ||
                    (jugadorX == bombaX - 1 && jugadorY == bombaY) ||
                    (jugadorX == bombaX && jugadorY == bombaY + 1) ||
                    (jugadorX == bombaX && jugadorY == bombaY - 1)) {
                    juegoTerminado = true;
                }

                // Matar enemigos
                int* enemigosX[] = { &enemigo1X, &enemigo2X, &enemigo3X };
                int* enemigosY[] = { &enemigo1Y, &enemigo2Y, &enemigo3Y };
                for (int i = 0; i < 3; ++i) {
                    if ((*enemigosX[i] == bombaX && *enemigosY[i] == bombaY) ||
                        (*enemigosX[i] == bombaX + 1 && *enemigosY[i] == bombaY) ||
                        (*enemigosX[i] == bombaX - 1 && *enemigosY[i] == bombaY) ||
                        (*enemigosX[i] == bombaX && *enemigosY[i] == bombaY + 1) ||
                        (*enemigosX[i] == bombaX && *enemigosY[i] == bombaY - 1)) {
                        *enemigosX[i] = -1;
                        *enemigosY[i] = -1;
                    }
                }

                // Ganar en battle por matar al otro:
                if (battleMode && (
                    (jugador2X == bombaX && jugador2Y == bombaY) ||
                    (jugador2X == bombaX + 1 && jugador2Y == bombaY) ||
                    (jugador2X == bombaX - 1 && jugador2Y == bombaY) ||
                    (jugador2X == bombaX && jugador2Y == bombaY + 1) ||
                    (jugador2X == bombaX && jugador2Y == bombaY - 1)
                )) {
                    juegoTerminado = true;
                    jugadorGanador = 1; // Gana J1
                }

                bloquesDestruidos = true;
            }
        } else {
            bombaActiva = false; // fin del ciclo de la bomba
        }
    }

    // --- Bomba del Jugador 2 (Battle Mode) ---
    if (battleMode && bomba2Activa) {
        int tiempoActual = glutGet(GLUT_ELAPSED_TIME);
        int tiempoPasado = tiempoActual - tiempoBomba2;

        if (tiempoPasado < 2000) {
            dibujarBomba(bomba2X, bomba2Y);
            bloquesDestruidos2 = false;
        } else if (tiempoPasado < 3000) {
            dibujarExplosion(bomba2X, bomba2Y);

            if (!bloquesDestruidos2) {
                sfxExplosion();
                destruirBloque(bomba2X + 1, bomba2Y);
                destruirBloque(bomba2X - 1, bomba2Y);
                destruirBloque(bomba2X, bomba2Y + 1);
                destruirBloque(bomba2X, bomba2Y - 1);

                // Matar jugador 1
                if ((jugadorX == bomba2X && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X + 1 && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X - 1 && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X && jugadorY == bomba2Y + 1) ||
                    (jugadorX == bomba2X && jugadorY == bomba2Y - 1)) {
                    juegoTerminado = true;
                }

                // Matar jugador 2 con su propia bomba
                if ((jugador2X == bomba2X && jugador2Y == bomba2Y) ||
                    (jugador2X == bomba2X + 1 && jugador2Y == bomba2Y) ||
                    (jugador2X == bomba2X - 1 && jugador2Y == bomba2Y) ||
                    (jugador2X == bomba2X && jugador2Y == bomba2Y + 1) ||
                    (jugador2X == bomba2X && jugador2Y == bomba2Y - 1)) {
                    juegoTerminado = true;
                }

                // Matar enemigos
                int* enemigosX[] = { &enemigo1X, &enemigo2X, &enemigo3X };
                int* enemigosY[] = { &enemigo1Y, &enemigo2Y, &enemigo3Y };
                for (int i = 0; i < 3; ++i) {
                    if ((*enemigosX[i] == bomba2X && *enemigosY[i] == bomba2Y) ||
                        (*enemigosX[i] == bomba2X + 1 && *enemigosY[i] == bomba2Y) ||
                        (*enemigosX[i] == bomba2X - 1 && *enemigosY[i] == bomba2Y) ||
                        (*enemigosX[i] == bomba2X && *enemigosY[i] == bomba2Y + 1) ||
                        (*enemigosX[i] == bomba2X && *enemigosY[i] == bomba2Y - 1)) {
                        *enemigosX[i] = -1;
                        *enemigosY[i] = -1;
                    }
                }

                // Si mata al J1, gana J2
                if ((jugadorX == bomba2X && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X + 1 && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X - 1 && jugadorY == bomba2Y) ||
                    (jugadorX == bomba2X && jugadorY == bomba2Y + 1) ||
                    (jugadorX == bomba2X && jugadorY == bomba2Y - 1)) {
                    juegoTerminado = true;
                    jugadorGanador = 2;
                }

                bloquesDestruidos2 = true;
            }
        } else {
            bomba2Activa = false;
        }
    }

    // Pantalla Game Over 
	if (juegoTerminado && !juegoGanado) {
	    enPantallaGameOver = true;
	
	    // Detener música SOLO una vez cuando pierdes
	    if (!gMusicStoppedOnGameOver) {
	        detenerMusica();
	        gMusicStoppedOnGameOver = true;
	    }
	
	    dibujarPantallaGameOver();
	    glutSwapBuffers();
	    return;
	}


    // Mensajes de estado
    if (juegoTerminado && !juegoGanado) {
        const char* mensaje;
        if (battleMode && jugadorGanador == 1)
            mensaje = "¡JUGADOR 1 HA GANADO - Presiona R para reiniciar!";
        else if (battleMode && jugadorGanador == 2)
            mensaje = "¡JUGADOR 2 HA GANADO - Presiona R para reiniciar!";
        else
            mensaje = "GAME OVER – Presione R para reiniciar";

        glColor3f(0.0f, 0.0f, 0.0f);
        glRasterPos2f(columnas / 2.0f - 3.5f, filas / 2.0f);
        for (const char* c = mensaje; *c != '\0'; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    if (juegoGanado) {
        const char* mensaje = "¡GANASTE! Presiona R para reiniciar";
        glColor3f(0.0f, 1.0f, 0.0f);
        glRasterPos2f(columnas / 2.0f - 3.5f, filas / 2.0f - 1.0f);
        for (const char* c = mensaje; *c != '\0'; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Swap buffers
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, columnas, 0, filas);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Devuelve la distancia Manhattan
static int distM(int x1,int y1,int x2,int y2){ return std::abs(x1-x2)+std::abs(y1-y2); }

// Elige 3 celdas libres (mapa==0) del nivel actual, bien separadas
static void colocarEnemigosSeparadosNivel2() {
    std::vector< std::pair<int,int> > libres;

    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            if (mapa[i][j] == 0) {
                int x = j;
                int y = filas - i - 1;
                if (distM(x,y, 1,1) >= 4) libres.push_back(std::make_pair(x,y));
            }
        }
    }
    if (libres.size() < 3) {
        enemigo1X = 3; enemigo1Y = 9;
        enemigo2X = 11; enemigo2Y = 7;
        enemigo3X = 7; enemigo3Y = 3;
        return;
    }

    int idx1 = 0; int best1 = -1;
    for (size_t i = 0; i < libres.size(); ++i) {
        int d = distM(libres[i].first, libres[i].second, 1, 1);
        if (d > best1) { best1 = d; idx1 = (int)i; }
    }
    std::pair<int,int> p1 = libres[idx1];

    int idx2 = 0; int best2 = -1;
    for (size_t i = 0; i < libres.size(); ++i) {
        int d = distM(libres[i].first, libres[i].second, p1.first, p1.second)
              + distM(libres[i].first, libres[i].second, 1, 1);
        if (d > best2) { best2 = d; idx2 = (int)i; }
    }
    std::pair<int,int> p2 = libres[idx2];

    int idx3 = 0; int best3 = -1;
    for (size_t i = 0; i < libres.size(); ++i) {
        int d1 = distM(libres[i].first, libres[i].second, p1.first, p1.second);
        int d2 = distM(libres[i].first, libres[i].second, p2.first, p2.second);
        int m = (d1 < d2 ? d1 : d2);
        if (m > best3) { best3 = m; idx3 = (int)i; }
    }
    std::pair<int,int> p3 = libres[idx3];

    enemigo1X = p1.first; enemigo1Y = p1.second;
    enemigo2X = p2.first; enemigo2Y = p2.second;
    enemigo3X = p3.first; enemigo3Y = p3.second;
}

void cargarNivel2() {
    nivelActual = 2;

    for (int i = 0; i < filas; ++i)
        for (int j = 0; j < columnas; ++j)
            mapa[i][j] = mapaNivel2[i][j];

    jugadorX = 1; jugadorY = 1;
    jugador2X = 13; jugador2Y = 11;

    colocarEnemigosSeparadosNivel2();

    puertaVisible = false;
    colocarPuertaAleatoria();  

    bombaActiva = false; bomba2Activa = false;
    juegoGanado = false; juegoTerminado = false;
}

void keyboard(unsigned char key, int x, int y) {
    // ===== Menú de INICIO =====
    if (enPantallaInicio) {
        if (key == 'w' || key == 'W') {
            opcionSeleccionada = (opcionSeleccionada + totalOpciones - 1) % totalOpciones;
        } else if (key == 's' || key == 'S') {
            opcionSeleccionada = (opcionSeleccionada + 1) % totalOpciones;
        } else if (key == 13 || key == ' ') {          // ENTER o ESPACIO
            enPantallaInicio = false;
            battleMode = (opcionSeleccionada == 1);

            // Seguimos con la misma música (no paramos ni cambiamos)
            // stopMusicAll();              // <- NO lo usamos
            // playMusicOnce(MUSIC_PATH);   // <- ya está sonando

            glutPostRedisplay();
        }
        return;
    }

    // ===== Pantalla de VICTORIA FINAL =====
    if (enPantallaVictoriaFinal) {
        if (key == 13 || key == ' ') {                // ENTER o ESPACIO
            // Volver al menú principal manteniendo la misma música
            volverAlInicio();
        }
        glutPostRedisplay();
        return;
    }

    // ===== Pantalla FIN DE NIVEL (del nivel 1 al 2) =====
    if (enPantallaFinNivel) {
        if (key == 'w' || key == 'W') {
            opcionFinSeleccionada = (opcionFinSeleccionada + totalOpcionesFin - 1) % totalOpcionesFin;
        } else if (key == 's' || key == 'S') {
            opcionFinSeleccionada = (opcionFinSeleccionada + 1) % totalOpcionesFin;
        } else if (key == 13 || key == ' ') {
            if (opcionFinSeleccionada == 0) {         // CONTINUAR -> cargar nivel 2
                enPantallaFinNivel = false;
                cargarNivel2();
            } else if (opcionFinSeleccionada == 1) {  // REPETIR NIVEL
                enPantallaFinNivel = false;
                reiniciarNivelActual();
            } else {                                   // VOLVER AL INICIO
                enPantallaFinNivel = false;
                reiniciarJuego();
                volverAlInicio();
            }
        }
        glutPostRedisplay();
        return;
    }

    // ===== Pantalla GAME OVER =====
    if (enPantallaGameOver) {
        if (key == 'w' || key == 'W') {
            opcionGOSeleccionada = (opcionGOSeleccionada + totalOpcionesGO - 1) % totalOpcionesGO;
        } else if (key == 's' || key == 'S') {
            opcionGOSeleccionada = (opcionGOSeleccionada + 1) % totalOpcionesGO;
        } else if (key == 13 || key == ' ') {
		    if (opcionGOSeleccionada == 0) {          // REINTENTAR (mismo nivel)
		        enPantallaGameOver = false;
		        reiniciarNivelActual();
		        gMusicStoppedOnGameOver = false;
		        reproducirMusica(MUSIC_PATH);         // vuelve a sonar
		    } else {                                   // VOLVER AL INICIO
		        enPantallaGameOver = false;
		        reiniciarJuego();                      // deja el nivel 1 listo
		        gMusicStoppedOnGameOver = false;
		        reproducirMusica(MUSIC_PATH);         // vuelve a sonar
		        volverAlInicio();
		    }
		}

        glutPostRedisplay();
        return;
    }

    // ===== Controles de juego normales =====
    if (!juegoTerminado && !juegoGanado) {
        switch (key) {
            case 'w': case 'W':
                if (esLibre(jugadorX, jugadorY + 1)) jugadorY++;
                break;

            case 's': case 'S':
                if (esLibre(jugadorX, jugadorY - 1)) jugadorY--;
                break;

            case 'a': case 'A':
                if (esLibre(jugadorX - 1, jugadorY)) jugadorX--;
                break;

            case 'd': case 'D':
                if (esLibre(jugadorX + 1, jugadorY)) jugadorX++;
                break;

            case ' ':   // Bomba J1
                if (!bombaActiva) {
                    bombaX = jugadorX;
                    bombaY = jugadorY;
                    tiempoBomba = glutGet(GLUT_ELAPSED_TIME);
                    bombaActiva = true;
                    sfxPlaceBomb();
                }
                break;

            case 'p': case 'P':   // Bomba J2 (solo battle)
                if (battleMode && !bomba2Activa) {
                    bomba2X = jugador2X;
                    bomba2Y = jugador2Y;
                    tiempoBomba2 = glutGet(GLUT_ELAPSED_TIME);
                    bomba2Activa = true;
                    sfxPlaceBomb();
                }
                break;

            default:
                break;
        }
    }

    glutPostRedisplay();
}

void teclasEspeciales(int key, int x, int y) {
    keyboard(key, x, y);
    glutPostRedisplay();
}

void teclaEspecial(int key, int x, int y) {
    if (enPantallaInicio || enPantallaFinNivel || enPantallaGameOver || enPantallaVictoriaFinal) return;

    switch (key) {
        case GLUT_KEY_UP:
            if (battleMode && esLibre(jugador2X, jugador2Y + 1)) jugador2Y++;
            break;
        case GLUT_KEY_DOWN:
            if (battleMode && esLibre(jugador2X, jugador2Y - 1)) jugador2Y--;
            break;
        case GLUT_KEY_LEFT:
            if (battleMode && esLibre(jugador2X - 1, jugador2Y)) jugador2X--;
            break;
        case GLUT_KEY_RIGHT:
            if (battleMode && esLibre(jugador2X + 1, jugador2Y)) jugador2X++;
            break;
    }

    glutPostRedisplay();
}

void reiniciarNivelActual() {
    enPantallaGameOver = false;
    enPantallaFinNivel = false;
    enPantallaVictoriaFinal = false;
    juegoTerminado = false;
    juegoGanado = false;

    if (nivelActual == 2) {
        cargarNivel2();
    } else {
        reiniciarJuego(); // vuelve a nivel 1
    }
     gMusicStoppedOnGameOver = false;
    reproducirMusica(MUSIC_PATH);
}

void temporizador(int valor) {
    if (!enPantallaFinNivel && !enPantallaInicio && !enPantallaGameOver &&
        !enPantallaVictoriaFinal && !juegoTerminado && !juegoGanado) {
        actualizarMovimientoEnemigos();

        if ((jugadorX == enemigo1X && jugadorY == enemigo1Y) ||
            (jugadorX == enemigo2X && jugadorY == enemigo2Y) ||
            (jugadorX == enemigo3X && jugadorY == enemigo3Y)) {
            juegoTerminado = true;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, temporizador, 0);
}

void reiniciarJuego() {
    // Volver explícitamente al nivel 1
    nivelActual = 1;

    // Cargar mapa nivel 1
    int mapaInicial[filas][columnas] = {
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
    for (int i = 0; i < filas; ++i)
        for (int j = 0; j < columnas; ++j)
            mapa[i][j] = mapaInicial[i][j];

    // Ahora sí: colocar la puerta sobre el mapa ya cargado
    puertaVisible = false;
    colocarPuertaAleatoria();

    // Reset de jugadores/bombas/flags
    jugadorX = 1; jugadorY = 1;
    jugador2X = 13; jugador2Y = 11;
    bombaActiva = false; bomba2Activa = false;
    bloquesDestruidos = false; bloquesDestruidos2 = false;
    juegoTerminado = false; juegoGanado = false;
    jugadorGanador = 0;

    // Enemigos nivel 1
    enemigo1X = 1;  enemigo1Y = 3;
    enemigo2X = 11; enemigo2Y = 7;
    enemigo3X = 9;  enemigo3Y = 9;
    dir1 = dir2 = dir3 = 1;
    ultimoMovimientoEnemigo1 = ultimoMovimientoEnemigo2 = ultimoMovimientoEnemigo3 = 0;
     gMusicStoppedOnGameOver = false;
    reproducirMusica(MUSIC_PATH);
}

