#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Dimensões fixas exigidas pela especificação do jogo
#define LINHAS 30
#define COLUNAS 30

// Constantes de interface e layout
#define TAM_TILE 24
#define MARGEM_GRADE 16
#define LARGURA_GRADE (COLUNAS * TAM_TILE)
#define ALTURA_GRADE (LINHAS * TAM_TILE)
#define LARGURA_PAINEL 310
#define LARGURA_TELA (MARGEM_GRADE * 2 + LARGURA_GRADE + LARGURA_PAINEL)
#define ALTURA_TELA (MARGEM_GRADE * 2 + ALTURA_GRADE)
#define FPS_ALVO 60

// Caracteres válidos do mapa
#define CHAR_VAZIO ' '
#define CHAR_PLATAFORMA 'Z'
#define CHAR_SUBIDA 'S'
#define CHAR_ESCADA 'H'
#define CHAR_DESCIDA 'D'
#define CHAR_JOGADOR 'P'
#define CHAR_INIMIGO 'E'
#define CHAR_PORTA 'F'

typedef struct
{
    char caractere;
    const char *nome;
    const char *atalho;
    Color cor;
} FerramentaTile;

// Paleta de ferramentas disponível no editor
static const FerramentaTile FERRAMENTAS[] = {
    {CHAR_PLATAFORMA, "Plataforma", "[1]", (Color){41, 128, 185, 255}},
    {CHAR_SUBIDA, "Subida Escada", "[2]", (Color){39, 174, 96, 255}},
    {CHAR_ESCADA, "Escada (Visual)", "[3]", (Color){243, 156, 18, 255}},
    {CHAR_DESCIDA, "Descida Escada", "[4]", (Color){52, 152, 219, 255}},
    {CHAR_JOGADOR, "Jogador (Inicio)", "[5]", (Color){46, 204, 113, 255}},
    {CHAR_INIMIGO, "Inimigo", "[6]", (Color){231, 76, 60, 255}},
    {CHAR_PORTA, "Porta (Fim Fase)", "[7]", (Color){155, 89, 182, 255}},
    {CHAR_VAZIO, "Borracha (Vazio)", "[8]", (Color){127, 140, 141, 255}}};
#define QTD_FERRAMENTAS (sizeof(FERRAMENTAS) / sizeof(FERRAMENTAS[0]))

// Protótipos das funções
void LimparMapa(char mapa[LINHAS][COLUNAS]);
bool ExportarMapaTxt(const char *nomeArquivo, char mapa[LINHAS][COLUNAS]);
bool CarregarMapaTxt(const char *nomeArquivo, char mapa[LINHAS][COLUNAS]);
void SubstituirUnico(char mapa[LINHAS][COLUNAS], char alvo);
void ContarElementos(char mapa[LINHAS][COLUNAS], int *qtdP, int *qtdF, int *qtdE);
void DesenharCelula(int linha, int coluna, char tipo);
bool DesenharBotao(Rectangle bounds, const char *texto, Color corFundo, Color corTexto);

