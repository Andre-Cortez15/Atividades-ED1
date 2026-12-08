#include "recursos.h"

InfoSkin catalogoSkins[NUM_SKINS_LOJA] = {
    {"Padrao (Branco)", RAYWHITE, 0},
    {"Azul (Veloz)", BLUE, 15},
    {"Vermelho (Ninja)", RED, 30},
    {"Dourado (Rei)", GOLD, 75}
};

Texture2D texFundo;
Texture2D texPlataforma;
Texture2D texObstaculo;
Texture2D texSkins[NUM_SKINS_LOJA];

void carregarRecursos(void) {
    texFundo = LoadTexture("fundo.png");

    texPlataforma = LoadTexture("plataforma.png");
    SetTextureFilter(texPlataforma, TEXTURE_FILTER_POINT);

    texObstaculo = LoadTexture("obstaculo.png");
    SetTextureFilter(texObstaculo, TEXTURE_FILTER_POINT);

    for (int i = 0; i < NUM_SKINS_LOJA; i++) {
        texSkins[i] = LoadTexture(TextFormat("skin%d.png", i));
    }

    if (texFundo.id == 0 || texPlataforma.id == 0 || texObstaculo.id == 0 || texSkins[0].id == 0) {
        TraceLog(LOG_WARNING, "RECURSOS: imagem nao encontrada. Pasta atual: %s", GetWorkingDirectory());
    }
}

void descarregarRecursos(void) {
    UnloadTexture(texFundo);
    UnloadTexture(texPlataforma);
    UnloadTexture(texObstaculo);
    for (int i = 0; i < NUM_SKINS_LOJA; i++) UnloadTexture(texSkins[i]);
}
