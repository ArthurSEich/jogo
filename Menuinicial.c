#include "raylib.h"

int menuinicial()
{

    BeginDrawing();
    ClearBackground(RAYWHITE);

    Vector2 mouse = GetMousePosition();
    // Botão 1: Iniciar
    if ((mouse.x > 200 && mouse.x < 400) && (mouse.y > 300 && mouse.y < 360))
    {
        DrawRectangleRounded((Rectangle){200.0f, 300.0f, 200.0f, 60.0f}, 0.3f, 12, DARKBLUE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            return 1;
        }
    }
    else
    {
        DrawRectangleRounded((Rectangle){200.0f, 300.0f, 200.0f, 60.0f}, 0.3f, 12, BLUE);
    }

    DrawText("Iniciar", 265, 320, 20, WHITE);

    // Botão 2: Exemplo para o segundo retângulo
    if ((mouse.x > 200 && mouse.x < 400) && (mouse.y > 400 && mouse.y < 460))
    {
        DrawRectangleRounded((Rectangle){200.0f, 400.0f, 200.0f, 60.0f}, 0.3f, 12, DARKBLUE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            return 2;
        }
    }
    else
    {
        DrawRectangleRounded((Rectangle){200.0f, 400.0f, 200.0f, 60.0f}, 0.3f, 12, BLUE);
    }
    DrawText("Sair", 280, 420, 20, WHITE);
    EndDrawing();
    return 0;
}

int menudepausa()
{
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
    int acao = 0; // Mantém o menu de pausa aberto por padrão

    Vector2 mouse = GetMousePosition();

    float larguraBotao = 200.0f;
    float alturaBotao = 60.0f;
    float posX = (largura - larguraBotao) / 2.0f;

    Rectangle btnContinuar = {posX, (altura / 2.0f) - 50.0f, larguraBotao, alturaBotao};
    Rectangle btnSair = {posX, (altura / 2.0f) + 30.0f, larguraBotao, alturaBotao};

    bool hoverContinuar = CheckCollisionPointRec(mouse, btnContinuar);
    bool hoverSair = CheckCollisionPointRec(mouse, btnSair);

    if (hoverContinuar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        acao = 1; // Voltar ao jogo
    }
    else if (hoverSair && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        acao = 2; // Fechar o jogo
    }

    BeginDrawing();

    // Painel de fundo do menu de pausa
    DrawRectangleRounded(
        (Rectangle){(largura - (4 * largura / 5)), (altura - (4 * altura / 5)), (3 * largura / 5), (3 * altura / 5)},
        0.3f,
        12,
        (Color){235, 248, 255, 255});

    // Título centralizado no topo do painel
    const char *titulo = "PAUSA";
    int larguraTitulo = MeasureText(titulo, 30);
    DrawText(titulo, (largura - larguraTitulo) / 2, (altura / 5) + 30, 30, DARKBLUE);

    // Botão Continuar (retorna 0)
    DrawRectangleRounded(btnContinuar, 0.3f, 12, hoverContinuar ? DARKBLUE : BLUE);
    const char *txtContinuar = "Continuar";
    int largTxtContinuar = MeasureText(txtContinuar, 20);
    DrawText(
        txtContinuar,
        btnContinuar.x + (larguraBotao - largTxtContinuar) / 2,
        btnContinuar.y + (alturaBotao - 20) / 2,
        20,
        WHITE);

    // Botão Sair (retorna 2)
    DrawRectangleRounded(btnSair, 0.3f, 12, hoverSair ? DARKBLUE : BLUE);
    const char *txtSair = "Sair";
    int largTxtSair = MeasureText(txtSair, 20);
    DrawText(
        txtSair,
        btnSair.x + (larguraBotao - largTxtSair) / 2,
        btnSair.y + (alturaBotao - 20) / 2,
        20,
        WHITE);

    EndDrawing();

    return acao;
}