int main(void)
{
    InitWindow(LARGURA_TELA, ALTURA_TELA, "DKINF - Editor de Mapas (30x30)");
    SetTargetFPS(FPS_ALVO);

    char mapa[LINHAS][COLUNAS];
    LimparMapa(mapa);

    int ferramentaAtual = 0; // Começa com Plataforma ('Z')
    int numeroFase = 1;
    char mensagemStatus[128] = "Pronto. Desenhe o mapa e clique em Exportar.";
    Color corStatus = LIGHTGRAY;
    float tempoMensagem = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        if (tempoMensagem > 0.0f)
        {
            tempoMensagem -= dt;
        }

        Vector2 mouse = GetMousePosition();
        bool ctrlPressionado = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

        // Atalhos numéricos (1 a 8) para trocar de ferramenta
        for (int i = 0; i < (int)QTD_FERRAMENTAS; i++)
        {
            if (IsKeyPressed(KEY_ONE + i))
            {
                ferramentaAtual = i;
            }
        }

        // Atalhos de teclado para arquivo
        char nomeArquivo[64];
        snprintf(nomeArquivo, sizeof(nomeArquivo), "mapa%d.txt", numeroFase);

        if (ctrlPressionado && IsKeyPressed(KEY_S))
        {
            if (ExportarMapaTxt(nomeArquivo, mapa))
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Exportado com sucesso: %s", nomeArquivo);
                corStatus = GREEN;
            }
            else
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Erro ao salvar %s!", nomeArquivo);
                corStatus = RED;
            }
            tempoMensagem = 4.0f;
        }

        if (ctrlPressionado && IsKeyPressed(KEY_O))
        {
            if (CarregarMapaTxt(nomeArquivo, mapa))
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Carregado: %s", nomeArquivo);
                corStatus = SKYBLUE;
            }
            else
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Arquivo %s nao encontrado.", nomeArquivo);
                corStatus = ORANGE;
            }
            tempoMensagem = 4.0f;
        }

        if (ctrlPressionado && IsKeyPressed(KEY_L))
        {
            LimparMapa(mapa);
            snprintf(mensagemStatus, sizeof(mensagemStatus), "Mapa limpo.");
            corStatus = YELLOW;
            tempoMensagem = 3.0f;
        }

        // Interação com a grade 30x30
        Rectangle areaGrade = {MARGEM_GRADE, MARGEM_GRADE, LARGURA_GRADE, ALTURA_GRADE};
        int colHover = -1;
        int linHover = -1;

        if (CheckCollisionPointRec(mouse, areaGrade))
        {
            colHover = (int)((mouse.x - MARGEM_GRADE) / TAM_TILE);
            linHover = (int)((mouse.y - MARGEM_GRADE) / TAM_TILE);

            if (linHover >= 0 && linHover < LINHAS && colHover >= 0 && colHover < COLUNAS)
            {
                // Botão esquerdo pinta com a ferramenta selecionada
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                {
                    char escolhido = FERRAMENTAS[ferramentaAtual].caractere;
                    // Garante apenas 1 Jogador (P) e 1 Porta (F) no mapa
                    if (escolhido == CHAR_JOGADOR || escolhido == CHAR_PORTA)
                    {
                        SubstituirUnico(mapa, escolhido);
                    }
                    mapa[linHover][colHover] = escolhido;
                }
                // Botão direito apaga (coloca espaço ' ')
                else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
                {
                    mapa[linHover][colHover] = CHAR_VAZIO;
                }
                // Botão do meio copia o elemento sob o cursor (conta-gotas)
                else if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE))
                {
                    char sobCursor = mapa[linHover][colHover];
                    for (int i = 0; i < (int)QTD_FERRAMENTAS; i++)
                    {
                        if (FERRAMENTAS[i].caractere == sobCursor)
                        {
                            ferramentaAtual = i;
                            break;
                        }
                    }
                }
            }
        }

        // --- RENDERIZAÇÃO ---
        BeginDrawing();
        ClearBackground((Color){24, 24, 28, 255});

        // Fundo da grade
        DrawRectangleRec(areaGrade, (Color){15, 15, 18, 255});

        // Desenha todas as células do mapa
        for (int i = 0; i < LINHAS; i++)
        {
            for (int j = 0; j < COLUNAS; j++)
            {
                DesenharCelula(i, j, mapa[i][j]);
            }
        }

        // Linhas da grade
        for (int i = 0; i <= LINHAS; i++)
        {
            int y = MARGEM_GRADE + i * TAM_TILE;
            DrawLine(MARGEM_GRADE, y, MARGEM_GRADE + LARGURA_GRADE, y, (Color){42, 42, 48, 255});
        }
        for (int j = 0; j <= COLUNAS; j++)
        {
            int x = MARGEM_GRADE + j * TAM_TILE;
            DrawLine(x, MARGEM_GRADE, x, MARGEM_GRADE + ALTURA_GRADE, (Color){42, 42, 48, 255});
        }

        // Destaque da célula sob o cursor
        if (linHover != -1 && colHover != -1)
        {
            Rectangle celulaHover = {
                (float)(MARGEM_GRADE + colHover * TAM_TILE),
                (float)(MARGEM_GRADE + linHover * TAM_TILE),
                TAM_TILE,
                TAM_TILE};
            DrawRectangleLinesEx(celulaHover, 2.0f, WHITE);
        }

        // --- PAINEL LATERAL ---
        float xPainel = MARGEM_GRADE * 2 + LARGURA_GRADE;
        float yAtual = MARGEM_GRADE;

        DrawText("EDITOR DE MAPAS DKINF", (int)xPainel, (int)yAtual, 20, WHITE);
        yAtual += 26;
        DrawText("Matriz fixa: 30x30 caracteres", (int)xPainel, (int)yAtual, 14, GRAY);
        yAtual += 28;

        // Seletor de Fase (mapaX.txt)
        DrawText("Arquivo alvo:", (int)xPainel, (int)yAtual, 16, LIGHTGRAY);
        yAtual += 22;

        if (DesenharBotao((Rectangle){xPainel, yAtual, 36, 32}, "-", (Color){55, 55, 65, 255}, WHITE))
        {
            if (numeroFase > 1)
                numeroFase--;
        }
        DrawRectangle((int)xPainel + 42, (int)yAtual, 196, 32, (Color){35, 35, 42, 255});
        DrawRectangleLines((int)xPainel + 42, (int)yAtual, 196, 32, GRAY);
        snprintf(nomeArquivo, sizeof(nomeArquivo), "mapa%d.txt", numeroFase);
        DrawText(nomeArquivo, (int)xPainel + 92, (int)yAtual + 7, 18, GOLD);

        if (DesenharBotao((Rectangle){xPainel + 244, yAtual, 36, 32}, "+", (Color){55, 55, 65, 255}, WHITE))
        {
            if (numeroFase < 99)
                numeroFase++;
        }
        yAtual += 44;

        // Paleta de ferramentas
        DrawText("Elementos do Mapa:", (int)xPainel, (int)yAtual, 16, LIGHTGRAY);
        yAtual += 22;

        for (int i = 0; i < (int)QTD_FERRAMENTAS; i++)
        {
            Rectangle btnRect = {xPainel, yAtual, 280, 32};
            bool selecionado = (i == ferramentaAtual);
            Color corFundo = selecionado ? (Color){65, 65, 80, 255} : (Color){38, 38, 45, 255};

            if (DesenharBotao(btnRect, "", corFundo, WHITE))
            {
                ferramentaAtual = i;
            }
            if (selecionado)
            {
                DrawRectangleLinesEx(btnRect, 2.0f, GOLD);
            }

            // Ícone colorido com o caractere
            DrawRectangle((int)xPainel + 6, (int)yAtual + 4, 24, 24, FERRAMENTAS[i].cor);
            char charStr[2] = {FERRAMENTAS[i].caractere, '\0'};
            DrawText(charStr, (int)xPainel + 13, (int)yAtual + 7, 18, BLACK);

            DrawText(FERRAMENTAS[i].nome, (int)xPainel + 38, (int)yAtual + 8, 16, WHITE);
            DrawText(FERRAMENTAS[i].atalho, (int)xPainel + 245, (int)yAtual + 8, 15, GRAY);

            yAtual += 36;
        }

        yAtual += 8;

        // Validação dos elementos essenciais do mapa
        int qtdP = 0, qtdF = 0, qtdE = 0;
        ContarElementos(mapa, &qtdP, &qtdF, &qtdE);

        DrawText("Status do Mapa:", (int)xPainel, (int)yAtual, 16, LIGHTGRAY);
        yAtual += 20;
        DrawText(TextFormat("Jogador (P): %d %s", qtdP, (qtdP == 1) ? "[OK]" : "[Obrigatorio 1]"),
                 (int)xPainel, (int)yAtual, 14, (qtdP == 1) ? GREEN : ORANGE);
        yAtual += 18;
        DrawText(TextFormat("Porta (F):   %d %s", qtdF, (qtdF == 1) ? "[OK]" : "[Obrigatorio 1]"),
                 (int)xPainel, (int)yAtual, 14, (qtdF == 1) ? GREEN : ORANGE);
        yAtual += 18;
        DrawText(TextFormat("Inimigos (E): %d", qtdE),
                 (int)xPainel, (int)yAtual, 14, (qtdE >= 1) ? GREEN : YELLOW);
        yAtual += 26;

        // Botões de Ação: Exportar, Carregar e Limpar
        if (DesenharBotao((Rectangle){xPainel, yAtual, 280, 38}, "EXPORTAR .TXT (Ctrl+S)", (Color){39, 174, 96, 255}, WHITE))
        {
            if (ExportarMapaTxt(nomeArquivo, mapa))
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Exportado: %s (30x30)", nomeArquivo);
                corStatus = GREEN;
            }
            else
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Falha ao exportar %s!", nomeArquivo);
                corStatus = RED;
            }
            tempoMensagem = 4.0f;
        }
        yAtual += 44;

        if (DesenharBotao((Rectangle){xPainel, yAtual, 136, 34}, "Carregar (Ctrl+O)", (Color){41, 128, 185, 255}, WHITE))
        {
            if (CarregarMapaTxt(nomeArquivo, mapa))
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Carregado: %s", nomeArquivo);
                corStatus = SKYBLUE;
            }
            else
            {
                snprintf(mensagemStatus, sizeof(mensagemStatus), "Nao existe: %s", nomeArquivo);
                corStatus = ORANGE;
            }
            tempoMensagem = 4.0f;
        }

        if (DesenharBotao((Rectangle){xPainel + 144, yAtual, 136, 34}, "Limpar (Ctrl+L)", (Color){192, 57, 43, 255}, WHITE))
        {
            LimparMapa(mapa);
            snprintf(mensagemStatus, sizeof(mensagemStatus), "Grade limpa.");
            corStatus = YELLOW;
            tempoMensagem = 3.0f;
        }
        yAtual += 44;

        // Coordenadas do cursor e instruções rápidas
        if (linHover != -1 && colHover != -1)
        {
            DrawText(TextFormat("Cursor -> Linha: %02d | Coluna: %02d", linHover, colHover),
                     (int)xPainel, (int)yAtual, 15, WHITE);
        }
        else
        {
            DrawText("Cursor -> Fora da grade", (int)xPainel, (int)yAtual, 15, GRAY);
        }
        yAtual += 22;

        DrawText("Mouse Esq: Pintar | Dir: Apagar", (int)xPainel, (int)yAtual, 13, GRAY);
        yAtual += 16;
        DrawText("Mouse Meio: Copiar bloco", (int)xPainel, (int)yAtual, 13, GRAY);
        yAtual += 24;

        // Barra de feedback
        DrawRectangle((int)xPainel, (int)yAtual, 280, 32, (Color){32, 32, 38, 255});
        DrawText(mensagemStatus, (int)xPainel + 8, (int)yAtual + 9, 13,
                 (tempoMensagem > 0.0f) ? corStatus : LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Preenche toda a matriz 30x30 com espaços em branco
void LimparMapa(char mapa[LINHAS][COLUNAS])
{
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            mapa[i][j] = CHAR_VAZIO;
        }
    }
}

