#include "raylib.h"
#include "som.h"

// Abertura dos arquivos de som
static const char *ARQUIVOS_SONS[QTD_SONS] = {
    "recursos/sons/passo.wav",
    "recursos/sons/invalido.wav",
    "recursos/sons/cristal.wav",
    "recursos/sons/recuperacao.wav",
    "recursos/sons/armadilha.wav",
    "recursos/sons/evento.wav",
    "recursos/sons/vitoria.wav",
    "recursos/sons/derrota.wav"
};
static Sound sons[QTD_SONS];
static int audioOk = 0; // 1 = placa de som iniciada

// Liga o audio e carrega os sons. Deixa mudo se faltar algum audio.
void carregarSons(void){
    InitAudioDevice();
    audioOk = IsAudioDeviceReady();

    for (int i = 0; i < QTD_SONS; i++){
        sons[i] = (Sound) {0};
        if (audioOk && FileExists(ARQUIVOS_SONS[i])){
            sons[i] = LoadSound(ARQUIVOS_SONS[i]);
        }
    }
}

// Libera os sons e desliga o audio
void liberarSons(void){
    for (int i = 0; i < QTD_SONS; i++){
        if(IsSoundValid(sons[i])){
            UnloadSound(sons[i]);
        }
    }
    if (audioOk){
        CloseAudioDevice();
    }
}

// Toca um som(Se ele foi carregado)
void tocarSom(Som som){
    if (IsSoundValid(sons[som])){
        PlaySound(sons[som]);
    }
}

