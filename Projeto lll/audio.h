#ifndef AUDIO_H
#define AUDIO_H

/*
 * audio.h - efeitos sonoros do jogo (pulo, perda de coracao e fim de jogo).
 *
 * Os arquivos .wav devem ficar na mesma pasta do executavel (junto das imagens).
 * Se o dispositivo de audio ou algum arquivo faltar, o jogo continua normalmente, so que mudo.
 */

typedef enum {
    SOM_PULO,
    SOM_MORTE,         /* perdeu um coracao */
    SOM_MORTE_FINAL,   /* perdeu o ultimo coracao (game over) */
    NUM_SONS
} IdSom;

void carregarAudio(void);
void tocarSom(IdSom id);    /* se o som ja estiver tocando, reinicia do comeco */
void pararSom(IdSom id);
void descarregarAudio(void);

#endif
