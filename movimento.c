#include "estruturasedefines.h"
// movimento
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
    // colisão com parede a esquerda
    if (mapa.mapa[player.y / RATIO][player.x / RATIO] == 'Z')
    {
        player.x += 5;
    }
    // andar para direita e colisão
    if (IsKeyDown(KEY_RIGHT) && mapa.mapa[(player.y / RATIO)][player.x / RATIO + 1] != 'Z' && mapa.mapa[(player.y + RATIO - 1) / RATIO][player.x / RATIO] != 'H')
    {
        player.x += 5;
    }
    // limites de movimento tela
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

PLAYER movimentovertical(PLAYER player, MAPA mapa)
{
    // subir escada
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
