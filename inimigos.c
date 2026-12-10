
#include "estruturasedefines.h"
// vetor de 3 direções x,y,z(direção que está andando)
// faz o inimigo andar de um lado pro outro
int iainimigos(Vector3 *inimigos, int numero, MAPA mapa)
{

    int i;

    for (i = 0; i < numero; i++)
    {
        (inimigos + i)->x = (inimigos + i)->x + (inimigos + i)->z * 1;
        if ((mapa.mapa[(int)(inimigos + i)->y / RATIO + 1][(int)(inimigos + i)->x / RATIO] != 'Z' && mapa.mapa[(int)(inimigos + i)->y / RATIO + 1][(int)(inimigos + i)->x / RATIO] != 'H') || (mapa.mapa[(int)(inimigos + i)->y / RATIO + 1][(int)(inimigos + i)->x / RATIO + 1] != 'Z' && mapa.mapa[(int)(inimigos + i)->y / RATIO + 1][(int)(inimigos + i)->x / RATIO + 1] != 'H') || mapa.mapa[(int)(inimigos + i)->y / RATIO][(int)(inimigos + i)->x / RATIO] == 'Z' || mapa.mapa[(int)(inimigos + i)->y / RATIO][(int)(inimigos + i)->x / RATIO + 1] == 'Z')
        {
            (inimigos + i)->z *= -1;
        }
    }
}
// checa se o player bateu em alguem
int colisaocominimigo(Rectangle player, Vector3 *inimigos, int numero)
{
    int i;
    Rectangle hitobxinimigo;
    for (i = 0; i < numero; i++)
    {
        hitobxinimigo = (Rectangle){(inimigos + i)->x, (inimigos + i)->y, RATIO, RATIO};
        if (CheckCollisionRecs(player, hitobxinimigo))
        {
            return 1;
        }
    }
    return 0;
}
