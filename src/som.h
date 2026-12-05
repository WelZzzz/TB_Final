#ifndef SOM_H
#define SOM_H

// Sons do Jogo
typedef enum {
    SOM_PASSO,
    SOM_INVALIDO,
    SOM_CRISTAL,
    SOM_RECUPERACAO,
    SOM_ARMADILHA,
    SOM_EVENTO,
    QTD_SONS
} Som;

void carregarSons(void); // Depois do InitWindow

void liberarSons(void); // Antes do CloseWindow

void tocarSom(Som som); // Em cada evento que dispara um som

#endif