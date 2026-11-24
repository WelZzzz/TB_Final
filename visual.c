#include "raylib.h"
#include "visual.h"

// Definição da fonte
static Font fonte;
static const char *CARACTERES = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.,;:!?()[]{}<>+-*/=_$#@&\"' \n";
static int fontePropria = 0; // Flag para indicar se a fonte foi carregada com sucesso

/*Carregar a fonte. Deve ser chamada DEPOIS de inicializar a janela.
Caso o arquivo não exista, será utilizada a fonte padrão.*/

void carregarVisual(void){

    int quantidade = 0;
    int *codigos = LoadCodepoints(CARACTERES, &quantidade);

    fonte = LoadFontEx(ARQUIVO_FONTE, 64, codigos, quantidade);
    UnloadCodepoints(codigos);

    if (IsFontValid(fonte) && fonte.texture.id !=0){
        SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR); // Função de suavização da textura
        fontePropria = 1;
    }else{
        fonte = GetFontDefault();
        fontePropria = 0;
    }
}

// Liberar a fonte, caso tenha sido carregada com sucesso
void liberarVisual(void){
    if (fontePropria){
        UnloadFont(fonte);
    }
}

// 