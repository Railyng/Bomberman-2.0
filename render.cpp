#include <GL/freeglut.h>
#include <cmath>
#include "config.h"
#include "render.h"
#include "logic.h"

void dibujarFondoInicio() {
    // Cielo (degradado)
    glBegin(GL_QUADS);
    glColor3f(0.40f, 0.70f, 1.00f); glVertex2f(0,0);
    glVertex2f(columnas,0);
    glColor3f(0.20f, 0.40f, 0.80f); glVertex2f(columnas,filas);
    glVertex2f(0,filas);
    glEnd();

    // --- Rascacielos estilo pixel (coordenadas en tu sistema 0..columnas, 0..filas)
    // fila de fondo
    dibujarEdificioPixel( 0.8f, 0.0f, 2.2f, 4.2f, 9, 12);
	dibujarEdificioPixel( 3.3f, 0.0f, 1.9f, 3.8f, 8, 11);
	dibujarEdificioPixel( 5.6f, 0.0f, 2.4f, 4.6f, 10, 13);
	dibujarEdificioPixel( 8.4f, 0.0f, 2.1f, 4.0f, 9, 12);
	dibujarEdificioPixel(10.9f, 0.0f, 2.3f, 4.4f, 9, 13);
	dibujarEdificioPixel(13.4f, 0.0f, 1.8f, 3.6f, 8, 10);
}


void dibujarNubes() {
    const float yBase = 11.2f; // altura general de las nubes

    for (int i = 0; i < 4; i++) {
        float cx = 3.0f + i * 3.5f;          // posición horizontal base
        float cy = yBase + (i % 2) * 0.6f;   // posición vertical base
        float radioBase = 0.9f;

        glColor3f(1.0f, 1.0f, 1.0f);

        // Dibuja 3-4 "grumos" por nube
        for (int g = 0; g < 4; g++) {
            float offsetX = (g - 1.5f) * 0.7f;      // separa grumos
            float offsetY = ((g % 2) - 0.5f) * 0.3f; // altura variable
            float radio   = radioBase * (0.85f + 0.15f * (g % 2)); // tamaño variable

            glBegin(GL_POLYGON);
            for (int j = 0; j < 30; j++) {
                float angle = j * 2.0f * 3.1416f / 30.0f;
                glVertex2f(
                    cx + offsetX + radio * cos(angle),
                    cy + offsetY + (radio * 0.5f) * sin(angle)
                );
            }
            glEnd();
        }
    }
}

// --- Helpers simples de color ---
static inline void setRGB(float r,float g,float b){ glColor3f(r,g,b); }

// Dibuja un rectángulo
static inline void rect(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x    , y    );
    glVertex2f(x + w, y    );
    glVertex2f(x + w, y + h);
    glVertex2f(x    , y + h);
    glEnd();
}

