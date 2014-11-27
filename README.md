# Tetris em C++

Clone do classico jogo Tetris feito em C++ com a API do Windows.

## Sobre o projeto

Depois de ter feito o Snake quis tentar um jogo mais desafiador. O Tetris foi bem mais complicado por causa das 7 pecas diferentes, a rotacao e a logica de limpar linhas. Foi o projeto onde mais aprendi sobre logica de programacao ate entao.

## Como jogar

- Seta esquerda e direita para mover a peca
- Seta cima para girar a peca
- Seta baixo para acelerar a queda
- O jogo vai ficando mais rapido conforme voce limpa linhas
- Cada linha limpa vale 100 pontos

## Pecas disponiveis

Todas as 7 pecas classicas do Tetris: I, J, L, O, S, T e Z, cada uma com sua cor original.

## Como compilar

Precisa do Dev-C++ ou MinGW instalado.

No Dev-C++ abra o `main.cpp` como projeto Win32 e compile.

Ou pelo terminal:
```
g++ -o Tetris.exe main.cpp -lgdi32 -luser32 -mwindows
```

Ou use o `build.bat` incluido.

## Tecnologias usadas

- C++
- Win32 API
- Double Buffering para animacao sem piscadas

## O que aprendi

Aprendi a representar as pecas em matrizes 4x4, como fazer a rotacao de uma matriz, detectar colisoes e limpar linhas completas. Tambem usei double buffering de novo mas entendi melhor como funciona.

---

Autor: Douglas Machado
