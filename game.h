#pragma once

void display();
void reshape(int w, int h);
void keyboard(unsigned char key, int x, int y);
void temporizador(int valor);
void reiniciarJuego();
void reiniciarNivelActual();
void teclaEspecial(int key, int x, int y);
extern int enemigo1X, enemigo1Y;
extern int enemigo2X, enemigo2Y;
extern int enemigo3X, enemigo3Y;
extern int enemigo4X, enemigo4Y;
extern int enemigo5X, enemigo5Y;
extern int enemigo6X, enemigo6Y;
extern int enemigo7X, enemigo7Y;
extern int enemigo8X, enemigo8Y;
void volverAlInicio();

