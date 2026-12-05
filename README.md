# Expedição na Ilha dos Algoritmos

## Identificação
Projeto educacional desenvolvido para a disciplina de Algoritmos e Programação da Universidade Federal do Rio Grande do Sul (UFRGS).
### Desenvolvedores:
- Wesley Brito, cartão 614682;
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
| Seleção de mapa | `M` | volta ao menu inicial |
| Como jogar | `M` | volta ao menu inicial |
| Jogo | Setas ou `W` `A` `S` `D` | movimenta o jogador |
| Jogo | `Q` | desiste: vai para a tela de fim com o resultado "desistência" |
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
Os mapas ficam na pasta `mapas/`, em arquivos de texto. Formato do arquivo:
- linha 1: (quantidade inteira de linhas) e (quantidade inteira de colunas);
- linha 2: (quantidade inteira inicial de energia) e (quantidade inteira mínima de cristais a serem coletados);
- demais linhas: o desenho do mapa, onde cada caractere é uma casa:

| Caractere | Casa |
|-----------|------|
| # | Parede |
| . | Piso |
| P | Jogador |
| A | Armadilha |
| E | Evento especial |
| R | Energia |
| C | Cristal |
| S | Saída |

Os nomes dos arquivos são fixos no código. O jogador escolhe o mapa na tela de seleção de mapas, ao selecionar "Iniciar Jogo" no menu inicial.

### Mapas incluídos
- `mapa1.txt`: mapa fornecido no enunciado do projeto. Possui 8 linhas x 16 colunas, 35 de energia inicial, 3 cristais no mínimo;
- `mapa2.txt`: mapa desenvolvido pelos autores. Possui 20 linhas x 40 colunas, 165 de energia inicial, 5 cristais no mínimo. 

#### Possível caminho de vitória para o mapa 2
Sequência de movimentos desde o início da partida: 
W = cima, A = esquerda, S = baixo, D = Direita.
```
DDDDDDDDDDSDSDDWDDSDDDDWWWWWSSSSSASSDSWAAASSSDDSDSWAWAASSWWWAAAWWSSAAWWAAAWWSSAAAADDDDDDDSSAAAAAAAASSWWAWWSSASSSAAWSAAWAADDSDDDDWWWAAAAAAAAWWDDDDDAAAAASSDDDDDDDWWWWWWWW
```

Placar final:

- Cristais coletados: 5
- Turnos: 168
- Energia restante: 12

## Organização do código
O código fica em `src/`, dividido em módulos:

| Arquivo | Responsabilidade | Funções principais |
|---------|------------------|--------------------|
| `main.c` | Contém o laço principal e controla qual tela está ativa. Também desenha as telas de menu, seleção de mapa, instruções e fim de jogo. Além disso, processa cada passo do jogador. | `main`, `processarTurno`, `novaPartida`, `showMainMenu`, `showMapSelection`, `showInstructions`, `desenharFimDeJogo` |
| `mapa.c` | Lê o arquivo de mapa, carrega seu conteúdo e verifica se é válido. Calcula as dimensões da janela com base no tamanho do mapa e centraliza. Também desenha o estado atual do jogo. | `carregarMapa`, `desenharJogo`, `larguraJanela`, `alturaJanela`, `centralizaJanela` |
| `eventos.c` | Processa casa em que o jogador pisa, aplicando seu efeito e atualizando a matriz do mapa, verifica se ele chegou à saída e controla o evento especial. | `processarCasa`, `chegouNaSaida`, `iniciarEventoEspecial`, `atualizarEventoEspecial`, `finalizarEventoEspecial` |
| `jogador.c` | Valida o comando de movimento do jogador e atualiza sua posição no mapa. | `moverJogador`, `movimentoValido` |
| `visual.c` / `visual.h` | Carrega e descarrega os recursos visuais do jogo: fonte, ícones e funções de desenho de texto, para o resto do código não precisar chamar a Raylib diretamente. | `carregarVisual`, `escrever`, `escreverCentro` |
| `som.c` / `som.h` | Carrega e descarrega os áudios de efeito e os toca quando acontece uma ação. | `carregarSons`, `tocarSom` |
| `jogo.h` | Define a struct que guarda o estado da partida, as constantes do jogo e os protótipos de funções. | (sem funções) |

## Divisão de responsabilidades

**Wesley Brito:**
- Criação do repositório com estrutura inicial de arquivos.
- Implementação do main e desenvolvimento da lógica do laço principal do jogo.
- Funções de leitura e validação de mapa.
- Implementação da parte visual: desenho das telas, a fonte personalizada, os ícones de cada elemento do mapa e as cores da interface.
- Adição dos sons de efeito ao jogo.

**Fabio Duarte Raupp:**
- Implementação das funções de movimento do jogador e processamento de casas do mapa.
- Implementação e melhorias do evento especial.
- Melhoria da legenda (inclusão de ícones) e centralização da janela.
- Criação do mapa 2 do jogo e o sistema de seleção de mapa no menu.
- Reorganização final dos arquivos, redistribuição de funções por arquivo e remoção de código não utilizado.
- Escrita do README do projeto.

**Em conjunto:**
- Definição dos valores das constantes do jogo em jogo.h.
- Teste do jogo e de ambos os mapas.
- Revisão do código.

## Extensões

