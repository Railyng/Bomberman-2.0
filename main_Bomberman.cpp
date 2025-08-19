#include <GL/freeglut.h>
#include <cmath>
#include <cstring>


// Variables globales
const int filas = 13;
const int columnas = 15;
bool bombaActiva = false;
int bombaX, bombaY;
int tiempoBomba;
bool bloquesDestruidos = false;
bool juegoTerminado = false;
bool juegoGanado = false;

int jugadorX = 1, jugadorY = 1;

int enemigo1X = 1, enemigo1Y = 3;
int enemigo2X = 5, enemigo2Y = 5;
int enemigo3X = 9, enemigo3Y = 9;
int dir1 = 1, dir2 = 1, dir3 = 1;
int ultimoMovimientoEnemigo1 = 0;
int ultimoMovimientoEnemigo2 = 0;
int ultimoMovimientoEnemigo3 = 0;
const int intervaloMovimiento = 1000;

// Variables globales para la implementacion de la pantalla de inicio
bool enPantallaInicio = true;
int opcionSeleccionada = 0;
const char* opcionesMenu[] = { "NORMAL GAME", "BATTLE MODE" };
const int totalOpciones = 2;


int mapa[filas][columnas] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,2,2,2,2,0,0,2,2,2,0,1},
    {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,0,2,2,2,0,0,0,0,2,2,1},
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

void dibujarPantallaInicio() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Título grande
    const char* titulo = "SUPER BOMBERMAN";
    glColor3f(1.0f, 0.6f, 0.0f);
    glRasterPos2f(3.0f, 10.0f); // Posición central superior
    for (const char* c = titulo; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Opciones del menú
    for (int i = 0; i < totalOpciones; i++) {
        glColor3f(i == opcionSeleccionada ? 1.0f : 1.0f, 1.0f, i == opcionSeleccionada ? 0.0f : 1.0f); // Amarillo si seleccionado
        glRasterPos2f(5.0f, 7.0f - i * 1.5f);
        for (const char* c = opcionesMenu[i]; *c != '\0'; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }
    }

    glutSwapBuffers();
}


bool quedanBloques() {
    for (int i = 0; i < filas; i++)
        for (int j = 0; j < columnas; j++)
            if (mapa[i][j] == 2) return true;
    return false;
}

bool esSolido(int x, int y) {
    if (x < 0 || x >= columnas || y < 0 || y >= filas)
        return true;
    return mapa[filas - y - 1][x] == 1;
}

bool esLibre(int x, int y) {
    if (bombaActiva && x == bombaX && y == bombaY)
        return false;
    return mapa[filas - y - 1][x] == 0;
}

void destruirBloque(int x, int y) {
    if (x >= 0 && x < columnas && y >= 0 && y < filas) {
        if (mapa[filas - y - 1][x] == 2)
            mapa[filas - y - 1][x] = 0;
    }
}

void dibujarBloque(float x, float y) {
    glBegin(GL_QUADS);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(x, y);
    glVertex2f(x + 1, y);
    glVertex2f(x + 1, y + 1);
    glVertex2f(x, y + 1);
    glEnd();
}

void dibujarBomba(float x, float y) {
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 30; i++) {
        float angle = i * 2.0f * 3.1416f / 30;
        float dx = 0.3f * cos(angle);
        float dy = 0.3f * sin(angle);
        glVertex2f(x + 0.5f + dx, y + 0.5f + dy);
    }
    glEnd();
}


