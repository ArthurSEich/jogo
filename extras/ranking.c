#include <stdio.h>
#include <limits.h>
typedef struct tipo_placar
{
    char nome[21];
    int tempo;
} TIPO_PLACAR;

int main()
{
    int i;
    TIPO_PLACAR padrao = {"---", INT_MAX};
    FILE *arquivo = fopen("placar.bin", "wb");
    for (i = 0; i < 10; i++)
    {
        fwrite(&padrao, sizeof(TIPO_PLACAR), 1, arquivo);
    }
}