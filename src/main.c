//Expedicao na Ilha dos Algoritmos
/*Este é a main do jogo.*/

#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "visual.h"
#include "jogo.h"
#include "som.h"

// Variaveis globais para os mapas
const char *mapas[] = {"../mapas/mapa1.txt", "../mapas/mapa2.txt"};
const char *mapasTitulos[] = {"Mapa 1 (Facil)", "Mapa 2 (Dificil)"}; // Titulos correspondentes aos mapas, para exibição no menu
int quantidadeMapas = sizeof(mapas) / sizeof(mapas[0]); // Calcula a quantidade de mapas disponíveis dividindo o número de valores no vetor pelo tamanho que cada ponteiro ocupa na memória
int mapaAtual = 0; // comeca com o primeiro mapa selecionado

typedef enum {TELA_MENU, TELA_INSTRUCOES, TELA_SELECAO_MAPA,TELA_JOGO, TELA_FIM, TELA_SAIR} Tela;

//Prototipos das funcoes
void showMainMenu(void);
void showMapSelection(void);
void showInstructions(void);
void desenharFimDeJogo(Jogo *j, int resultado);
void processarTurno(Jogo *j, int tecla, int *resultado);
int novaPartida(Jogo *j);

/*void iniciarJogo(void);*/

int main(void){

    Tela telaAtual = TELA_MENU;
    int tecla;
    int resultado = EM_ANDAMENTO;
    int erroMapa = 0;
    Jogo jogo;


    if (carregarMapa(mapas[mapaAtual], &jogo) == 0) {
        //Se o mapa não foi carregado corretamente, exibe uma mensagem de erro.
        printf("Erro ao carregar %s: %s\n", mapas[mapaAtual], jogo.mensagem);

        return 1;
    }
    InitWindow(larguraJanela(&jogo), alturaJanela(&jogo), "Expedicao na Ilha dos Algoritmos");
    centralizaJanela(&jogo); // Centraliza a janela na tela do monitor atual
    SetTargetFPS(60);
    SetExitKey(KEY_NULL); // Desabilita a tecla de saída padrão (ESC)
    carregarVisual(); // Inicializa a fonte
    carregarSons(); // Incializa os Sons

    // Loop principal do jogo
    while (!WindowShouldClose() && telaAtual != TELA_SAIR){

        //Lê a tecla pressionada
        tecla = GetKeyPressed();

        //Verifica a tela atual e realiza as ações correspondentes
        switch (telaAtual) {
            case TELA_MENU:
                if (tecla == KEY_ONE) { 
                    telaAtual = TELA_SELECAO_MAPA; // Vai para a tela de seleção de mapa  
                } else if (tecla == KEY_TWO) {
                    telaAtual = TELA_INSTRUCOES; // Vai para a tela de instruções
                } else if (tecla == KEY_THREE || tecla == KEY_Q) { // Tecla '3' ou 'Q' pressionada
                    telaAtual = TELA_SAIR; // Sai do jogo
                }
                break;

            case TELA_SELECAO_MAPA:
                if (tecla == KEY_M) {
                    telaAtual = TELA_MENU; // Volta para o menu
                } else {
                    for (int i = 0; i < quantidadeMapas; i++){
                        int teclaMapa = KEY_ONE + i; // Calcula a tecla correspondente ao mapa (KEY_ONE, KEY_TWO, etc.)

                        if (tecla == teclaMapa) {
                            mapaAtual = i; // Atualiza o mapa atual
                            if (novaPartida(&jogo)) {
                                resultado = EM_ANDAMENTO;
                                telaAtual = TELA_JOGO; // Vai para a tela de jogo
                            } else {
                                erroMapa = 1; // Sinaliza que houve um erro ao carregar o mapa
                                telaAtual = TELA_SAIR; // Sai do jogo se não conseguir carregar o mapa
                            }
                            break; // Sai do loop após selecionar o mapa
                        }
                    }   
                }
                break;

            case TELA_INSTRUCOES:
                if (tecla == KEY_M) { // Tecla 'M' pressionada
                    telaAtual = TELA_MENU; // Volta para o menu
                }
                break;

            case TELA_JOGO:
                if (tecla == KEY_Q ){
                    resultado = DESISTENCIA;
                } 
                else if (tecla !=0){
                    processarTurno(&jogo, tecla, &resultado);
                }
                if (resultado != EM_ANDAMENTO) {
                    finalizarEventoEspecial(&jogo); // Garante que o evento especial seja finalizado ao final do jogo
                    telaAtual = TELA_FIM; // Vai para a tela de fim de jogo
                }
                break;

            case TELA_FIM:
                if (tecla == KEY_R){
                    if (novaPartida(&jogo)) {
                        resultado = EM_ANDAMENTO;
                        telaAtual = TELA_JOGO;
                    }else{
                        erroMapa = 1; // Sinaliza que houve um erro ao carregar o mapa
                        telaAtual = TELA_SAIR; // Sai do jogo se não conseguir carregar o mapa
                    }    
                }else if (tecla == KEY_M){ 
                    telaAtual = TELA_MENU; // Volta ao Menu Inicial
                } 
                else if (tecla == KEY_Q) { 
                    telaAtual = TELA_SAIR; // Sai do jogo
                }
                break;

            default:
                break;
        }

        // Atualiza o evento especial se estiver ativo
        if (jogo.eventoEspecialAtivo)
            atualizarEventoEspecial(&jogo);

        // Desenha a tela principal do jogo
        BeginDrawing();
        ClearBackground(COR_FUNDO);

        if (telaAtual == TELA_MENU) {
            showMainMenu();
        } else if (telaAtual == TELA_SELECAO_MAPA) {
            showMapSelection();
        } else if (telaAtual == TELA_INSTRUCOES) {
            showInstructions();
        } else if (telaAtual == TELA_JOGO) {
            desenharJogo(&jogo);
        } else if (telaAtual == TELA_FIM) {
            desenharFimDeJogo(&jogo, resultado);
        }
        EndDrawing();
    }

    liberarSons(); // Fecha o som
    liberarVisual(); // Fecha a fonte
    CloseWindow(); // Fecha a janela e limpa recursos
    
    //Mensagem de erro caso o mapa não tenha sido carregado corretamente
    if (erroMapa) {
        printf("Erro ao carregar %s: %s\n", mapas[mapaAtual], jogo.mensagem);

        return 1;
    }
    return 0;
}

