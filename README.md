# Letras Invasoras V10 — Linux (Arch), C e SDL2

Jogo 2D de digitação inspirado em Space Invaders. Gráficos desenhados em tempo real, sem imagens pesadas.

## Mudanças da V7

- Cinco erros na mesma letra reiniciam no inicio da fase atual. O contador zera ao destruir o meteoro correto.
- Nas fases 2 e 3, qualquer meteoro que atingir a altura da nave reinicia no inicio da fase atual.
- Teclado sem espaco extra entre as maos, mantendo as duas cores.

## Mudanças da V5

- Teclado separado por mão: verde para esquerda e azul para direita.
- Banco externo `palavras.txt`: 194 palavras, sorteadas sem repetição na fase 3. Uma palavra em maiúsculas por linha, sem acentos, usando apenas as teclas da mão esquerda. Mantenha o arquivo junto ao executável.
- Estrelas com brilho suave, deriva lateral e cintilacao menos reta, alem de meteoros com contornos irregulares, crateras e textura procedural.

## Mudanças da V4

- **Fase 3 corrigida:** cada letra da palavra precisa de digitação + F + destruição de um meteoro. Só depois aparece a letra seguinte. A palavra fica verde letra por letra depois de cada disparo bem-sucedido.
- **Meteoros:** de 4 a 8 inimigos simultâneos, sorteados novamente a cada letra, todos com letras e apenas um com a resposta correta. Posições começam abaixo do cabeçalho e da linha de instruções.
- **Naves aleatorias:** 2 designs de nave (azul e vermelha), com cores e formas diferentes, sorteadas no inicio de cada partida/reinicio.
- **Fase 2 expandida:** agora cobre todas as 26 letras A–Z, uma vez por fase (26 alvos), inclusive as teclas da mão direita. O mini teclado agora desenha todas as letras A–Z.
- **Fase 1:** 15 alvos usando A S D F G; **Fase 3:** 8 palavras da mão esquerda (cada letra tem um tiro).

## Instalar no Arch

```bash
sudo pacman -S --needed base-devel sdl2 pkgconf unzip
```

## Compilar e executar

```bash
make clean && make
./letras_invasoras
```

## Controles

- **A–Z:** digitar a letra do meteoro pedido.
- **F:** depois de digitar a letra, atirar no meteoro (para letra F, pressione F duas vezes).
- **Espaço:** pausa. **Tab:** modo fácil. **F1:** reiniciar. **F2:** alternar som (musica e efeitos); a escolha permanece ao reiniciar a partida. **Esc:** sair.

## Arquivos

`src/main.c`, `src/game.c`, `src/levels.c`, `src/keyboard.c`, `src/render.c`, `src/effects.c`, `src/gfx.c`, `src/font.c` e `include/game.h`.
sudo apt update
sudo apt install build-essential wget tar pkg-config libx11-dev libxext-dev libxrandr-dev libxrender-dev

cd ~
wget https://www.libsdl.org/release/SDL2-2.0.20.tar.gz

tar -xzf SDL2-2.0.20.tar.gz
cd SDL2-2.0.20

./configure --prefix="$HOME/sdl2-nova"
make -j2
make install
**Nota:** SDL2 >= 2.0.18 é necessária para desenhar a nave usando `SDL_RenderGeometry`. O SDL2 atual do Arch atende a esse requisito.