void dibujarJugador(float x, float y) {
    float cx = x + 0.5f;
    float cy = y + 0.5f;

    // Cabeza (blanca)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float angle = i * 2.0f * 3.1416f / 20;
        float dx = 0.25f * cos(angle);
        float dy = 0.25f * sin(angle);
        glVertex2f(cx + dx, cy + 0.25f + dy);
    }
    glEnd();

    // Cuerpo (azul)
    glColor3f(0.0f, 0.3f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy + 0.15f);
    glVertex2f(cx - 0.2f, cy + 0.15f);
    glEnd();

    // Manos (rosadas)
    glColor3f(1.0f, 0.5f, 0.7f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx - 0.25f + 0.05f * cos(a), cy + 0.05f * sin(a));
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.25f + 0.05f * cos(a), cy + 0.05f * sin(a));
    }
    glEnd();

    // Pies (rosados)
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx - 0.1f + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.1f + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
    }
    glEnd();

    // Antena (línea y esfera rosa)
    glColor3f(1.0f, 0.0f, 0.6f);
    glBegin(GL_LINES);
    glVertex2f(cx, cy + 0.5f);
    glVertex2f(cx, cy + 0.3f);
    glEnd();
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.05f * cos(a), cy + 0.5f + 0.05f * sin(a));
    }
    glEnd();
    
    void dibujarEnemigo(float x, float y);

    if (enemigo1X >= 0 && enemigo1Y >= 0)
	    dibujarEnemigo(enemigo1X, enemigo1Y);
	if (enemigo2X >= 0 && enemigo2Y >= 0)
	    dibujarEnemigo(enemigo2X, enemigo2Y);
	if (enemigo3X >= 0 && enemigo3Y >= 0)
	    dibujarEnemigo(enemigo3X, enemigo3Y);


}

void dibujarEnemigo(float x, float y) {
    float cx = x + 0.5f;
    float cy = y + 0.5f;

    // Cabeza (roja clara)
    glColor3f(1.0f, 0.6f, 0.6f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float angle = i * 2.0f * 3.1416f / 20;
        float dx = 0.25f * cos(angle);
        float dy = 0.25f * sin(angle);
        glVertex2f(cx + dx, cy + 0.25f + dy);
    }
    glEnd();

    // Cuerpo (rojo oscuro)
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy + 0.15f);
    glVertex2f(cx - 0.2f, cy + 0.15f);
    glEnd();

    // Manos
    glColor3f(1.0f, 0.4f, 0.4f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx - 0.25f + 0.05f * cos(a), cy + 0.05f * sin(a));
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.25f + 0.05f * cos(a), cy + 0.05f * sin(a));
    }
    glEnd();

    // Pies
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx - 0.1f + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float a = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.1f + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
    }
    glEnd();

}