// Salva a matriz no arquivo .txt com exatamente 30 linhas de 30 caracteres cada
bool ExportarMapaTxt(const char *nomeArquivo, char mapa[LINHAS][COLUNAS])
{
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL)
    {
        return false;
    }

    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            fputc(mapa[i][j], arquivo);
        }
        fputc('\n', arquivo);
    }

    fclose(arquivo);
    return true;
}

// Carrega um arquivo mapaX.txt existente para edição
bool CarregarMapaTxt(const char *nomeArquivo, char mapa[LINHAS][COLUNAS])
{
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL)
    {
        return false;
    }

    LimparMapa(mapa);
    char bufferLinha[128];

    for (int i = 0; i < LINHAS; i++)
    {
        if (fgets(bufferLinha, sizeof(bufferLinha), arquivo) == NULL)
        {
            break;
        }
        for (int j = 0; j < COLUNAS; j++)
        {
            char c = bufferLinha[j];
            if (c == '\0' || c == '\n' || c == '\r')
            {
                break;
            }
            mapa[i][j] = c;
        }
    }

    fclose(arquivo);
    return true;
}

// Remove ocorrências anteriores de um caractere único (ex: 'P' ou 'F')
void SubstituirUnico(char mapa[LINHAS][COLUNAS], char alvo)
{
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            if (mapa[i][j] == alvo)
            {
                mapa[i][j] = CHAR_VAZIO;
            }
        }
    }
}

