#include "raylib.h"
#include "visual.h"

// Definição da fonte
static Font fonte;
static const char *CARACTERES = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.,;:!?()[]{}<>+-*/=_$#@&\"' \n";
static int fontePropria = 0; // Flag para indicar se a fonte foi carregada com sucesso
/*Carregar a fonte. Deve ser chamada DEPOIS de inicializar a janela.
Caso o arquivo não exista, será utilizada a fonte padrão.*/

// Arquivos dos icones: mesma ordem do enum Icone (visual.h)
static const char *ARQUIVOS_ICONES[QTD_ICONES] = {
    "recursos/imagens/parede.png",
    "recursos/imagens/cristal.png",
    "recursos/imagens/recuperacao.png",
    "recursos/imagens/armadilha.png",
    "recursos/imagens/evento.png",
    "recursos/imagens/saida.png",
    "recursos/imagens/jogador.png"
};
static Texture2D icones[QTD_ICONES];   // ID == 0 significa "imagem nao carregada"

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
    // Icones: se o arquivo nao existir, o icone fica com id 0 e o mapa usa a forma antiga
    for (int i = 0; i < QTD_ICONES; i++) {
        icones[i] = (Texture2D){ 0 };
        if (FileExists(ARQUIVOS_ICONES[i])) {
            icones[i] = LoadTexture(ARQUIVOS_ICONES[i]);
            GenTextureMipmaps(&icones[i]);                          // Versoes menores da imagem
            SetTextureFilter(icones[i], TEXTURE_FILTER_TRILINEAR);  // Reduz sem serrilhar
        }
    }
}

// Liberar a fonte, caso tenha sido carregada com sucesso
void liberarVisual(void){
    if (fontePropria){
        UnloadFont(fonte);
    }
    for (int i = 0; i < QTD_ICONES; i++) {
    if (icones[i].id != 0) {
        UnloadTexture(icones[i]);
        }
    }
}

// Ajuste de espaço entre letras
static float espacamento(int tamanho){
    if (fontePropria){
        return tamanho / 30.0f;
    }
    return tamanho / 10.0f; // Valor da fonte padrão
}

// Largura do texto em pixels
int larguraTexto(const char *texto, int tamanho){
    return (int)MeasureTextEx(fonte, texto, (float)tamanho, espacamento(tamanho)).x;
}

// Texto alinhado a esquerda
void escrever(const char *texto, int x, int y, int tamanho, Color cor){
    Vector2 posicao = {(float)x, (float)y};
    DrawTextEx(fonte, texto, posicao, (float)tamanho, espacamento(tamanho), cor);
}

// Texto centralizado na largura da janela
void escreverCentro(const char *texto, int y, int tamanho, Color cor ){
    int x = (GetScreenWidth() - larguraTexto(texto, tamanho)) / 2;
    escrever(texto, x, y, tamanho, cor);
}

// Texto alinhado a direita
void escreverDireita(const char *texto, int xDireita, int y, int tamanho, Color cor){
    escrever(texto, xDireita - larguraTexto(texto, tamanho), y, tamanho, cor);
}

// Desenha o icone esticado em um quadrado (lado x lado).
// Retorna 1 se desenhou, 0 se a imagem nao foi carregada.
int desenharIcone(Icone icone, int x, int y, int lado){
    Texture2D t = icones[icone];
    if (t.id == 0) {
        return 0;
    }
    Rectangle origem  = { 0, 0, (float)t.width, (float)t.height };  // A imagem inteira
    Rectangle destino = { (float)x, (float)y, (float)lado, (float)lado };
    Vector2 pivo = { 0, 0 };
    DrawTexturePro(t, origem, destino, pivo, 0.0f, WHITE);
    return 1;
}
