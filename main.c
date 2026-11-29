

// gcc main.c -o meu_jogo.exe -I E:\algoritimos\raylib\raylib-6.2_win64_mingw-w64\raylib-6.2_win64_mingw-w64\include -L E:\algoritimos\raylib\raylib-6.2_win64_mingw-w64\raylib-6.2_win64_mingw-w64\lib -lraylib -lopengl32 -lgdi32 -lwinmm
// cd ..;cd..;cd..;cd algoritimos;cd testejogo1;
//-mwindows
#include "raylib.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include "Menuinicial.c"
#include "inimigos.c"

#define LARGURA 600
#define ALTURA 600
#define TAMANHOMAPA 30
#define RATIO (LARGURA / TAMANHOMAPA)
#define AR 'A'

typedef struct
{
	char mapa[TAMANHOMAPA][TAMANHOMAPA];
} MAPA;
typedef struct
{
	int x;
	int y;
} PLAYER;

void setup();
void desenho(MAPA mapa, PLAYER player, int numerodeinimigos, Vector3 *inimigos);
void Debug(int opcao, PLAYER player);

int lermapa(int nivel, PLAYER *player, MAPA *mapa, Vector3 **inimigos, int *numeroinimigos);

void scenemaneger(PLAYER *player, MAPA *mapa, int nivel, Vector3 **inimigos, int *numeroinimigos);
PLAYER movimento(PLAYER player, MAPA mapa);
PLAYER movimentovertical(PLAYER player, MAPA mapa);

int main()
{

	setup();

	Vector3 *inimigos;
	int numeroinimigos = 0;

	PLAYER player;
	MAPA mapa;
	int i, j;
	int nivel = 0;
	int pausaopcao;

	while (!WindowShouldClose())
	{
		if (nivel == 0)
		{

			switch (menuinicial())
			{
			case 1:
				nivel++;
				scenemaneger(&player, &mapa, nivel, &inimigos, &numeroinimigos);
				break;
			case 2:
				CloseWindow();
				break;
			}
		}

		if (nivel > 0)
		{
			if (IsKeyPressed(KEY_P))
			{
				do
				{
					pausaopcao = menudepausa();
				} while (!pausaopcao);
			}
			if (pausaopcao == 2)
			{
				CloseWindow();
			}
			if (IsKeyPressed(KEY_M) || mapa.mapa[player.y / RATIO][player.x / RATIO] == 'F')
			{
				nivel++;
				free(inimigos);
				scenemaneger(&player, &mapa, nivel, &inimigos, &numeroinimigos);
			}
			iainimigos(inimigos, numeroinimigos);
			// Debug(1, player);
			player = movimento(player, mapa);
			desenho(mapa, player, numeroinimigos, inimigos);
		}
	}

	CloseWindow(); // Fecha a janela
	return 0;
}

int lermapa(int nivel, PLAYER *player, MAPA *mapa, Vector3 **inimigos, int *numeroinimigos)
{
	char leitura[10000] = {0};

	int i, j, l = 0, k = 0;

	char caminho[64];

	*numeroinimigos = 0;

	snprintf(caminho, sizeof(caminho), "niveis/nivel%d.txt", nivel);

	FILE *map = fopen(caminho, "r");
	if (map == NULL)
	{
		return 1;
	}
	fread(leitura, sizeof(char), TAMANHOMAPA * (TAMANHOMAPA + 2), map);

	for (i = 0; i < TAMANHOMAPA; i++)
	{
		for (j = 0; j < TAMANHOMAPA; j++)
		{
			if (leitura[l] != '\n' && leitura[l] != '\r')
			{
				mapa->mapa[i][j] = leitura[l];
				l++;
			}
			else
			{
				while (leitura[l] == '\n' || leitura[l] == '\r')
				{
					l++;
				}
				mapa->mapa[i][j] = leitura[l];
				l++;
			}
		}
	}
	for (i = 0; i < TAMANHOMAPA; i++)
	{
		for (j = 0; j < TAMANHOMAPA; j++)
		{
			if (mapa->mapa[i][j] == 'P')
			{
				player->x = j * RATIO;
				player->y = i * RATIO;
			}
			if (mapa->mapa[i][j] == 'I')
			{
				(*numeroinimigos)++;
			}
		}
	}
	*inimigos = calloc(*numeroinimigos, sizeof(Vector3));
	for (i = 0; i < TAMANHOMAPA; i++)
	{
		for (j = 0; j < TAMANHOMAPA; j++)
		{
			if (mapa->mapa[i][j] == 'I')
			{
				(*inimigos + k)->x = (j * RATIO);
				(*inimigos + k)->y = (i * RATIO);
				k++;
			}
		}
	}

	fclose(map);
	return 0;
}

