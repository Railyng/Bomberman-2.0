#define SDL_MAIN_HANDLED   
#include <SDL.h>
#include <SDL_mixer.h>
#include "audio.h"
static Mix_Music* gMenu = 0;
static Mix_Music* gLevel1 = 0;
static Mix_Chunk* gPlace = 0;
static Mix_Chunk* gExpl  = 0;
static int gAudioOk = 0;

static void logSDLAudio(const char* msg){
    fprintf(stderr, "[AUDIO] %s: %s\n", msg, Mix_GetError());
}

bool audioInit(){
    if (SDL_Init(SDL_INIT_AUDIO) != 0){  // si ya inicializas SDL en otro lado, quita SDL_Init
        fprintf(stderr, "SDL_Init audio failed: %s\n", SDL_GetError());
        return false;
    }

    // OpenAudio: 44.1kHz, formato por defecto, 2 canales, buffer 1024
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) == -1){
        logSDLAudio("Mix_OpenAudio failed");
        return false;
    }

    // Opcional: más canales para reproducir varios FX
    Mix_AllocateChannels(16);

    // Carga de recursos (ajusta rutas a tu proyecto)
    gMenu = Mix_LoadMUS("assets/audio/menu.mp3");
    gLevel1 = Mix_LoadMUS("assets/audio/level1.ogg");
    gPlace  = Mix_LoadWAV("assets/audio/place.wav");
    gExpl   = Mix_LoadWAV("assets/audio/explosion.wav");

    if (!gMenu || !gLevel1 || !gPlace || !gExpl){
        logSDLAudio("No se pudo cargar música del menú");
        audioQuit();
        return false;
    }

    // Volúmenes (0..128)
    Mix_VolumeMusic(64);      // música más bajita
    Mix_Volume(-1, 110);      // FX un poco más alto

    gAudioOk = 1;
    return true;
}

void audioQuit(){
    if (gPlace)  { Mix_FreeChunk(gPlace);  gPlace = 0; }
    if (gExpl)   { Mix_FreeChunk(gExpl);   gExpl  = 0; }
    if (gMenu)   { Mix_FreeMusic(gMenu);   gMenu  = 0; }
    if (gLevel1) { Mix_FreeMusic(gLevel1); gLevel1= 0; }

    if (Mix_QuerySpec(0,0,0)) Mix_CloseAudio();
    // Ojo: solo llama SDL_Quit() aquí si *no* lo usas en otras partes
    // SDL_Quit();
    gAudioOk = 0;
}

void audioStopMusic(){
    if (!gAudioOk) return;
    Mix_HaltMusic();
}

static void playLoop(Mix_Music* m){
    if (!gAudioOk || !m) return;
    Mix_HaltMusic();
    Mix_PlayMusic(m, -1); // -1 = loop infinito
}

void audioPlayMenu()   { playLoop(gMenu);   }
void audioPlayLevel1() { playLoop(gLevel1); }

void sfxPlaceBomb(){
    if (!gAudioOk || !gPlace) return;
    Mix_PlayChannel(-1, gPlace, 0);
}

void sfxExplosion(){
    if (!gAudioOk || !gExpl) return;
    Mix_PlayChannel(-1, gExpl, 0);
}