- **Múltiplos mapas:** o menu inicial leva a uma tela de seleção, onde o jogador escolhe entre os mapas disponíveis. Para adicionar um mapa basta adicionar o arquivo .txt com o formato correto na pasta "mapas", incluir seu caminho no vetor `mapas` e seu texto a ser exibido na tela de seleção no vetor `mapasTitulos`, ambos em `main.c` (os vetores funcionam de forma paralela, ou seja, os índices dos valores correspondentes a um mesmo mapa devem ser iguais).
- **Ícones e fonte personalizada:** cada elemento do mapa é desenhado com uma imagem (arquivos em `src/recursos/imagens/`), e o texto usa a fonte Bungee, que vem com licença livre (OFL), cujo arquivo está em `src/recursos/fontes/`. A legenda da tela explica o significado de cada ícone.
- **Sons:** o jogo toca um efeito ao pisar em um cristal, armadilha, evento especial, energia, ao se movimentar de forma válida e ao tentar se movimentar de forma inválida. Se o computador não tiver dispositivo de áudio ou os arquivos não carregarem corretamente, o jogo funciona normalmente, sem som.
- **Janela centralizada:** ao iniciar uma partida, a janela é redimensionada de acordo com o tamanho do mapa escolhido, e é centralizada no monitor atual retornado pela função GetCurrentMonitor da raylib.
- **Tela de instruções ("Como jogar"):** mostra quais os comandos válidos de movimento do jogador e o objetivo do jogo.

## Testes

Testes executados em WSL Ubuntu, com os mapas `mapa1.txt` e `mapa2.txt`.

| Caso | Ação | Resultado obtido |
|------|------|------------------|
| Carregamento do mapa | iniciar o jogo e escolher um mapa | o mapa do arquivo aparece corretamente na tela |
| Arquivo ausente | renomear `mapa1.txt` e iniciar o jogo | programa encerra e exibe a mensagem "Erro ao carregar ../mapas/mapa1.txt: arquivo nao encontrado" no terminal |
| Arquivo malformado | usar uma cópia do mapa com linha curta, símbolo inválido ou dois `P` | programa encerra e exibe a mensagem "Erro ao carregar ../mapas/mapa1.txt: linha 1 do mapa tem 15 colunas, esperado 16" ou "Erro ao carregar ../mapas/mapa1.txt: simbolo invalido 'o' na linha 1 do mapa" ou "Erro ao carregar ../mapas/mapa1.txt: o mapa precisa de exatamente um P (encontrados: 2)" no terminal |
| Movimento bloqueado | tentar entrar em `#` | posição, energia e turnos não mudam; aparece "Movimento invalido!" e toca o som de movimento inválido |
| Limite | tentar sair do mapa | posição, energia e turnos não mudam; aparece "Movimento invalido!" e toca o som de movimento inválido |
| Coleta | entrar em `C` | cristais aumentam em 1; exibe a mensagem "Cristal coletado (coletados/mínimo exigido)"; a casa vira piso e toca o som de cristal coletado |
| Evento positivo | entrar em `R` | energia aumenta em 5; aparece a mensagem "Fonte de energia encontrada! Energia atual: (quantidade)" e toca o som de recuperação |
| Evento negativo | entrar em `A` | energia diminui em 4 (sem ficar negativa); aparece a mensagem "Armadilha! Energia perdida. Energia atual: (quantidade)" e toca o som de armadilha |
| Evento especial | entrar em `E` | exibe a mensagem "Tremor! A janela fugiu do controle!"; a janela se move por 10 segundos a uma velocidade de 400 pixels por segundo e depois volta à posição inicial |
| Evento consumido | voltar à casa de um evento já usado | nenhum efeito novo |
| Saída sem requisito | entrar em `S` com poucos cristais | a partida continua; aparece "Cristais insuficientes! (coletados/mínimo exigido)" |
| Vitória | chegar a `S` com cristais suficientes | a tela de fim mostra a mensagem "Vitoria! Voce escapou da ilha."; mostra a quantidade de cristais coletados, a quantidade de turnos e a energia final; exibe os botões para jogar novamente (R), voltar ao menu inicial (M) e sair (Q) |
| Derrota | gastar a energia até zero | a tela de fim mostra a mensagem "Derrota - sua energia acabou."; mostra a quantidade de cristais coletados, a quantidade de turnos e a energia final; exibe os botões para jogar novamente (R), voltar ao menu inicial (M) e sair (Q) |
| Desistência | pressionar `Q` durante o jogo | a tela de fim mostra a mensagem "Desistencia - voce abandonou a expedicao."; mostra a quantidade de cristais coletados, a quantidade de turnos e a energia final; exibe os botões para jogar novamente (R), voltar ao menu inicial (M) e sair (Q) |
| Jogar novamente | pressionar `R` (ou `r`) na tela de fim | nova partida com mapa, energia, cristais e turnos reiniciados |
| Sair | pressionar `Q` (ou `q`) na tela de fim | o programa encerra e a janela fecha normalmente |

## Limitações conhecidas

- **Áudio:** o som depende de um dispositivo de áudio que o sistema consiga abrir. Em WSL é preciso instalar libpulse0, e pode haver delay; o atraso reduz com o comando de configuração de ambiente `PULSE_LATENCY_MSEC=30`.
- **Sem som de vitória e derrota:** não há arquivos de áudio para essas duas situações, então o jogo termina em silêncio.
- **Seleção de mapas:** o limite é de 9 mapas, por causa das teclas de seleção, que vão de 1-9. Além disso, a partir do quarto mapa a lista sobrepõe o texto de dica, que precisaria ser movido para baixo dinâmicamente.
- **Evento especial:** ao final, a janela volta à posição original com um ajuste de 27 pixels em y, que compensa a altura da barra de título da janela e pode variar conforme o sistema operacional.