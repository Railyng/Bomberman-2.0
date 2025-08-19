#pragma once

void dibujarPantallaInicio();
void dibujarFondoInicio();
void dibujarBloqueRompible(float x, float y);
void dibujarJugador(float x, float y, bool esJugador2 = false);
void dibujarPuerta(float x, float y);
void dibujarEnemigo(float x, float y);
void dibujarBloque(float x, float y);
void dibujarBomba(float x, float y);
void dibujarExplosion(int x, int y);
void dibujarMundo();
void dibujarNubes();
void dibujarPantallaFinNivel();
void dibujarPantallaGameOver();
void dibujarPantallaVictoriaFinal();
void dibujarTituloBombermanTXT();
void dibujarTituloBombermanTXT(float x, float y, float pixel);
void dibujarEdificioPixel(float x, float y, float w, float h,
                          int colsVent = 6, int filasVent = 18);

