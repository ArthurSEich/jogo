
#include "estruturasedefines.h"
#include <math.h>
#include <strings.h>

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
    float alturaBotao = altura / 11.0f;

    Rectangle btnIniciar = {
        (largura - (2.0f * largura / 3.0f)),
        (altura * 0.45f),
        (largura / 3.0f),
        alturaBotao};

    Rectangle btnRanking = {
        (largura - (2.0f * largura / 3.0f)),
        (altura * 0.60f),
        (largura / 3.0f),
        alturaBotao};

    Rectangle btnSair = {
        (largura - (2.0f * largura / 3.0f)),
        (altura * 0.75f),
        (largura / 3.0f),
        alturaBotao};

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

    // Botão 2: Ranking
    if (CheckCollisionPointRec(mouse, btnRanking))
    {
        DrawRectangleRounded(btnRanking, 0.3f, 12, DARKBLUE);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            opcao = 3;
        }
    }
    else
    {
        DrawRectangleRounded(btnRanking, 0.3f, 12, BLUE);
    }

    int larguraTextoRanking = MeasureText("Ranking", tamanhoFonteBotao);
    DrawText(
        "Ranking",
        (int)(btnRanking.x + (btnRanking.width - larguraTextoRanking) / 2.0f),
        (int)(btnRanking.y + (btnRanking.height - tamanhoFonteBotao) / 2.0f),
        tamanhoFonteBotao,
        WHITE);

    // Botão 3: Sair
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
int telaplacar(int tempo)
{
    char relogio[10] = {0};
    char relogiomelhores[10];
    snprintf(relogio, 10, "%02d:%02d", (tempo / 3600), (tempo % 3600) / 60);

    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
    int acao = 0; // 0 = permanece na tela de vitória

    Vector2 mouse = GetMousePosition();

    FILE *placar;
    placar = fopen("placar.bin", "r+");
    TIPO_PLACAR melhores;

    // Botões proporcionais lado a lado na parte inferior
    float larguraBotao = largura * 0.30f;
    float alturaBotao = altura / 11.0f;
    float posYBotao = altura * 0.80f;
    float espacoEntreBotoes = largura * 0.12f;

    float posXRecomecar = (largura - (2.0f * larguraBotao + espacoEntreBotoes)) / 2.0f;
    float posXMenu = posXRecomecar + larguraBotao + espacoEntreBotoes;

    Rectangle btnRecomecar = {posXRecomecar, posYBotao, larguraBotao, alturaBotao};
    Rectangle btnMenu = {posXMenu, posYBotao, larguraBotao, alturaBotao};

    // Tamanhos de fonte proporcionais
    int tamanhoFonteTitulo = altura / 9;
    if (tamanhoFonteTitulo < 28)
        tamanhoFonteTitulo = 28;

    int tamanhoFonteTexto = altura / 24;
    if (tamanhoFonteTexto < 14)
        tamanhoFonteTexto = 14;

    int tamanhoFonteBotao = altura / 30;
    if (tamanhoFonteBotao < 12)
        tamanhoFonteBotao = 12;

    bool hoverRecomecar = CheckCollisionPointRec(mouse, btnRecomecar);
    bool hoverMenu = CheckCollisionPointRec(mouse, btnMenu);

    if (hoverRecomecar && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        acao = 1; // Recomeçar
    }
    else if (hoverMenu && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        acao = 2; // Voltar ao menu
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    // 1. Título "VITORIA" centralizado no topo
    const char *titulo = "VITORIA";
    int larguraTitulo = MeasureText(titulo, tamanhoFonteTitulo);
    DrawText(titulo, (largura - larguraTitulo) / 2, (int)(altura * 0.08f), tamanhoFonteTitulo, BLACK);

    // 2. Template: Seu tempo
    int largSeuTempo = MeasureText(relogio, tamanhoFonteTexto);
    DrawText(relogio, (largura - largSeuTempo) / 2, (int)(altura * 0.22f), tamanhoFonteTexto, BLACK);

    // 3. Template: 5 melhores tempos
    const char *txtTituloRanking = "5 melhores tempos:";
    int largTituloRanking = MeasureText(txtTituloRanking, tamanhoFonteTexto);
    DrawText(txtTituloRanking, (largura - largTituloRanking) / 2, (int)(altura * 0.29f), tamanhoFonteTexto, BLACK);

    for (int i = 0; i < 5; i++)
    {
        fread(&melhores, sizeof(TIPO_PLACAR), 1, placar);
        snprintf(relogiomelhores, 10, "%02d:%02d", (melhores.tempo / 3600), (melhores.tempo % 3600) / 60);

        const char *linhaRanking = TextFormat("%d. %s: %s", i + 1, melhores.nome, relogiomelhores);
        int largLinha = MeasureText(linhaRanking, tamanhoFonteTexto);
        int posYLinha = (int)(altura * 0.35f) + (i * (tamanhoFonteTexto + 8));
        DrawText(linhaRanking, (largura - largLinha) / 2, posYLinha, tamanhoFonteTexto, DARKGRAY);
    }

    // 5. Botão Esquerdo: Recomeçar (retorna 1)
    if (hoverRecomecar)
    {
        DrawRectangleRounded(btnRecomecar, 0.5f, 12, DARKBLUE);
    }
    else
    {
        DrawRectangleRounded(btnRecomecar, 0.5f, 12, SKYBLUE);
    }
    const char *txtRecomecar = "Comecar";
    int largTxtRecomecar = MeasureText(txtRecomecar, tamanhoFonteBotao);
    DrawText(
        txtRecomecar,
        (int)(btnRecomecar.x + (larguraBotao - largTxtRecomecar) / 2.0f),
        (int)(btnRecomecar.y + (alturaBotao - tamanhoFonteBotao) / 2.0f),
        tamanhoFonteBotao,
        WHITE);

    // 6. Botão Direito: Voltar ao Menu (retorna 2)
    if (hoverMenu)
    {
        DrawRectangleRounded(btnMenu, 0.5f, 12, DARKBLUE);
    }
    else
    {
        DrawRectangleRounded(btnMenu, 0.5f, 12, SKYBLUE);
    }

    const char *txtMenu = "Menu";
    int largTxtMenu = MeasureText(txtMenu, tamanhoFonteBotao);
    DrawText(
        txtMenu,
        (int)(btnMenu.x + (larguraBotao - largTxtMenu) / 2.0f),
        (int)(btnMenu.y + (alturaBotao - tamanhoFonteBotao) / 2.0f),
        tamanhoFonteBotao,
        WHITE);

    EndDrawing();
    fclose(placar);
    return acao;
}

int telavitoria(int tempo)
{
    int acao = -1;
    char nome[21] = {0};
    KeyboardKey letra = 0;
    int posletra = 0;
    do
    {
        letra = 0;
        letra = GetKeyPressed();

        if (letra != 0 && posletra <= 20 && letra != 259)
        {
            nome[posletra] = letra;
            posletra++;
        }
        if (letra == 259)
        {
            posletra--;
            nome[posletra] = '\0';
        }
        printf("%s\n", nome);

        int alturatela = GetScreenHeight();
        int larguratela = GetScreenWidth();

        char relogio[10];
        conversordetempo(relogio, tempo);

        int tamanhoFonteTitulo = alturatela / 9;
        if (tamanhoFonteTitulo < 28)
        {
            tamanhoFonteTitulo = 28;
        }

        int tamanhoFonteTexto = alturatela / 24;
        if (tamanhoFonteTexto < 14)
        {
            tamanhoFonteTexto = 14;
        }

        int tamanhoFonteBotao = alturatela / 30;
        if (tamanhoFonteBotao < 12)
        {
            tamanhoFonteBotao = 12;
        }

        float larguraCaixa = 1.5f * larguratela * 0.50f;
        float alturaCaixa = 1.5f * alturatela / 11.0f;
        float posXCaixa = (larguratela - larguraCaixa) / 2.0f;
        float posYCaixa = (alturatela - alturaCaixa) / 2.0f;
        Rectangle caixaNome = (Rectangle){posXCaixa, posYCaixa, larguraCaixa, alturaCaixa};

        float larguraBotao = larguratela * 0.30f;
        float alturaBotao = alturatela / 11.0f;
        float posXBotao = (larguratela - larguraBotao) / 2.0f;
        float posYBotao = alturatela * 0.80f;

        Vector2 cursor = GetMousePosition();

        Rectangle botao = (Rectangle){posXBotao, posYBotao, larguraBotao, alturaBotao};

        bool porcimadobotao = CheckCollisionPointRec(cursor, botao);

        if (porcimadobotao && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {

            acao = -2;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        const char *titulo = "VITORIA";
        int tamanhodotitulo = MeasureText(titulo, tamanhoFonteTitulo);
        DrawText(titulo, (larguratela - tamanhodotitulo) / 2, (int)(alturatela * 0.08f), tamanhoFonteTitulo, BLACK);

        int largSeuTempo = MeasureText(relogio, tamanhoFonteTexto);
        DrawText(relogio, (larguratela - largSeuTempo) / 2, (int)(alturatela * 0.22f), tamanhoFonteTexto, BLACK);

        DrawRectangleRounded(caixaNome, 0.3f, 12, LIGHTGRAY);
        int largNome = MeasureText(nome, tamanhoFonteTexto);
        int posXNome = (int)(posXCaixa + (larguraCaixa - largNome) / 2.0f);
        int posYNome = (int)(posYCaixa + (alturaCaixa - tamanhoFonteTexto) / 2.0f);
        DrawText(nome, posXNome, posYNome, tamanhoFonteTexto, BLACK);

        if (porcimadobotao)
        {
            DrawRectangleRounded(botao, 0.5f, 12, DARKBLUE);
        }
        else
        {
            DrawRectangleRounded(botao, 0.5f, 12, BLUE);
        }

        const char *continuar = "continuar";
        int tamanhodocontinuar = MeasureText(continuar, tamanhoFonteBotao);
        int posXTexto = (int)(posXBotao + (larguraBotao - tamanhodocontinuar) / 2.0f);
        int posYTexto = (int)(posYBotao + (alturaBotao - tamanhoFonteBotao) / 2.0f);
        DrawText(continuar, posXTexto, posYTexto, tamanhoFonteBotao, BLACK);

        EndDrawing();
    } while (acao != -2);
    TIPO_PLACAR jogador;
    strcpy(jogador.nome, nome);
    jogador.tempo = tempo;
    ordenarrank(jogador);

    return acao;
}