// Rascacielos estilo pixel: marco gris, costado oscuro, grilla de ventanas azules
void dibujarEdificioPixel(float x, float y, float w, float h,
                          int colsVent, int filasVent) {
    // Seguridad
    if (w <= 0 || h <= 0 || colsVent < 1 || filasVent < 1) return;

    // Grosor de marco y ancho de “costado” 3D
    const float marco   = w * 0.08f;            // 8% del ancho
    const float costado = w * 0.12f;            // banda derecha

    // --- Cuerpo principal (frente) ---
    setRGB(0.80f, 0.82f, 0.86f);                 // gris claro
    rect(x, y, w, h);

    // --- Costado derecho (sombra) ---
    setRGB(0.62f, 0.64f, 0.68f);                 // gris más oscuro
    rect(x + w - costado, y, costado, h);

    // --- Interior del frente (área de ventanas) ---
    const float ix = x + marco;
    const float iy = y + marco;
    const float iw = w - costado - 2*marco;
    const float ih = h - 2*marco;

    // Fondo interior (un azul más oscuro para el “hueco”)
    setRGB(0.10f, 0.30f, 0.65f);
    rect(ix, iy, iw, ih);

    // --- Grilla de ventanas (azules) ---
    const float padX = iw * 0.06f;               // margen interior
    const float padY = ih * 0.06f;
    const float areaW = iw - 2*padX;
    const float areaH = ih - 2*padY;

    const float sepX = areaW * 0.05f;            // separaciones entre ventanas
    const float sepY = areaH * 0.04f;

    const float ventW = (areaW - (colsVent-1)*sepX) / colsVent;
    const float ventH = (areaH - (filasVent-1)*sepY) / filasVent;

    // Vidrios (azul brillante)
    for(int r=0; r<filasVent; ++r){
        for(int c=0; c<colsVent; ++c){
            float vx = ix + padX + c*(ventW + sepX);
            float vy = iy + padY + r*(ventH + sepY);
            setRGB(0.20f, 0.55f, 0.95f);
            rect(vx, vy, ventW, ventH);

            // brillo superior (franja fina)
            setRGB(0.65f, 0.85f, 1.0f);
            rect(vx, vy + ventH*0.70f, ventW, ventH*0.12f);
        }
    }

    // --- Montantes verticales del marco (columnas grises) ---
    setRGB(0.88f, 0.90f, 0.94f);
    const int columnasMarco = colsVent + 1;
    const float montW = ventW * 0.28f;          // ancho de montante
    for(int i=0;i<=columnasMarco;i++){
        float mx = ix + padX + i*(ventW + sepX) - montW*0.5f;
        rect(mx, iy, montW, ih);
    }

    // --- Cornisa superior / base (líneas) ---
    glLineWidth(2.0f);
    setRGB(0.95f, 0.96f, 0.98f);
    glBegin(GL_LINE_STRIP);
        glVertex2f(x, y+h); glVertex2f(x+w, y+h);
        glVertex2f(x+w, y); glVertex2f(x, y); glVertex2f(x, y+h);
    glEnd();

    // --- Listones en el costado (detalle vertical) ---
    const int listones = 8;
    const float paso = h / (float)listones;
    setRGB(0.54f, 0.56f, 0.60f);
    for(int i=1;i<listones;i++){
        rect(x + w - costado*0.55f, y + i*paso - 0.03f*h, costado*0.35f, 0.015f*h);
    }
}

void dibujarPantallaInicio() {
    glClear(GL_COLOR_BUFFER_BIT);

    dibujarFondoInicio();      // cielo + edificios (fondo)
    dibujarNubes();            // nubes detrás del título

    // === Título TXT encima de todo ===
    dibujarTituloBombermanTXT();

	const float yMenuTop = 7.5f;     // subido bastante
	const float gap      = 1.3f;
	
	for (int i = 0; i < totalOpciones; i++) {
	    const char* texto = opcionesMenu[i];
	    float ancho = strlen(texto) * 0.15f;
	    float x = (columnas / 2.0f) - (ancho / 2.0f);
	    float y = yMenuTop - i * gap;
	
	    if (i == opcionSeleccionada) {
	        glColor3f(1.0f, 1.0f, 0.0f);
	        glRasterPos2f(x - 1.2f, y);
	        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, '>');
	    } else {
	        glColor3f(1.0f, 1.0f, 1.0f);
	    }
	
	    glRasterPos2f(x, y);
	    for (const char* c = texto; *c; ++c)
	        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
	}

    glutSwapBuffers();
}
// === Helpers ===
static inline void R(float r,float g,float b){ glColor3f(r,g,b); }
static inline void Q(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x,y); glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();
}
static inline void punto(float cx,float cy,float s){
    Q(cx - s*0.5f, cy - s*0.5f, s, s);
}

// Baldosa base (siempre se dibuja en todo el mapa)
static void dibujarBaldosaVerde(float x, float y){
    // base
    R(0.27f,0.45f,0.34f); Q(x,y,1,1);
    // borde más oscuro
    R(0.18f,0.30f,0.22f);
    glBegin(GL_LINE_LOOP);
      glVertex2f(x+0.02f,y+0.02f); glVertex2f(x+0.98f,y+0.02f);
      glVertex2f(x+0.98f,y+0.98f); glVertex2f(x+0.02f,y+0.98f);
    glEnd();
    // remaches (4 esquinas)
    R(0.12f,0.20f,0.15f);
    float s = 0.06f;
    punto(x+0.12f, y+0.12f, s);
    punto(x+0.88f, y+0.12f, s);
    punto(x+0.12f, y+0.88f, s);
    punto(x+0.88f, y+0.88f, s);
}