// Conta elementos importantes para validação visual
void ContarElementos(char mapa[LINHAS][COLUNAS], int *qtdP, int *qtdF, int *qtdE)
{
    *qtdP = 0;
    *qtdF = 0;
    *qtdE = 0;

    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            if (mapa[i][j] == CHAR_JOGADOR)
                (*qtdP)++;
            else if (mapa[i][j] == CHAR_PORTA)
                (*qtdF)++;
            else if (mapa[i][j] == CHAR_INIMIGO)
                (*qtdE)++;
        }
    }
}

// Renderiza cada célula da grade com cor e letra correspondente
void DesenharCelula(int linha, int coluna, char tipo)
{
    if (tipo == CHAR_VAZIO)
        return;

    int x = MARGEM_GRADE + coluna * TAM_TILE;
    int y = MARGEM_GRADE + linha * TAM_TILE;
    Color cor = GRAY;

    for (int i = 0; i < (int)QTD_FERRAMENTAS; i++)
    {
        if (FERRAMENTAS[i].caractere == tipo)
        {
            cor = FERRAMENTAS[i].cor;
            break;
        }
    }

    DrawRectangle(x + 1, y + 1, TAM_TILE - 2, TAM_TILE - 2, cor);

    char texto[2] = {tipo, '\0'};
    DrawText(texto, x + 7, y + 4, 16, BLACK);
}

// Componente auxiliar de botão clicável
bool DesenharBotao(Rectangle bounds, const char *texto, Color corFundo, Color corTexto)
{
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, bounds);
    Color corFinal = hover ? ColorBrightness(corFundo, 0.15f) : corFundo;

    DrawRectangleRec(bounds, corFinal);
    DrawRectangleLinesEx(bounds, 1.0f, (Color){90, 90, 100, 255});

    if (texto != NULL && texto[0] != '\0')
    {
        int larguraTexto = MeasureText(texto, 15);
        int posX = (int)(bounds.x + (bounds.width - larguraTexto) / 2.0f);
        int posY = (int)(bounds.y + (bounds.height - 15) / 2.0f);
        DrawText(texto, posX, posY, 15, corTexto);
    }

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}