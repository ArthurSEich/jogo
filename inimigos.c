#include "raylib.h"
// vetor de 3 direções x,y,z(direção que está andando)
int iainimigos(Vector3 *inimigos, int numero)
{

    int i;

    for (i = 0; i < numero; i++)
    {
        (inimigos + i)->x += 0.1;
        }
}