void showMainMenu(void) {
    escreverCentro("Expedicao na Ilha dos Algoritmos", 80, 32, COR_TITULO);
    escreverCentro("1. Iniciar Jogo", 180, 24, COR_TEXTO);
    escreverCentro("2. Como Jogar", 220, 24, COR_TEXTO);
    escreverCentro("3. Sair", 260, 24, COR_TEXTO);
}

void showMapSelection(void) {
    int i;

    escreverCentro("Selecao de Mapa", 80, 32, COR_TITULO);
    for (i = 0; i < quantidadeMapas; i++) {
        escreverCentro(TextFormat("%d. %s", i + 1, mapasTitulos[i]), 180 + i * 40, 24, COR_TEXTO);
    }
    escrever("Pressione o numero do mapa desejado", 40, 300, 20, COR_DICA);
    escrever("ou M para voltar ao menu...", 40, 320, 20, COR_DICA);
}

void showInstructions(void) {
    escreverCentro("Como Jogar", 40, 32, COR_TITULO);
    escrever("Mover:",     60, 100, 20, COR_TITULO);
    escrever("W ou Seta Cima",      60, 130, 18, COR_TEXTO);   escrever("A ou Seta Esquerda", 320, 130, 18, COR_TEXTO);
    escrever("S ou Seta Baixo",     60, 155, 18, COR_TEXTO);   escrever("D ou Seta Direita",  320, 155, 18, COR_TEXTO);
    escrever("Objetivo:",  60, 195, 20, COR_TITULO);
    escrever("Colete os cristais e chegue a saida", 60, 225, 18, COR_TEXTO);
    escrever("antes de a energia acabar.",          60, 250, 18, COR_TEXTO);
    escrever("Cada passo gasta 1 de energia.",      60, 275, 18, COR_TEXTO);
    escrever("Q durante o jogo: desistir",          60, 315, 18, COR_TEXTO);
    escreverCentro("Pressione M para voltar ao menu", 390, 18, COR_DICA);
}

void desenharFimDeJogo(Jogo *j, int resultado){
    int y = MARGEM + 20;

    // Resultado da partida
    if (resultado == VITORIA) {
        escreverCentro("VITORIA! Voce escapou da ilha.", y, 28, DARKGREEN);
    } else if (resultado == DERROTA) {
        escreverCentro("DERROTA - sua energia acabou.", y, 28, MAROON);
    } else {
        escreverCentro("DESISTENCIA - voce abandonou a expedicao.", y, 24, DARKBLUE);
    }

    // Resumo
    escrever(TextFormat("Cristais: %d (min: %d)", (*j).cristais, (*j).minimoCristais),
             MARGEM, y + 60, 20, COR_TEXTO);
    escrever(TextFormat("Turnos: %d", (*j).turnos), MARGEM, y + 90, 20, COR_TEXTO);
    escrever(TextFormat("Energia: %d", (*j).energia), MARGEM, y + 120, 20, COR_TEXTO);

    // Menu
    escrever("[R] Jogar novamente   [M]Menu Inicial    [Q] Sair", MARGEM, y + 180, 20, COR_DESTAQUE);
}

void processarTurno(Jogo *j, int tecla, int *resultado){
    j->mensagem[0] = '\0'; // Limpa a mensagem
    // Verifica se o movimento é válido diminui energia e processa o turno
    if (movimentoValido(j, tecla)){
        moverJogador(&j->linhaJ, &j->colunaJ, tecla);
        j->energia--; // Reduz a energia do jogador a cada movimento
        j->turnos++; // Incrementa o número de turnos
        tocarSom(SOM_PASSO);
        processarCasa(j);
        //Define vitoria ou derrota
        if(chegouNaSaida(j) == VITORIA){
            *resultado = VITORIA;
        }
        if ((*resultado) == EM_ANDAMENTO && j->energia<=0){
            *resultado = DERROTA;
        }
    }
    // Se o movimento não for válido, atualiza a mensagem de erro
    else{
        strcpy(j->mensagem, "Movimento invalido!"); 
        tocarSom(SOM_INVALIDO);
    }
}

int novaPartida(Jogo *j){

    // Erro ao carregar o mapa
    if (!carregarMapa(mapas[mapaAtual], j)){
        return 0; 
    }
    
    SetWindowSize(larguraJanela(j), alturaJanela(j)); // Ajusta o tamanho da janela para o tamanho do mapa selecionado
    centralizaJanela(j); // Centraliza a janela na tela do monitor atual

    j->cristais = 0; // Reinicia a contagem de cristais
    j->turnos = 0; // Reinicia a contagem de turnos
    j->mensagem[0] = '\0'; // Limpa a mensagem
    return 1; // Mapa carregado com sucesso
}