
// gcc main.c -o meu_jogo.exe -I E:\algoritimos\raylib\raylib-6.2_win64_mingw-w64\raylib-6.2_win64_mingw-w64\include -L E:\algoritimos\raylib\raylib-6.2_win64_mingw-w64\raylib-6.2_win64_mingw-w64\lib -lraylib -lopengl32 -lgdi32 -lwinmm
// cd ..;cd..;cd..;cd algoritimos;cd testejogo1;
//-mwindows

#include "estruturasedefines.h"
#include "movimento.c"
#include "gerenciamentointerno.c"
#include "Menuinicial.c"
#include "inimigos.c"

int main()
{
	// definição dos parametros base
	setup();

	Vector3 *inimigos;
	int numeroinimigos = 0;

	PLAYER player;
	MAPA mapa;
	int i, j;
	int nivel = 0;
	int pausaopcao = 0;
	Rectangle hitboxplayer;
	int tempo = 0;
	// principal janela de execução
	while (!WindowShouldClose())
	{
		/*controle dos menus nivel: menuinicial(0),vitoria(-1),placar(-2),derrota(-3), <0 niveis*/

		// menu inicial
		if (nivel == 0)
		{
			pausaopcao = 0;
			switch (menuinicial())
			{
			case 1:
				nivel++;
				tempo = 0;
				scenemaneger(&player, &mapa, &nivel, &inimigos, &numeroinimigos);
				break;
			case 2:
				CloseWindow();
				break;
			case 3:
				nivel = -2;
			}
		}
		// tela de vitoria
		if (nivel == -1)
		{
			nivel = telavitoria(tempo);
		}
		// tela placar
		else if (nivel == -2)
		{
			switch (telaplacar(tempo))
			{
			case 1:
				nivel = 1;
				tempo = 0;
				scenemaneger(&player, &mapa, &nivel, &inimigos, &numeroinimigos);
				break;

			case 2:
				nivel = 0;
				break;
			default:
				nivel = -2;
			}
		}
		// tela de morte
		else if (nivel == -3)
		{
			switch (telamorte(tempo))
			{
			case 1:
				nivel = 1;
				tempo = 0;
				scenemaneger(&player, &mapa, &nivel, &inimigos, &numeroinimigos);
				break;

			case 2:
				nivel = 0;
				break;
			}
		}
		// niveis do jogo
		if (nivel > 0)
		{
			tempo++;
			printf("%d\n", tempo / 60);
			// pausa
			if (IsKeyPressed(KEY_TAB))
			{
				do
				{
					pausaopcao = menudepausa();
				} while (!pausaopcao);
			}
			// fechar jogo do pause
			if (pausaopcao == 3)
			{
				nivel = 0;
			}
			if (pausaopcao == 2)
			{
				CloseWindow();
			}
			if (IsKeyPressed(KEY_M) || mapa.mapa[player.y / RATIO][player.x / RATIO] == 'F')
			{
				nivel++;
				free(inimigos);
				scenemaneger(&player, &mapa, &nivel, &inimigos, &numeroinimigos);
			}

			// ia dos inimigos e movimentação do player
			iainimigos(inimigos, numeroinimigos, mapa);
			// Debug(1, player);
			player = movimento(player, mapa);
			hitboxplayer = (Rectangle){player.x, player.y, RATIO, RATIO};
			int bateu = colisaocominimigo(hitboxplayer, inimigos, numeroinimigos);
			// printf("%d\n", bateu);
			if (bateu == 1)
			{
				free(inimigos);
				nivel = -3;
			}

			// desenho do mapa
			desenho(mapa, player, numeroinimigos, inimigos, tempo);
		}
	}

	CloseWindow(); // Fecha a janela
	return 0;
}

void desenho(MAPA mapa, PLAYER player, int numerodeinimigos, Vector3 *inimigos, int tempo)
{
	int i, j;
	char relogio[10] = {0};
	conversordetempo(relogio, tempo);
	BeginDrawing();
	ClearBackground((Color){145, 255, 255, 1});

	DrawText(relogio, 10, 10, 20, BLACK);
	for (i = 0; i < TAMANHOMAPA; i++)
	{
		for (j = 0; j < TAMANHOMAPA; j++)
		{ // chao
			if (mapa.mapa[i][j] == 'Z')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, GREEN);
			}
			// escada
			if (mapa.mapa[i][j] == 'H')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, YELLOW);
			}
			// descida,subida
			if (mapa.mapa[i][j] == 'S' || mapa.mapa[i][j] == 'D')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, BROWN);
			}
			// final
			if (mapa.mapa[i][j] == 'F')
			{
				DrawRectangle((j)*LARGURA / TAMANHOMAPA, (i + 1) * ALTURA / TAMANHOMAPA - ALTURA / TAMANHOMAPA, LARGURA / TAMANHOMAPA, ALTURA / TAMANHOMAPA, BLUE);
			}
		}
	}
	// player
	DrawRectangle(player.x, player.y, RATIO, RATIO, BLACK);
	// inimigos
	for (i = 0; i < numerodeinimigos; i++)
	{
		DrawRectangle((inimigos + i)->x, (inimigos + i)->y, RATIO, RATIO, RED);
	}

	EndDrawing();
}

void setup()
{

	InitWindow(LARGURA, ALTURA, "Jogo"); // Inicializa janela, com certo tamanho e titulo
	SetTargetFPS(60);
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
