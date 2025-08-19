// txtsprite.cpp
#include <GL/freeglut.h>
#include <string>
#include <vector>
#include "config.h"   // para columnas/filas en el helper centrado
#include "render.h"   // para declarar las funciones
#define SDL_MAIN_HANDLED
#include <SDL2.h>
#include <SDL2_mixer.h>
#include "audio.h"


using std::string;
using std::vector;

// '-' = transparente, 'X' = píxel
static const int GLYPH_W = 9;
static const int GLYPH_H = 11;

static const char* G_B[GLYPH_H] = {
"XXXXXXXX-",
"XX----XX-",
"XX----XX-",
"XXXXXXXX-",
"XX----XX-",
"XX----XX-",
"XXXXXXXX-",
"---------",
"---------",
"---------",
"---------",
};
static const char* G_O[GLYPH_H] = {
"-XXXXXX-",
"XX----XX",
"XX----XX",
"XX----XX",
"XX----XX",
"XX----XX",
"-XXXXXX-",
"--------",
"--------",
"--------",
"--------",
};
static const char* G_M[GLYPH_H] = {
"XX----XX",
"XXX--XXX",
"XXXXXXXX",
"XX-XX-XX",
"XX----XX",
"XX----XX",
"XX----XX",
"--------",
"--------",
"--------",
"--------",
};
static const char* G_E[GLYPH_H] = {
"XXXXXXXX",
"XX------",
"XX------",
"XXXXXX--",
"XX------",
"XX------",
"XXXXXXXX",
"--------",
"--------",
"--------",
"--------",
};
static const char* G_R[GLYPH_H] = {
"XXXXXXXX-",
"XX----XX-",
"XX----XX-",
"XXXXXXX--",
"XX-XX----",
"XX--XX---",
"XX---XX--",
"---------",
"---------",
"---------",
"---------",
};
static const char* G_A[GLYPH_H] = {
"-XXXXXX-",
"XX----XX",
"XX----XX",
"XXXXXXXX",
"XX----XX",
"XX----XX",
"XX----XX",
"--------",
"--------",
"--------",
"--------",
};
static const char* G_N[GLYPH_H] = {
"XX----XX",
"XXX---XX",
"XXXX--XX",
"XX-XX-XX",
"XX--XXXX",
"XX---XXX",
"XX----XX",
"--------",
"--------",
"--------",
"--------",
};

static const char** glyphFor(char c){
    switch(c){
        case 'B': return G_B;
        case 'O': return G_O;
        case 'M': return G_M;
        case 'E': return G_E;
        case 'R': return G_R;
        case 'A': return G_A;
        case 'N': return G_N;
        default:  return G_E;
    }
}

// Construye la grilla para una palabra
static vector<string> assembleWord(const string& word){
    vector<string> out(GLYPH_H, string(""));
    const int SP = 2; // columnas de separación

    for (size_t i = 0; i < word.size(); ++i){
        char c = word[i];
        const char** g = glyphFor(c);
        for (int r = 0; r < GLYPH_H; ++r){
            out[r] += string(g[r]);
            out[r] += string(SP, '-');
        }
    }
    return out;
}

// Apila dos palabras (una encima de otra)
static vector<string> stackWords(const vector<string>& top,
                                 const vector<string>& bottom,
                                 int gapRows){
    vector<string> res = top;
    size_t w = top[0].size();
    for (int i = 0; i < gapRows; ++i) res.push_back(string(w, '-'));
    for (size_t r = 0; r < bottom.size(); ++r) res.push_back(bottom[r]);
    return res;
}

// Dibuja un “pixel”
static inline void drawCell(float x, float y, float s){
    glBegin(GL_QUADS);
    glVertex2f(x    , y    );
    glVertex2f(x + s, y    );
    glVertex2f(x + s, y + s);
    glVertex2f(x    , y + s);
    glEnd();
}

// Degradado (amarillo ? naranja ? rojo)
static void colorGradient(int row, int totalRows){
    float t = (float)row / (float)(totalRows - 1);
    float r, g, b;
    if (t < 0.5f){
        float u = t / 0.5f;
        r = 1.0f;
        g = 0.90f*(1.0f-u) + 0.55f*u;
        b = 0.10f*(1.0f-u) + 0.00f*u;
    } else {
        float u = (t - 0.5f) / 0.5f;
        r = 1.0f*(1.0f-u) + 0.90f*u;
        g = 0.55f*(1.0f-u) + 0.10f*u;
        b = 0.00f*(1.0f-u) + 0.10f*u;
    }
    glColor3f(r, g, b);
}

// Dibuja el sprite a partir de un origen y tamaño de píxel
void dibujarTituloBombermanTXT(float originX, float originY, float pixelSize){
    vector<string> top = assembleWord("BOMBER");
    vector<string> bottom = assembleWord("MAN");
    vector<string> grid = stackWords(top, bottom, 2);

    const int H = (int)grid.size();
    const int W = (int)grid[0].size();

    // Borde blanco
    glColor3f(1,1,1);
    int r, c, dr, dc;
    for (r = 0; r < H; ++r){
        for (c = 0; c < W; ++c){
            if (grid[r][c] != '-') continue;
            bool edge = false;
            for (dr = -1; dr <= 1 && !edge; ++dr){
                for (dc = -1; dc <= 1 && !edge; ++dc){
                    int rr = r + dr, cc = c + dc;
                    if (rr >= 0 && rr < H && cc >= 0 && cc < W){
                        if (grid[rr][cc] == 'X') edge = true;
                    }
                }
            }
            if (edge){
                float x = originX + c * pixelSize;
                float y = originY + (H - 1 - r) * pixelSize;
                drawCell(x, y, pixelSize);
            }
        }
    }

    // Relleno por filas con degradado
    for (r = 0; r < H; ++r){
        colorGradient(r, H);
        for (c = 0; c < W; ++c){
            if (grid[r][c] == 'X'){
                float x = originX + c * pixelSize;
                float y = originY + (H - 1 - r) * pixelSize;
                drawCell(x, y, pixelSize);
            }
        }
    }
}

// Helper: centrado en la pantalla de tu “mundo”
void dibujarTituloBombermanTXT(){
    vector<string> top = assembleWord("BOMBER");
    vector<string> bottom = assembleWord("MAN");
    vector<string> grid = stackWords(top, bottom, 2);

    int W = (int)grid[0].size();
    int H = (int)grid.size();

    const float px = 0.13f;                // escala del “pixel”
    float totalW = W * px;
    float x0 = (columnas - totalW) * 0.5f;
    float y0 = filas - (H * px) - 2.0f;

    dibujarTituloBombermanTXT(x0, y0, px);
}