void dibujarExplosion(int x, int y) {
    glColor3f(1.0f, 0.5f, 0.0f); // Naranja fuego

    glBegin(GL_QUADS); // Centro
    glVertex2f(x, y);
    glVertex2f(x + 1, y);
    glVertex2f(x + 1, y + 1);
    glVertex2f(x, y + 1);
    glEnd();

    if (!esSolido(x + 1, y)) { // Derecha
        glBegin(GL_QUADS);
        glVertex2f(x + 1, y);
        glVertex2f(x + 2, y);
        glVertex2f(x + 2, y + 1);
        glVertex2f(x + 1, y + 1);
        glEnd();
    }

    if (!esSolido(x - 1, y)) { // Izquierda
        glBegin(GL_QUADS);
        glVertex2f(x - 1, y);
        glVertex2f(x, y);
        glVertex2f(x, y + 1);
        glVertex2f(x - 1, y + 1);
        glEnd();
    }

    if (!esSolido(x, y + 1)) { // Arriba
        glBegin(GL_QUADS);
        glVertex2f(x, y + 1);
        glVertex2f(x + 1, y + 1);
        glVertex2f(x + 1, y + 2);
        glVertex2f(x, y + 2);
        glEnd();
    }

    if (!esSolido(x, y - 1)) { // Abajo
        glBegin(GL_QUADS);
        glVertex2f(x, y - 1);
        glVertex2f(x + 1, y - 1);
        glVertex2f(x + 1, y);
        glVertex2f(x, y);
        glEnd();
    }
}
void dibujarMundo() {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (mapa[i][j] == 1) {
                dibujarBloque(j, filas - i - 1);
            } else if (mapa[i][j] == 2) {
                glColor3f(0.6f, 0.4f, 0.2f);
                glBegin(GL_QUADS);
                glVertex2f(j, filas - i - 1);
                glVertex2f(j + 1, filas - i - 1);
                glVertex2f(j + 1, filas - i);
                glVertex2f(j, filas - i);
                glEnd();
            }
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    dibujarMundo();
    
	if (enPantallaInicio) {
    dibujarPantallaInicio();
    return;
}

if (!juegoTerminado) {
    dibujarJugador(jugadorX, jugadorY);
}


    if (bombaActiva) {
        int tiempoActual = glutGet(GLUT_ELAPSED_TIME);
        int tiempoPasado = tiempoActual - tiempoBomba;

        if (tiempoPasado < 2000) {
            dibujarBomba(bombaX, bombaY);
            bloquesDestruidos = false;
        } 
        else if (tiempoPasado < 3000) {
            dibujarExplosion(bombaX, bombaY);
            if (!bloquesDestruidos) {
                if (mapa[filas - bombaY - 1][bombaX + 1] != 1) destruirBloque(bombaX + 1, bombaY);
                if (mapa[filas - bombaY - 1][bombaX - 1] != 1) destruirBloque(bombaX - 1, bombaY);
                if (mapa[filas - (bombaY + 1) - 1][bombaX] != 1) destruirBloque(bombaX, bombaY + 1);
                if (mapa[filas - (bombaY - 1) - 1][bombaX] != 1) destruirBloque(bombaX, bombaY - 1);
                bloquesDestruidos = true;

                // Jugador en explosión
                if ((jugadorX == bombaX && jugadorY == bombaY) ||
                    (jugadorX == bombaX + 1 && jugadorY == bombaY) ||
                    (jugadorX == bombaX - 1 && jugadorY == bombaY) ||
                    (jugadorX == bombaX && jugadorY == bombaY + 1) ||
                    (jugadorX == bombaX && jugadorY == bombaY - 1)) {
                    juegoTerminado = true;
                }

                // Enemigos en explosión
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

                if (!quedanBloques()) {
                    juegoGanado = true;
                    bombaActiva = false;
                }
            }
        } else {
            bombaActiva = false;
        }
    }

    // Colisión directa jugador-enemigo
    if ((jugadorX == enemigo1X && jugadorY == enemigo1Y) ||
        (jugadorX == enemigo2X && jugadorY == enemigo2Y) ||
        (jugadorX == enemigo3X && jugadorY == enemigo3Y)) {
        juegoTerminado = true;
    }

    if (juegoTerminado) {
        const char* mensaje = "GAME OVER - Presione R para reiniciar";
        int longitud = strlen(mensaje);
        float anchoCaracter = 0.15f;
        float x = (columnas / 2.0f) - (longitud * anchoCaracter / 2.0f);
        float y = filas / 2.0f;
        glColor3f(0.0f, 0.0f, 0.0f);
        glRasterPos2f(x, y);
        for (const char* c = mensaje; *c != '\0'; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }
    }

    if (juegoGanado) {
        const char* mensaje = "¡GANASTE! Presiona R para reiniciar";
        int longitud = strlen(mensaje);
        float anchoCaracter = 0.15f;
        float x = (columnas / 2.0f) - (longitud * anchoCaracter / 2.0f);
        float y = filas / 2.0f - 1.0f;
        glColor3f(0.0f, 1.0f, 0.0f);
        glRasterPos2f(x, y);
        for (const char* c = mensaje; *c != '\0'; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }
    }

    glutSwapBuffers();
}

