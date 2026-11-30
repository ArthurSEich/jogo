#include "estruturasedefines.h"

void scenemaneger(PLAYER *player, MAPA *mapa, int *nivel, Vector3 **inimigos, int *numeroinimigos)
{

    if (lermapa(*nivel, player, mapa, inimigos, numeroinimigos))
    {
        *nivel = -1;
        printf("erro ao mudar a fase");
    }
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
            if (mapa->mapa[i][j] == 'E')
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
            if (mapa->mapa[i][j] == 'E')
            {
                (*inimigos + k)->x = (j * RATIO);
                (*inimigos + k)->y = (i * RATIO);
                (*inimigos + k)->z = 1;
                k++;
            }
        }
    }

    fclose(map);
    return 0;
}

void conversordetempo(char *saida, int tempo)
{
    int minutos, segundos;

    minutos = (tempo / 3600);
    if (minutos > 99)
    {
        minutos = 99;
    }
    segundos = (tempo % 3600) / 60;

    sprintf(saida, "%02d:%02d", minutos, segundos);

    return;
}

void ordenarrank(TIPO_PLACAR jogador)
{

    FILE *tabela;
    TIPO_PLACAR placar[tamanhoplacar + 1];
    TIPO_PLACAR suporte;
    int i;
    int menor;
    int menorpos;
    int j;

    tabela = fopen("placar.bin", "rb+");
    fread(placar, sizeof(TIPO_PLACAR), tamanhoplacar, tabela);
    placar[tamanhoplacar] = jogador;
    for (i = 0; i < tamanhoplacar + 1; i++)
    {
        menor = placar[i].tempo;
        menorpos = i;
        for (j = i; j < tamanhoplacar + 1; j++)
        {
            if (placar[j].tempo < menor)
            {
                menor = placar[j].tempo;
                menorpos = j;
            }
        }

        suporte = placar[menorpos];
        placar[menorpos] = placar[i];
        placar[i] = suporte;
    }
    rewind(tabela);
    fwrite(placar, sizeof(TIPO_PLACAR), tamanhoplacar, tabela);
    fclose(tabela);

    return;
}