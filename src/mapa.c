#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include "visual.h"
#include "jogo.h"

/* Le o arquivo do mapa, valida e preenche a struct Jogo.
 Retorna 1 se deu certo; 0 se houve erro (o motivo fica em j->mensagem).*/

// Função realiza a confecção do mapa 
int carregarMapa(const char *nomeArquivo, Jogo *j){
    FILE *arquivo;
    char linha[128];   // Maior que MAX_COLUNAS: linha comprida demais eh detectada
    int i, c, tamanho;
    int qtdP = 0, qtdS = 0, totalCristais = 0;
    char simbolo;

    // Zera a struct inteira: cristais, turnos e mensagem
    memset(j, 0, sizeof(*j));
    j->linhaJ = -1;
    j->colunaJ = -1;

    // Abrir o arquivo
    arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        snprintf(j->mensagem, TAM_MSG, "arquivo nao encontrado");
        return 0;
    }

    // Linha 1: dimensoes (fgets + sscanf evita o problema do '\n' no buffer)
    if (fgets(linha, sizeof(linha), arquivo) == NULL ||
        sscanf(linha, "%d %d", &j->linhas, &j->colunas) != 2) {
        snprintf(j->mensagem, TAM_MSG, "linha 1 deve conter: linhas colunas");
        fclose(arquivo);
        return 0;
    }
    if (j->linhas < MIN_LINHAS || j->linhas > MAX_LINHAS ||
        j->colunas < MIN_COLUNAS || j->colunas > MAX_COLUNAS) {
        snprintf(j->mensagem, TAM_MSG, "dimensoes %dx%d fora do limite (%dx%d a %dx%d)",
                 j->linhas, j->colunas, MIN_LINHAS, MIN_COLUNAS, MAX_LINHAS, MAX_COLUNAS);
        fclose(arquivo);
        return 0;
    }

    // Linha 2: energia inicial e minimo de cristais
    if (fgets(linha, sizeof(linha), arquivo) == NULL ||
        sscanf(linha, "%d %d", &j->energia, &j->minimoCristais) != 2) {
        snprintf(j->mensagem, TAM_MSG, "linha 2 deve conter: energia minimoCristais");
        fclose(arquivo);
        return 0;
    }
    if (j->energia <= 0 || j->minimoCristais < 0) {
        snprintf(j->mensagem, TAM_MSG, "energia deve ser > 0 e minimo de cristais >= 0");
        fclose(arquivo);
        return 0;
    }

    // Linhas do mapa
    for (i = 0; i < j->linhas; i++) {
        if (fgets(linha, sizeof(linha), arquivo) == NULL) {
            snprintf(j->mensagem, TAM_MSG, "faltam linhas no mapa: lidas %d de %d", i, j->linhas);
            fclose(arquivo);
            return 0;
        }

        linha[strcspn(linha, "\r\n")] = '\0';   // Remove \n e \r (arquivos do Windows)
        tamanho = (int)strlen(linha);
        if (tamanho != j->colunas) {
            snprintf(j->mensagem, TAM_MSG, "linha %d do mapa tem %d colunas, esperado %d",
                     i + 1, tamanho, j->colunas);
            fclose(arquivo);
            return 0;
        }

        for (c = 0; c < j->colunas; c++) {
            simbolo = linha[c];

            // Simbolo fora da tabela
            if (strchr(".#CRAESP", simbolo) == NULL) {
                snprintf(j->mensagem, TAM_MSG, "simbolo invalido '%c' na linha %d do mapa",
                         simbolo, i + 1);
                fclose(arquivo);
                return 0;
            }

            if (simbolo == 'P') {
                qtdP++;
                j->linhaJ = i; // Guarda a posicao inicial
                j->colunaJ = c;
                simbolo = '.'; // A casa do P vira caminho livre
            } else if (simbolo == 'S') {
                qtdS++;
            } else if (simbolo == 'C') {
                totalCristais++;
            }
            j->mapa[i][c] = simbolo;
        }
    }
    fclose(arquivo);

    // Validacoes que dependem do mapa inteiro
    if (qtdP != 1) {
        snprintf(j->mensagem, TAM_MSG, "o mapa precisa de exatamente um P (encontrados: %d)", qtdP);
        return 0;
    }
    if (qtdS != 1) {
        snprintf(j->mensagem, TAM_MSG, "o mapa precisa de exatamente um S (encontrados: %d)", qtdS);
        return 0;
    }
    if (j->minimoCristais > totalCristais) {
        snprintf(j->mensagem, TAM_MSG, "minimo de cristais (%d) maior que o total do mapa (%d)",
                 j->minimoCristais, totalCristais);
        return 0;
    }
    return 1;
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

// Largura da janela calculada a partir do mapa.
int larguraJanela(Jogo *j){
    int largura = MARGEM + j->colunas * TAM_CASA + MARGEM;
    if (largura < LARGURA_MINIMA) {   // mapa estreito: garante espaco para os textos
        largura = LARGURA_MINIMA;
    }
    return largura;
}

// Altura da janela: mapa + painel de estado.
int alturaJanela(Jogo *j){
    int altura = MARGEM + j->linhas * TAM_CASA + ALTURA_PAINEL + MARGEM;
    if (altura < ALTURA_MINIMA) {
        altura = ALTURA_MINIMA;
    }
    return altura;
}

