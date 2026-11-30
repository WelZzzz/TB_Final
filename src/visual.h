#ifndef VISUAL_H
#define VISUAL_H

#include <raylib.h>

// Arquivo da fonte (caminho da fonte)
#define ARQUIVO_FONTE "recursos/fontes/fonte.ttf"

// Constantes das cores
#define COR_FUNDO (Color){ 253,251,212, 255 } // Creme
#define COR_TITULO (Color){ 51, 102, 0, 255 } // Verde Floresta
#define COR_TEXTO (Color){ 102, 51, 0, 255 } // Marrom 
#define COR_DESTAQUE (Color){ 204, 0, 0, 255 } // Vermelho Escuro
#define COR_MENSAGEM (Color){ 204, 0, 0, 255 } // Vermelho
#define COR_DICA (Color){ 153, 102, 51, 255 } // Cinza Escuro

// Icones do mapa
typedef enum {
    ICONE_PAREDE,
    ICONE_CRISTAL,
    ICONE_RECUPERACAO,
    ICONE_ARMADILHA,
    ICONE_EVENTO,
    ICONE_SAIDA,
    ICONE_JOGADOR,
    QTD_ICONES  // sempre por ultimo a quantidade de icones
} Icone;

// Funções para inicializar e liberar recursos gráficos
void carregarVisual(void);
void liberarVisual(void);
void escrever(const char *texto, int x, int y, int tamanho, Color cor);
void escreverCentro(const char *texto, int y, int tamanho, Color cor);
void escreverDireita(const char *texto, int x, int y, int tamanho, Color cor);
int larguraTexto(const char *texto, int tamanho);
int desenharIcone(Icone icone, int x, int y, int lado);

#endif