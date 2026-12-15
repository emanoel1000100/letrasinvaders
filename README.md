# Letras Invasoras

Jogo educativo 2D de digitação inspirado em Space Invaders, desenvolvido em C com SDL2 para Linux. O objetivo é praticar o teclado com as duas mãos, destruindo asteroides por meio da digitação correta.

## Como jogar

Digite a letra indicada na tela para travar a mira no asteroide correspondente. Em seguida, pressione **F** para disparar. Quando a letra solicitada for F, pressione F duas vezes: uma para mirar e outra para atirar.

| Fase | Objetivo |
| --- | --- |
| 1 | Destruir 15 asteroides usando as teclas A, S, D, F e G. |
| 2 | Destruir 26 asteroides, percorrendo todas as letras de A a Z. |
| 3 | Completar 8 palavras sorteadas, usando ambas as mãos. Cada letra exige um disparo. |

Cinco erros na mesma letra reiniciam a fase atual. O contador de erros por letra é zerado ao destruir o asteroide correto. Nas fases 2 e 3, se qualquer asteroide alcançar a altura da nave, a fase atual também será reiniciada. Na fase 1, não há derrota por avanço dos asteroides.

## Controles

| Tecla | Ação |
| --- | --- |
| A–Z | Digitar a letra solicitada |
| F | Disparar após travar a mira |
| Espaço | Pausar ou continuar |
| Tab | Alternar modo fácil |
| F1 | Reiniciar o jogo |
| F2 | Ativar ou desativar música e efeitos sonoros |
| Esc | Sair |

A configuração de som é mantida ao reiniciar. O modo fácil reduz a velocidade dos asteroides e auxilia na mira.

## Recursos

- Teclado QWERTY com duas cores: verde para a mão esquerda e azul para a direita.
- Duas naves (azul e vermelha), sorteadas no início ou reinício da partida.
- Fundo estrelado com movimento individual, asteroides com crateras e efeitos de partículas.
- Música e efeitos sonoros sintetizados pelo próprio jogo.
- Banco externo de 179 palavras simples sobre clima, veículos e objetos, sem números.

## Instalação e execução

É necessário um compilador C, Make, pkg-config e SDL2 **2.0.18 ou superior**, devido ao uso de `SDL_RenderGeometry`.

No Arch Linux:

```bash
sudo pacman -S --needed base-devel sdl2 pkgconf
```

Na pasta do projeto:

```bash
make clean && make
./letras_invasoras
```

Também é possível usar `make run` para compilar e executar.

## Banco de palavras

O arquivo `palavras.txt` deve permanecer junto ao executável. Cada linha contém uma palavra de 2 a 15 letras maiúsculas de A a Z, sem acentos, espaços ou números. Linhas inválidas e palavras repetidas são ignoradas. São necessárias pelo menos oito palavras válidas. A fase 3 sorteia oito palavras sem repetição durante a fase. É possível editar a lista sem recompilar o jogo.

## Estrutura do projeto

- `src/main.c`: inicialização e laço principal.
- `src/game.c`: regras, tiros, progressão e derrotas.
- `src/levels.c`: fases, sorteio de palavras e asteroides.
- `src/keyboard.c`: teclado e indicações de dedos.
- `src/render.c`, `src/gfx.c`, `src/font.c`, `src/effects.c`: gráficos e efeitos visuais.
- `src/audio.c`: música e efeitos sonoros.
- `include/game.h`: estruturas e declarações compartilhadas.
- `tests/`: testes de interface e áudio.
- `Makefile`: compilação.

## Testes

Para executar os testes de interface com Python 3:

```bash
python3 -m unittest discover -s tests -p 'test_*.py'
```