void dibujarBloque(float x, float y) { // ? mismo nombre para no tocar más sitios
    float m = 0.10f;
    R(0.18f,0.30f,0.55f); Q(x+m, y+m, 1-2*m, 1-2*m);                    // marco
    R(0.26f,0.52f,0.92f); Q(x+m+0.04f, y+m+0.04f, 1-2*(m+0.04f), 1-2*(m+0.04f)); // interior
    R(0.70f,0.86f,1.00f);                                                // brillos
    Q(x+m+0.06f, y+1-m-0.16f, 1-2*(m+0.06f), 0.10f);
    Q(x+m+0.06f, y+m+0.06f, 0.10f, 1-2*(m+0.06f));
    R(0.10f,0.18f,0.32f);                                                // tornillos
    punto(x+m+0.06f,     y+m+0.06f,     0.05f);
    punto(x+1-m-0.06f,   y+m+0.06f,     0.05f);
    punto(x+m+0.06f,     y+1-m-0.06f,   0.05f);
    punto(x+1-m-0.06f,   y+1-m-0.06f,   0.05f);
}


void dibujarBloqueRompible(float x, float y) {
    float m = 0.05f;
    R(0.22f,0.42f,0.75f); Q(x+m, y+m, 1-2*m, 1-2*m);
    R(0.35f,0.60f,0.95f); Q(x+m+0.04f, y+m+0.04f, 1-2*(m+0.04f), 1-2*(m+0.04f));
    R(0.12f,0.22f,0.40f); // grietas
    glBegin(GL_LINES);
      glVertex2f(x+0.25f,y+0.70f); glVertex2f(x+0.55f,y+0.40f);
      glVertex2f(x+0.55f,y+0.40f); glVertex2f(x+0.80f,y+0.45f);
      glVertex2f(x+0.40f,y+0.20f); glVertex2f(x+0.65f,y+0.35f);
    glEnd();
}

void dibujarPuerta(float x, float y) {
    glColor3f(0.3f, 1.0f, 0.3f); // Verde brillante
    glBegin(GL_QUADS);
    glVertex2f(x + 0.2f, y);
    glVertex2f(x + 0.8f, y);
    glVertex2f(x + 0.8f, y + 1);
    glVertex2f(x + 0.2f, y + 1);
    glEnd();

    // Marco
    glColor3f(0.1f, 0.4f, 0.1f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x + 0.2f, y);
    glVertex2f(x + 0.8f, y);
    glVertex2f(x + 0.8f, y + 1);
    glVertex2f(x + 0.2f, y + 1);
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

void dibujarJugador(float x, float y, bool esJugador2) {
    float cx = x + 0.5f;
    float cy = y + 0.5f;

    // === Colores diferentes ===
    if (esJugador2) {
        glColor3f(1.0f, 0.8f, 0.2f); // Cabeza: Amarillo
    } else {
        glColor3f(1.0f, 1.0f, 1.0f); // Cabeza: Blanco
    }

    // Cabeza
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float angle = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.25f * cos(angle), cy + 0.25f + 0.25f * sin(angle));
    }
    glEnd();

    // Cuerpo
    if (esJugador2)
        glColor3f(0.9f, 0.4f, 0.1f); // Cuerpo: naranja
    else
        glColor3f(0.0f, 0.3f, 1.0f); // Cuerpo: azul

    glBegin(GL_QUADS);
    glVertex2f(cx - 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy + 0.15f);
    glVertex2f(cx - 0.2f, cy + 0.15f);
    glEnd();

    // Manos
    glColor3f(1.0f, 0.5f, 0.7f);
    float dxManos[] = {-0.25f, 0.25f};
    for (int j = 0; j < 2; j++) {
        float dx = dxManos[j];
        glBegin(GL_POLYGON);
        for (int i = 0; i < 20; i++) {
            float a = i * 2.0f * 3.1416f / 20;
            glVertex2f(cx + dx + 0.05f * cos(a), cy + 0.05f * sin(a));
        }
        glEnd();
    }

    // Pies
    float dxPies[] = {-0.1f, 0.1f};
    for (int j = 0; j < 2; j++) {
        float dx = dxPies[j];
        glBegin(GL_POLYGON);
        for (int i = 0; i < 20; i++) {
            float a = i * 2.0f * 3.1416f / 20;
            glVertex2f(cx + dx + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
        }
        glEnd();
    }

    // Antena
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
}

