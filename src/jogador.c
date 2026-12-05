#include <raylib.h>
#include "jogo.h"


// Move o jogador de acordo com o comando (tecla) pressionado.
void moverJogador(int *linha, int *coluna, int comando){
    switch (comando) {
        case KEY_W:
        case KEY_UP:
            (*linha)--;
            break;
        case KEY_S:
        case KEY_DOWN:
            (*linha)++;
            break;
        case KEY_A:
        case KEY_LEFT:
            (*coluna)--;
            break;
        case KEY_D:
        case KEY_RIGHT:
            (*coluna)++;
            break;

    }
}

// Função movimento do jogador
int movimentoValido(Jogo *j, int comando){
    int novaLinha = (*j).linhaJ;
    int novaColuna = (*j).colunaJ;

    switch (comando) {
        case KEY_W:
        case KEY_UP:
            novaLinha--;
            break;
        case KEY_S:
        case KEY_DOWN:
            novaLinha++;
            break;
        case KEY_A:
        case KEY_LEFT:
            novaColuna--;
            break;
        case KEY_D:
        case KEY_RIGHT:
            novaColuna++;
            break;
        default:
            return 0; // Comando invalido
    }

    // Verifica se a nova posicao esta dentro dos limites do mapa
    if (novaLinha >= 0 && novaLinha < (*j).linhas && novaColuna >= 0 && novaColuna < (*j).colunas) {
        // Verifica se a nova posicao nao eh uma parede
        if ((*j).mapa[novaLinha][novaColuna] != '#') {
            return 1; // Movimento valido
        }
    }

    return 0; // Movimento invalido
}