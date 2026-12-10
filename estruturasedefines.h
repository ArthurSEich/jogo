#ifndef ESTRUTURASEDEFINES_H
#define ESTRUTURASEDEFINES_H

#define LARGURA 600
#define ALTURA 600
#define TAMANHOMAPA 30
#define RATIO (LARGURA / TAMANHOMAPA)
#define AR ' '

#define tamanhoplacar 10

#include "raylib.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

typedef struct
{
    char mapa[TAMANHOMAPA][TAMANHOMAPA];
} MAPA;
typedef struct
{
    int x;
    int y;
} PLAYER;

typedef struct
{
    char nome[21];
    int tempo;
} TIPO_PLACAR;
// Main
int lermapa(int nivel, PLAYER *player, MAPA *mapa, Vector3 **inimigos, int *numeroinimigos);
void scenemaneger(PLAYER *player, MAPA *mapa, int *nivel, Vector3 **inimigos, int *numeroinimigos);
void setup();
void desenho(MAPA mapa, PLAYER player, int numerodeinimigos, Vector3 *inimigos, int tempo);
void Debug(int opcao, PLAYER player);
// movimento
PLAYER movimento(PLAYER player, MAPA mapa);
PLAYER movimentovertical(PLAYER player, MAPA mapa);

void conversordetempo(char *saida, int tempo);

int iainimigos(Vector3 *inimigos, int numero, MAPA mapa);
int colisaocominimigo(Rectangle player, Vector3 *inimigos, int numero);

int menuinicial();
int menudepausa();
int telaplacar(int tempo);
int telavitoria(int tempo);
int telamorte(int tempo);

void ordenarrank(TIPO_PLACAR jogador);
#endif