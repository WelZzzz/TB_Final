# Expedição na Ilha dos Algoritmos

## Identificação
Projeto educacional desenvolvido para a disciplina de Algoritmos e Programação da Universidade Federal do Rio Grande do Sul (UFRGS).
### Desenvolvedores:
- Wesley ..., cartão ...;
- Fabio Duarte Raupp, cartão 615628.

## Interface e compilação
A biblioteca escolhida para o desenvolvimento da interface gráfica foi a raylib, com o seguinte comando de compilação:
```bash
# No Linux e no WSL
gcc -std=c11 -Wall -Wextra -o jogo *.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# No macOS (Homebrew) - não testado
gcc -std=c11 -Wall -Wextra -o jogo *.c $(pkg-config --cflags --libs raylib)
```

## Como executar
Faça o download do pacote, navegue até a pasta "src" (o jogo carrega os mapas e recursos a partir dali) pelo terminal e execute o comando de compilação (citado na seção anterior) correspondente ao seu sistema operacional. Será gerado o arquivo "jogo", para abrir o jogo basta executá-lo.

O tamanho da janela é calculado de acordo com o tamanho do mapa selecionado, sendo que o tamanho mínimo definido é de 640px de largura e 440px de altura. 

## Controles

| Tela | Tecla | Ação |
|------|-------|------|
| Menu inicial | `1` | vai para a tela de seleção de mapa |
| Menu inicial | `2` | vai para a tela "Como jogar" |
| Menu inicial | `3` ou `Q` | encerra o programa |
| Seleção de mapa | `1`, `2` (um número por mapa) | carrega o mapa daquele número e começa a partida |
| Seleção de mapa | `Q` | volta ao menu inicial |
| Como jogar | `Q` | volta ao menu inicial |
| Jogo | Setas ou `W` `A` `S` `D` | movimenta o jogador |
| Jogo | `Q` |desiste: vai para a tela de fim com o resultado "desistência" |
| Jogo | qualquer outra tecla | conta como movimento inválido: mostra a mensagem, sem gastar energia nem turno |
| Fim de jogo | `R` | começa uma nova partida no mesmo mapa, recarregando-o do arquivo |
| Fim de jogo | `M` | volta ao menu inicial (de onde dá para escolher outro mapa) |
| Fim de jogo | `Q` | encerra o programa |

## Regras e eventos
O jogo é representado por uma grade de casas, cada casa pode ser ocupada por um dos 8 elementos:
1. Jogador - unidade controlada pelo usuário;
2. Piso - casa vazia, pode ser ocupada pelo jogador livremente;
3. Parede - não pode ser ocupada pelo jogador, exibe uma mensagem de movimento inválido caso tente;
4. Energia - recupera 5 pontos de energia ao ser ocupada pelo jogador;
5. Armadilha - remove 4 pontos de energia ao ser ocupada pelo jogador;
6. Evento especial - ao ser ocupada pelo jogador, faz com que a janela do jogo se movimente com um "efeito DVD". A janela se move a uma velocidade de 400 pixels por segundo durante 10 segundos e inverte seu sentido de movimento em x e y ao tocar nos limites horizontais e verticais da tela;
7. Cristal - ao ser ocupado pelo jogador, acrescenta 1 no contador de cristais, necessários para vencer o jogo;
8. Saída - ao passar pela saída, se o jogador tiver coletado o número mínimo de cristais, vence o jogo, senão, o jogo continua.

Regras:
- Cada mapa contém exatamente um jogador, uma saída, uma quantidade mínima de cristais a ser coletada, uma quantidade inicial de energia;
- Um mapa pode conter de 8 a 40 colunas e de 6 a 20 linhas;
- A quantidade total de cristais no mapa não pode ser menor que a quantidade mínima a ser coletada;
- Cada movimento válido do jogador consome 1 ponto de energia e aumenta 1 na contagem de turnos. Movimento inválido não gasta energia nem conta turno;
- Quando a energia chega a 0 e o jogador não venceu, o jogo acaba em derrota;
- Se o jogador chegar na saída com a quantidade mínima de cristais coletados, o jogo acaba em vitória (mesmo que a energia seja 0);
- Ao pisar em um evento especial enquanto o mesmo já estiver ativo, reseta a duração;
- A energia nunca fica negativa;
- Cada cristal, evento especial, armadilha e energia pode ser ativado apenas uma vez, depois vira piso;
- Desistir leva à tela de fim. 

## Mapas
## Organização do código
## Divisão de responsabilidades
## Extensões
## Testes
## Limitações conhecidas