void dibujarEnemigo(float x, float y) {
    float cx = x + 0.5f;
    float cy = y + 0.5f;

    glColor3f(1.0f, 0.6f, 0.6f); // cabeza
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++) {
        float angle = i * 2.0f * 3.1416f / 20;
        glVertex2f(cx + 0.25f * cos(angle), cy + 0.25f + 0.25f * sin(angle));
    }
    glEnd();

    glColor3f(0.8f, 0.1f, 0.1f); // cuerpo
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy - 0.1f);
    glVertex2f(cx + 0.2f, cy + 0.15f);
    glVertex2f(cx - 0.2f, cy + 0.15f);
    glEnd();

	    float manosDx[] = {-0.25f, 0.25f};//Manos
	for (int j = 0; j < 2; j++) {
	    float dx = manosDx[j];
	    glBegin(GL_POLYGON);
	    for (int i = 0; i < 20; i++) {
	        float a = i * 2.0f * 3.1416f / 20;
	        glVertex2f(cx + dx + 0.05f * cos(a), cy + 0.05f * sin(a));
	    }
	    glEnd();
	}


	// Pies
	float piesDx[] = {-0.1f, 0.1f};
	for (int j = 0; j < 2; j++) {
	    float dx = piesDx[j];
	    glBegin(GL_POLYGON);
	    for (int i = 0; i < 20; i++) {
	        float a = i * 2.0f * 3.1416f / 20;
	        glVertex2f(cx + dx + 0.05f * cos(a), cy - 0.25f + 0.05f * sin(a));
	    }
	    glEnd();
	}

}

void dibujarExplosion(int x, int y){
    R(1.0f,0.95f,0.70f); Q(x, y, 1, 1); // centro
    if (!esSolido(x+1,y)) { R(1.0f,0.75f,0.25f); Q(x+1,y,1,1); }
    if (!esSolido(x-1,y)) { R(1.0f,0.75f,0.25f); Q(x-1,y,1,1); }
    if (!esSolido(x,y+1)) { R(1.0f,0.75f,0.25f); Q(x,y+1,1,1); }
    if (!esSolido(x,y-1)) { R(1.0f,0.75f,0.25f); Q(x,y-1,1,1); }
    glColor3f(0.95f,0.35f,0.10f);
    glBegin(GL_LINE_LOOP);
      glVertex2f(x+0.02f,y+0.02f); glVertex2f(x+0.98f,y+0.02f);
      glVertex2f(x+0.98f,y+0.98f); glVertex2f(x+0.02f,y+0.98f);
    glEnd();
}


void dibujarMundo() {
    // 1) Piso verde para TODAS las celdas
    for (int i = 0; i < filas; ++i){
        for (int j = 0; j < columnas; ++j){
            float x = j;
            float y = filas - i - 1;
            dibujarBaldosaVerde(x, y);
        }
    }
    // 2) Encima, los bloques del mapa
    for (int i = 0; i < filas; ++i){
        for (int j = 0; j < columnas; ++j){
            float x = j;
            float y = filas - i - 1;
            if (mapa[i][j] == 1)      dibujarBloque(x, y);          // pilar azul
            else if (mapa[i][j] == 2) dibujarBloqueRompible(x, y);  // rompible
        }
    }
    if (puertaVisible) dibujarPuerta(puertaX, puertaY);
}