// Escreve um texto centralizado dentro de uma casa.
static void escreverNaCasa(const char *texto, int x, int y, Color cor){
    int largura = larguraTexto(texto, 20);
    escrever(texto, x + (TAM_CASA - largura) / 2, y + (TAM_CASA - 20) / 2, 20, cor);
}

// Converte um simbolo da matriz em forma + cor.
static void desenharCasa(char simbolo, int x, int y){
    int lado = TAM_CASA - 2;   // deixa uma linha entre as casas

    // Piso em todas as casas; o icone(imagen) sobrepoem a casa
    DrawRectangle(x, y, lado, lado, LIGHTGRAY);

    switch (simbolo) {
        case '#':
            if (!desenharIcone(ICONE_PAREDE, x, y, lado)) {
                DrawRectangle(x, y, lado, lado, DARKGRAY);
            }
            break;
        case 'C':
            if (!desenharIcone(ICONE_CRISTAL, x, y, lado)) {
                DrawCircle(x + TAM_CASA / 2, y + TAM_CASA / 2, TAM_CASA / 3, GOLD);
            }
            break;
        case 'R':
            if (!desenharIcone(ICONE_RECUPERACAO, x, y, lado)) {
                DrawRectangle(x, y, lado, lado, DARKGREEN);
                escreverNaCasa("+", x, y, WHITE);
            }
            break;
        case 'A':
            if (!desenharIcone(ICONE_ARMADILHA, x, y, lado)) {
                DrawRectangle(x, y, lado, lado, RED);
                escreverNaCasa("!", x, y, WHITE);
            }
            break;
        case 'E':
            if (!desenharIcone(ICONE_EVENTO, x, y, lado)) {
                DrawRectangle(x, y, lado, lado, PURPLE);
                escreverNaCasa("?", x, y, WHITE);
            }
            break;
        case 'S':
            if (!desenharIcone(ICONE_SAIDA, x, y, lado)) {
                DrawRectangle(x, y, lado, lado, BLUE);
                escreverNaCasa("S", x, y, WHITE);
            }
            break;
        default:   // Piso
            break;
    }
}
/* Desenha o mapa, o jogador por cima e o painel de estado.
 Nao chama BeginDrawing/EndDrawing e quem faz isso eh a main.*/

// Função para indicar legenda do Jogo
static int itemLegenda(Icone icone, const char *letra, const char *nome, int x, int y){
    if(!desenharIcone(icone, x, y, 18)){
        escrever(letra, x + 4, y, 16, COR_TEXTO); //Se não apresentar imagem mostra legenda de letras
    }
    escrever(nome, x + 22, y + 1, 16, COR_DICA);
    return x + 22 + larguraTexto(nome, 16) + 16;
}

// Tela do Jogo
void desenharJogo(Jogo *j){
    int i, c, x, y, yPainel;
    int xMapa = (GetScreenWidth() - j->colunas * TAM_CASA) / 2; // Realiza centralização de objetos 

    // O mapa, casa por casa
    for (i = 0; i < j->linhas; i++) {
        for (c = 0; c < j->colunas; c++) {
            x = xMapa + c * TAM_CASA;
            y = MARGEM  + i * TAM_CASA;
            desenharCasa(j->mapa[i][c], x, y);
        }
    }

    // O jogador POR CIMA, sem alterar a matriz
    x = xMapa + j->colunaJ * TAM_CASA;      // Calcula a posição do jogador 
    y = MARGEM + j->linhaJ * TAM_CASA;
    if (!desenharIcone(ICONE_JOGADOR, x, y, TAM_CASA - 2)) {   // Desenha
        DrawRectangle(x, y, TAM_CASA - 2, TAM_CASA - 2, MAGENTA);
        escreverNaCasa("P", x, y, WHITE);
    }

    // Painel de estado abaixo do mapa
    yPainel = MARGEM + j->linhas * TAM_CASA + 10;
    escreverCentro(TextFormat("Energia: %d   Cristais: %d/%d   Turnos: %d",
                        j->energia, j->cristais, j->minimoCristais, j->turnos),
             yPainel, 20, COR_TEXTO);
    escrever(j->mensagem, MARGEM, yPainel + 26, 20, MAROON);
    escrever("Setas ou WASD: mover   Q: desistir", MARGEM, yPainel + 56, 16, COR_DICA);
    x = MARGEM;
    x = itemLegenda(ICONE_JOGADOR, "P", "Jogador", x, yPainel + 80); // Cada chamada desenha um item e
    x = itemLegenda(ICONE_PAREDE,  "#", "Parede",  x, yPainel + 80); // devolve onde o proximo começa
    x = itemLegenda(ICONE_CRISTAL, "C", "Cristal", x, yPainel + 80);
    x = itemLegenda(ICONE_SAIDA,   "S", "Saida",   x, yPainel + 80);
    x = MARGEM;
    x = itemLegenda(ICONE_RECUPERACAO, "R", "+Energia",  x, yPainel + 104);
    x = itemLegenda(ICONE_ARMADILHA,   "A", "Armadilha", x, yPainel + 104);
    x = itemLegenda(ICONE_EVENTO,      "E", "Evento",    x, yPainel + 104);
}