void temporizador(int valor) {
    int tiempoActual = glutGet(GLUT_ELAPSED_TIME);

    // Enemigo 1 – Horizontal
    if (tiempoActual - ultimoMovimientoEnemigo1 >= intervaloMovimiento) {
        int siguienteX = enemigo1X + dir1;
        if (mapa[filas - enemigo1Y - 1][siguienteX] == 0 &&
            (!bombaActiva || (siguienteX != bombaX || enemigo1Y != bombaY))) {
            enemigo1X = siguienteX;
        } else {
            dir1 = -dir1;
        }
        ultimoMovimientoEnemigo1 = tiempoActual;
    }

    // Enemigo 2 – Vertical
    if (tiempoActual - ultimoMovimientoEnemigo2 >= intervaloMovimiento) {
        int siguienteY = enemigo2Y + dir2;
        if (mapa[filas - siguienteY - 1][enemigo2X] == 0 &&
            (!bombaActiva || (enemigo2X != bombaX || siguienteY != bombaY))) {
            enemigo2Y = siguienteY;
        } else {
            dir2 = -dir2;
        }
        ultimoMovimientoEnemigo2 = tiempoActual;
    }

    // Enemigo 3 – Horizontal
    if (tiempoActual - ultimoMovimientoEnemigo3 >= intervaloMovimiento) {
        int siguienteX = enemigo3X + dir3;
        if (mapa[filas - enemigo3Y - 1][siguienteX] == 0 &&
            (!bombaActiva || (siguienteX != bombaX || enemigo3Y != bombaY))) {
            enemigo3X = siguienteX;
        } else {
            dir3 = -dir3;
        }
        ultimoMovimientoEnemigo3 = tiempoActual;
    }

    // Colisión jugador-enemigo
    if ((jugadorX == enemigo1X && jugadorY == enemigo1Y) ||
        (jugadorX == enemigo2X && jugadorY == enemigo2Y) ||
        (jugadorX == enemigo3X && jugadorY == enemigo3Y)) {
        juegoTerminado = true;
    }

    glutPostRedisplay();
    glutTimerFunc(16, temporizador, 0);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, columnas, 0, filas);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y) {
    
    if (enPantallaInicio) {
    if (key == 'w' || key == 'W') {
        opcionSeleccionada = (opcionSeleccionada + totalOpciones - 1) % totalOpciones; // Arriba
    } else if (key == 's' || key == 'S') {
        opcionSeleccionada = (opcionSeleccionada + 1) % totalOpciones; // Abajo
    } else if (key == 13 || key == ' ') { // Enter o espacio
        if (opcionSeleccionada == 0) {
            enPantallaInicio = false; // Iniciar juego
        } else if (opcionSeleccionada == 1) {
            // Battle Mode: podrías mostrar otro mensaje o cambiar estado
            // Por ahora, también puede empezar el juego normal
            enPantallaInicio = false;
        }
    }
    glutPostRedisplay();
    return;
}

	
	if (juegoTerminado || juegoGanado) {
        if (key == 'r' || key == 'R') {
            jugadorX = 1;
            jugadorY = 1;
            bombaActiva = false;
            juegoTerminado = false;
            juegoGanado = false;

            // Reiniciar mapa
            int mapaInicial[filas][columnas] = {
                {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
                {1,0,0,0,2,2,2,2,0,0,2,2,2,0,1},
                {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
                {1,0,0,0,0,2,2,2,0,0,0,0,2,2,1},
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

            for (int i = 0; i < filas; i++)
                for (int j = 0; j < columnas; j++)
                    mapa[i][j] = mapaInicial[i][j];

            enemigo1X = 1; enemigo1Y = 3;
            enemigo2X = 11; enemigo2Y = 7;
            enemigo3X = 9; enemigo3Y = 9;
        }
    } else {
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
            case ' ':
                if (!bombaActiva) {
                    bombaX = jugadorX;
                    bombaY = jugadorY;
                    tiempoBomba = glutGet(GLUT_ELAPSED_TIME);
                    bombaActiva = true;
                }
                break;
        }
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 900);
    glutCreateWindow("Bomberman");

    glutIgnoreKeyRepeat(1); // ? Esto evita movimiento continuo al mantener la tecla

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, temporizador, 0);

    glClearColor(0.0f, 0.6f, 0.0f, 1.0f);
    glutMainLoop();
    return 0;
}


