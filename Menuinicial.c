#include "raylib.h"
#include "estruturasedefines.h"
#include <math.h>

int menuinicial()
{
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
    float tempo = (float)GetTime();

    // 1. Título "DKINF" proporcional à tela
    float tamanhoFonteTitulo = (altura / 10.0f) + sinf(tempo * 4.0f) * (altura / 50.0f);
    float espacamento = largura / 150.0f;

    float posX = (largura / 2.0f) + sinf(tempo * 2.0f) * (largura / 24.0f);
    float posY = (altura / 4.5f) + cosf(tempo * 3.0f) * (altura / 60.0f);
    float inclinacao = sinf(tempo * 2.5f) * 12.0f;
    Color corTitulo = ColorFromHSV(fmodf(tempo * 90.0f, 360.0f), 0.9f, 0.85f);

    Font fonte = GetFontDefault();
    Vector2 tamanhoTextoTitulo = MeasureTextEx(fonte, "DKINF", tamanhoFonteTitulo, espacamento);
    Vector2 origem = {tamanhoTextoTitulo.x / 2.0f, tamanhoTextoTitulo.y / 2.0f};

    // 2. Retângulos proporcionais dos botões (centralizados em qualquer resolução)
    Rectangle btnIniciar = {
        (largura - (2.0f * largura / 3.0f)),
        (altura / 2.0f),
        (largura / 3.0f),
        (altura / 10.0f)};

    Rectangle btnSair = {
        (largura - (2.0f * largura / 3.0f)),
        (2.0f * altura / 3.0f),
        (largura / 3.0f),
        (altura / 10.0f)};

    int tamanhoFonteBotao = altura / 30;
    if (tamanhoFonteBotao < 12)
        tamanhoFonteBotao = 12;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    // Desenha o título animado no topo
    DrawTextPro(fonte, "DKINF", (Vector2){posX, posY}, origem, inclinacao, tamanhoFonteTitulo, espacamento, corTitulo);

    Vector2 mouse = GetMousePosition();
    int opcao = 0;

    // Botão 1: Iniciar
    if (CheckCollisionPointRec(mouse, btnIniciar))
    {
        DrawRectangleRounded(btnIniciar, 0.3f, 12, DARKBLUE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            opcao = 1;
        }
    }
    else
    {
        DrawRectangleRounded(btnIniciar, 0.3f, 12, BLUE);
    }

    int larguraTextoIniciar = MeasureText("Iniciar", tamanhoFonteBotao);
    DrawText(
        "Iniciar",
        (int)(btnIniciar.x + (btnIniciar.width - larguraTextoIniciar) / 2.0f),
        (int)(btnIniciar.y + (btnIniciar.height - tamanhoFonteBotao) / 2.0f),
        tamanhoFonteBotao,
        WHITE);

    // Botão 2: Sair
    if (CheckCollisionPointRec(mouse, btnSair))
    {
        DrawRectangleRounded(btnSair, 0.3f, 12, DARKBLUE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            opcao = 2;
        }
    }
    else
    {
        DrawRectangleRounded(btnSair, 0.3f, 12, BLUE);
    }

    int larguraTextoSair = MeasureText("Sair", tamanhoFonteBotao);
    DrawText(
        "Sair",
        (int)(btnSair.x + (btnSair.width - larguraTextoSair) / 2.0f),
        (int)(btnSair.y + (btnSair.height - tamanhoFonteBotao) / 2.0f),
        tamanhoFonteBotao,
        WHITE);

    EndDrawing();
    return opcao;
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