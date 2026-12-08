#include "raylib.h"
#include "audio.h"

#define VOLUME_PULO         0.70f
#define VOLUME_MORTE        1.00f
#define VOLUME_MORTE_FINAL  0.60f

static const char *arquivos[NUM_SONS] = { "pulo.wav", "morte.wav", "morteFinal.wav" };
static const float volumes[NUM_SONS]  = { VOLUME_PULO, VOLUME_MORTE, VOLUME_MORTE_FINAL };

static Sound sons[NUM_SONS];
static int audioPronto = 0;

/* frameCount == 0 significa que o arquivo nao foi carregado. */
static int somValido(IdSom id) {
    return audioPronto && id >= 0 && id < NUM_SONS && sons[id].frameCount > 0;
}

void carregarAudio(void) {
    InitAudioDevice();
    if (!IsAudioDeviceReady()) return;   /* sem placa de som: segue sem audio */
    audioPronto = 1;

    for (int i = 0; i < NUM_SONS; i++) {
        sons[i] = LoadSound(arquivos[i]);
        if (sons[i].frameCount > 0) SetSoundVolume(sons[i], volumes[i]);
    }
}

void tocarSom(IdSom id) {
    if (!somValido(id)) return;
    if (IsSoundPlaying(sons[id])) StopSound(sons[id]);   /* garante recomeco do inicio */
    PlaySound(sons[id]);
}

void pararSom(IdSom id) {
    if (!somValido(id)) return;
    StopSound(sons[id]);
}

void descarregarAudio(void) {
    if (!audioPronto) return;
    for (int i = 0; i < NUM_SONS; i++) {
        if (sons[i].frameCount > 0) UnloadSound(sons[i]);
        sons[i].frameCount = 0;
    }
    CloseAudioDevice();
    audioPronto = 0;
}
