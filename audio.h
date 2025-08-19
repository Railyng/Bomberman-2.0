#pragma once

// Inicializar / cerrar audio
bool audioInit();     // devuelve true si todo ok
void audioQuit();

// Música
void audioPlayMenu();     // loop
void audioPlayLevel1();   // loop
void audioStopMusic();

// FX
void sfxPlaceBomb();      // colocar bomba
void sfxExplosion();      // explosión