// === NUEVO: Pantalla Fin de Nivel ===
void dibujarPantallaFinNivel() {
    // Overlay semitransparente
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.0f, 0.0f, 0.0f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0); glVertex2f(columnas, 0);
    glVertex2f(columnas, filas); glVertex2f(0, filas);
    glEnd();

    // Panel central
    float w = 9.0f, h = 6.0f;
    float x = (columnas - w) * 0.5f;
    float y = (filas - h) * 0.5f;

    glColor3f(0.1f, 0.1f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    glColor3f(1, 1, 1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    // Título
    const char* titulo = "FIN DEL NIVEL 1";
    glColor3f(1.0f, 0.8f, 0.2f);
    glRasterPos2f(x + 1.6f, y + h - 1.2f);
    for (const char* c = titulo; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    // Opciones
    for (int i = 0; i < totalOpcionesFin; ++i) {
        const char* txt = opcionesFinNivel[i];
        float oy = y + h - 2.2f - i * 1.4f;

        if (i == opcionFinSeleccionada) {
            glColor3f(1.0f, 1.0f, 0.0f);
            glRasterPos2f(x + 0.8f, oy);
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, '>');
        } else {
            glColor3f(1.0f, 1.0f, 1.0f);
        }

        glRasterPos2f(x + 1.2f, oy);
        for (const char* c = txt; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Hint
    glColor3f(0.8f, 0.8f, 0.8f);
    const char* hint = "W/S para mover   ENTER/ESPACIO para seleccionar";
    glRasterPos2f(x + 0.8f, y + 0.6f);
    for (const char* c = hint; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    glDisable(GL_BLEND);
}

void dibujarPantallaGameOver() {
    // Fondo oscurecido
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.45f);
    glBegin(GL_QUADS);
    glVertex2f(0,0); glVertex2f(columnas,0);
    glVertex2f(columnas,filas); glVertex2f(0,filas);
    glEnd();

    // Panel
    float w = 9.0f, h = 5.2f;
    float x = (columnas - w) * 0.5f;
    float y = (filas - h) * 0.5f;

    glColor3f(0.12f, 0.10f, 0.16f);
    glBegin(GL_QUADS);
    glVertex2f(x,y); glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();

    glColor3f(1,1,1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x,y); glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();

    // ----- Título dinámico -----
    const char* titulo = "GAME OVER";
    // Si es battle y sabemos quién ganó, muestra el ganador
    if (battleMode) {
        if (jugadorGanador == 1)      titulo = "¡JUGADOR 1 HA GANADO!";
        else if (jugadorGanador == 2) titulo = "¡JUGADOR 2 HA GANADO!";
    }

    // Color del título (verde si hay ganador en battle, rojo en otro caso)
    if (battleMode && (jugadorGanador == 1 || jugadorGanador == 2))
        glColor3f(0.3f, 1.0f, 0.6f);
    else
        glColor3f(1.0f, 0.3f, 0.3f);

    // Centrar un poco el título
    float tituloX = x + (w * 0.5f) - 3.2f; // ajuste visual
    glRasterPos2f(tituloX, y + h - 1.2f);
    for (const char* c = titulo; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    // Opciones
    for (int i = 0; i < totalOpcionesGO; ++i) {
        const char* txt = opcionesGameOver[i];
        float oy = y + h - 2.4f - i * 1.4f;

        if (i == opcionGOSeleccionada) {
            glColor3f(1.0f, 1.0f, 0.0f);
            glRasterPos2f(x + 1.0f, oy);
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, '>');
        } else {
            glColor3f(1.0f, 1.0f, 1.0f);
        }

        glRasterPos2f(x + 1.4f, oy);
        for (const char* c = txt; *c; ++c)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Hint
    glColor3f(0.85f, 0.85f, 0.85f);
    const char* hint = "W/S para mover   ENTER/ESPACIO para seleccionar";
    glRasterPos2f(x + 0.8f, y + 0.7f);
    for (const char* c = hint; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    glDisable(GL_BLEND);
}

void dibujarPantallaVictoriaFinal() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Fondo oscurecido
    glColor4f(0.0f, 0.0f, 0.0f, 0.45f);
    glBegin(GL_QUADS);
    glVertex2f(0,0); glVertex2f(columnas,0);
    glVertex2f(columnas,filas); glVertex2f(0,filas);
    glEnd();

    // Panel
    float w = 11.0f, h = 6.0f;
    float x = (columnas - w) * 0.5f;
    float y = (filas - h) * 0.5f;

    glColor3f(0.10f, 0.12f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(x,y); glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();

    glColor3f(1,1,1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x,y); glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();

    // Títulos
    const char* t1 = "YOU WIN";
    const char* t2 = "Has superado todos los mundos";
    glColor3f(0.3f, 1.0f, 0.6f);
    glRasterPos2f(x + 4.2f, y + h - 1.4f);
    for (const char* c = t1; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glColor3f(0.9f, 0.9f, 0.9f);
    glRasterPos2f(x + 1.6f, y + h - 2.6f);
    for (const char* c = t2; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    // Única opción
    const char* opt = "[ ENTER / ESPACIO ]  VOLVER AL MENU PRINCIPAL";
    glColor3f(1.0f, 1.0f, 0.0f);
    glRasterPos2f(x + 1.2f, y + 1.2f);
    for (const char* c = opt; *c; ++c) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);

    glDisable(GL_BLEND);
}


