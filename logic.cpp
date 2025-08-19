#include "config.h"
#include "logic.h"
#include <cstdlib> 
#include <vector>    // std::vector
#include <utility>   // std::pair, std::make_pair
#include <cstdlib>   // std::rand


bool quedanBloques() {
    for (int i = 0; i < filas; i++)
        for (int j = 0; j < columnas; j++)
            if (mapa[i][j] == 2)
                return true;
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
    if (x == puertaX && y == puertaY) {
    puertaVisible = true;
}

}

void inicializarMapa() {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                mapa[i][j] = 1; // bloque sólido (azul)
            } else {
                mapa[i][j] = 0; // espacio libre
            }
        }
    }

    
    mapa[1][2] = 2;
    mapa[3][4] = 2;
}

void colocarPuertaAleatoria() {
    std::vector< std::pair<int,int> > rompibles;

    // Recorremos el mapa actual y juntamos los bloques rompibles (valor 2)
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            if (mapa[i][j] == 2) {
                // Convertir índice de matriz (i,j) a coordenadas del mundo (x,y)
                int mundoX = j;
                int mundoY = filas - i - 1;  // invierte eje Y para tus coords de juego
                rompibles.push_back(std::make_pair(mundoX, mundoY));
            }
        }
    }

    if (!rompibles.empty()) {
        int idx = std::rand() % rompibles.size();
        puertaX = rompibles[idx].first;
        puertaY = rompibles[idx].second;
        puertaVisible = false;   // escondida debajo del bloque
    } else {
        // Si no hay bloques rompibles, deja una puerta visible de emergencia
        puertaX = 1; 
        puertaY = 1; 
        puertaVisible = true;
    }
}

