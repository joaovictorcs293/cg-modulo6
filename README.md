# Computação Gráfica - Híbrido

# Esfera com Trajetória em OpenGL

Projeto em C++ com OpenGL que mostra uma esfera em uma cena 3D com fundo branco.

## Funcionalidades

- Câmera em primeira pessoa.
- Esfera 3D.
- Adição de pontos de trajetória.
- Movimento cíclico da esfera entre os pontos.

## Controles

- `W A S D` — mover a câmera
- `Mouse` — olhar ao redor
- `Scroll` — zoom
- `P` — adicionar ponto de trajetória
- `ESPAÇO` — pausar/continuar movimento
- `C` — limpar trajetória
- `ESC` — sair

## Como funciona

Ao apertar `P`, um ponto é salvo em uma lista.  
A esfera segue esses pontos em sequência.  
Quando chega no último ponto, volta para o primeiro.

## Arquivos

```txt
main.cpp
Camera.h