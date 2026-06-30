# Base Defense

Trabalho de C++. E um jogo 2D onde voce controla um soldado que defende uma base
no meio do mapa. Os inimigos vao aparecendo nas bordas, andam ate a base e ficam
atirando em voce. Da pra andar pelo mapa, atirar e pegar a municao que os inimigos
largam quando morrem. Pra ganhar tem que aguentar 2 minutos sem deixar a base ser
destruida.

Fizemos usando a biblioteca SFML.

## Video do jogo rodando

https://youtu.be/lHbUqA1Yaqc

## Controles

- Botao direito do mouse -> o heroi anda ate onde clicou
- Q -> atira na direcao do mouse
- P -> pausa
- R -> reinicia (quando ganha ou perde)
- Esc -> sai

## O que o jogo tem

- heroi com vida (maximo 100) e municao limitada
- o heroi anda clicando com o botao direito
- atira com Q, e o tiro tem um alcance maximo
- os inimigos nascem nas bordas de tempos em tempos (e vai diminuindo o tempo pra
  ficar mais dificil)
- inimigo anda ate o centro da base e atira no heroi
- os tiros batem no heroi, no inimigo ou na base
- a base tem uma estrutura e vai regenerando devagar
- quando o inimigo morre ele larga municao no chao, que some depois de um tempo se
  voce nao pegar
- o jogo acaba se voce aguentar o tempo (vitoria) ou se a base for destruida (derrota)

Coisas extras que fizemos alem do basico:
- 3 tipos de inimigo: normal, rapido e tanque (cada um com vida e velocidade diferente)
- a dificuldade vai aumentando com o tempo
- pause e opcao de reiniciar
- se o inimigo chega colado na base ele comeca a bater nela direto

## Conceitos da materia que usamos

- Lista encadeada: usamos pra guardar os inimigos, os tiros e as municoes, porque
  essas coisas ficam sendo criadas e removidas o tempo todo. Fizemos uma lista pra
  cada tipo, no arquivo Estruturas.hpp
- Fila: tambem ta no Estruturas.hpp, usamos como fila de spawn. Quando comeca uma
  onda a gente vai colocando os inimigos na fila e depois tira um de cada vez
- Classes: cada coisa do jogo tem a sua classe (Heroi, Inimigo, Projetil, Base,
  Municao e o Jogo que controla tudo)
- O projeto ta separado em varios arquivos (os .hpp na pasta include e os .cpp na src)

## Como compilar e rodar

Precisa ter a SFML instalada no PC.

No Linux:

    sudo apt install libsfml-dev
    make
    ./base-defense

No Windows com o MSYS2 (terminal MINGW64):

    pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make mingw-w64-x86_64-sfml
    mingw32-make
    ./base-defense

Tem um CMakeLists.txt tambem se quiser usar o cmake.

## Pastas

- include -> os cabecalhos (.hpp)
- src -> o codigo (.cpp)
- assets -> a fonte usada pra escrever o texto na tela