void desenho(MAPA mapa, PLAYER player, int numerodeinimigos, Vector3 *inimigos)
{
	int i, j;
	BeginDrawing();
	ClearBackground((Color){145, 255, 255, 1});
	for (i = 0; i < TAMANHOMAPA; i++)
	{
		for (j = 0; j < TAMANHOMAPA; j++)
		{
			if (mapa.mapa[i][j] == 'Z')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, GREEN);
			}
			if (mapa.mapa[i][j] == 'H')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, YELLOW);
			}
			if (mapa.mapa[i][j] == 'S' || mapa.mapa[i][j] == 'D')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, BROWN);
			}
			if (mapa.mapa[i][j] == 'F')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, BLUE);
			}
		}
	}
	DrawRectangle(player.x, player.y, RATIO, RATIO, BLACK);
	for (i = 0; i < numerodeinimigos; i++)
	{
		DrawRectangle((inimigos + i)->x, (inimigos + i)->y, RATIO, RATIO, RED);
	}

	EndDrawing();
}

void setup()
{

	InitWindow(LARGURA, ALTURA, "Teclas"); // Inicializa janela, com certo tamanho e titulo
	SetTargetFPS(60);
}

PLAYER movimento(PLAYER player, MAPA mapa)
{
	int i, j;
	// MOVIMENTO VERTICAL
	player = movimentovertical(player, mapa);
	//  MOVIMENTO LATERAL
	if (IsKeyDown(KEY_LEFT) && mapa.mapa[(player.y / RATIO)][player.x / RATIO] != 'Z' && mapa.mapa[(player.y + RATIO - 1) / RATIO][player.x / RATIO] != 'H')
	{
		player.x -= 5;
	}
	if (mapa.mapa[player.y / RATIO][player.x / RATIO] == 'Z')
	{
		player.x += 5;
	}
	if (IsKeyDown(KEY_RIGHT) && mapa.mapa[(player.y / RATIO)][player.x / RATIO + 1] != 'Z' && mapa.mapa[(player.y + RATIO - 1) / RATIO][player.x / RATIO] != 'H')
	{
		player.x += 5;
	}
	// limites de movimento
	if (player.x > (LARGURA - RATIO))
	{
		player.x = (LARGURA - RATIO);
	}
	if (player.x < 0)
	{
		player.x = 0;
	}
	// Checa se a um piso a direita do jogador
	if (mapa.mapa[(player.y / RATIO) + 1][(player.x / RATIO) + 1] == AR && player.x > RATIO)
	{
		player.x = player.x / RATIO * RATIO;
	}
	// esquerda
	if (mapa.mapa[(player.y / RATIO) + 1][(player.x / RATIO)] == AR && player.x < (LARGURA - RATIO))
	{
		player.x = player.x / RATIO * RATIO + RATIO;
	}

	return player;
}

void Debug(int opcao, PLAYER player)
{
	switch (opcao)
	{
	case 1:
		printf("%d %d\n", player.x, player.y);
		printf("%d %d %d\n", (player.y / (RATIO)), (player.x / (RATIO)), (player.x / (RATIO)));
		break;

		return;
	}
}

PLAYER movimentovertical(PLAYER player, MAPA mapa)
{

	if (mapa.mapa[player.y / RATIO][player.x / RATIO] == 'S')
	{
		if (IsKeyPressed(KEY_UP))
		{
			player.x = player.x / RATIO * RATIO;
			player.y -= 5;
		}
	}
	// Colisão a direita com a escada
	if (mapa.mapa[player.y / RATIO][player.x / RATIO + 1] == 'S')
	{
		if (IsKeyPressed(KEY_UP))
		{
			player.x = (player.x / RATIO + 1) * RATIO;
			player.y -= 5;
		}
	}
	// Dentro da escada
	if (mapa.mapa[player.y / RATIO][player.x / RATIO] == 'H')
	{
		if (IsKeyDown(KEY_UP))
		{
			player.y -= 5;
		}
		if (IsKeyDown(KEY_DOWN))
		{
			player.y += 5;
		}
	}
	// INICIO DESCIDA
	if (mapa.mapa[player.y / RATIO][player.x / RATIO] == 'D')
	{
		if (IsKeyDown(KEY_UP))
		{
			player.x = player.x / RATIO * RATIO;
			player.y -= 5;
		}
		if (IsKeyDown(KEY_DOWN))
		{
			player.x = player.x / RATIO * RATIO;
			player.y += 5;
		}
		if (mapa.mapa[player.y / RATIO][player.x / RATIO] == AR && mapa.mapa[player.y / RATIO + 1][player.x / RATIO] == 'D')
		{
			player.y = ((player.y / RATIO) + 1) * RATIO;
		}
	}
	// COlisão direia descida
	if (mapa.mapa[player.y / RATIO][player.x / RATIO + 1] == 'D')
	{
		if (IsKeyDown(KEY_UP))
		{
			player.x = (player.x / RATIO + 1) * RATIO;
			player.y -= 5;
		}
		if (IsKeyDown(KEY_DOWN))
		{
			player.x = (player.x / RATIO + 1) * RATIO;
			player.y += 5;
		}
		if (mapa.mapa[player.y / RATIO][player.x / RATIO] == AR && mapa.mapa[player.y / RATIO + 1][player.x / RATIO] == 'D')
		{
			player.y = ((player.y / RATIO) + 1) * RATIO;
		}
	}
	return player;
}

void scenemaneger(PLAYER *player, MAPA *mapa, int nivel, Vector3 **inimigos, int *numeroinimigos)
{

	if (lermapa(nivel, player, mapa, inimigos, numeroinimigos))
	{
		printf("erro ao mudar a fase");
	}
}