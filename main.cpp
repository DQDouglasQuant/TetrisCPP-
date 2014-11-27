#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_W 10
#define BOARD_H 20
#define CELL_SIZE 30

int board[BOARD_H][BOARD_W];
int score = 0;
bool gameOver = false;
int timerDelay = 800; // Desce a cada 800ms inicialmente

// As 7 pecas classicas (I, J, L, O, S, T, Z) definidas em matrizes 4x4
const int SHAPES[7][4][4] = {
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}}, // 1: I
    {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, // 2: J
    {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, // 3: L
    {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}, // 4: O
    {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}}, // 5: S
    {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, // 6: T
    {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}  // 7: Z
};

// Cores das pecas
COLORREF COLORS[8] = {
    RGB(30, 30, 30),     // 0: Fundo
    RGB(0, 255, 255),    // 1: Ciano (I)
    RGB(0, 0, 255),      // 2: Azul (J)
    RGB(255, 165, 0),    // 3: Laranja (L)
    RGB(255, 255, 0),    // 4: Amarelo (O)
    RGB(0, 255, 0),      // 5: Verde (S)
    RGB(160, 32, 240),   // 6: Roxo (T)
    RGB(255, 0, 0)       // 7: Vermelho (Z)
};

struct Piece {
    int shape[4][4];
    int x, y;
    int color;
} current;

void NewPiece() {
    int type = rand() % 7;
    for(int i=0; i<4; i++)
        for(int j=0; j<4; j++)
            current.shape[i][j] = SHAPES[type][i][j];
    
    current.color = type + 1;
    current.x = BOARD_W / 2 - 2;
    current.y = 0;
}

// Checa se a peca atual pode existir na posicao desejada
bool CheckCollision(int piece[4][4], int x, int y) {
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            if (piece[i][j]) {
                int nx = x + j;
                int ny = y + i;
                if (nx < 0 || nx >= BOARD_W || ny >= BOARD_H) return true; // Bateu nas paredes/chao
                if (ny >= 0 && board[ny][nx]) return true; // Bateu em outra peca
            }
        }
    }
    return false;
}

// Gira a matriz 4x4
void RotatePiece() {
    int temp[4][4];
    for (int i=0; i<4; i++)
        for (int j=0; j<4; j++)
            temp[j][3-i] = current.shape[i][j];
            
    if (!CheckCollision(temp, current.x, current.y)) {
        for (int i=0; i<4; i++)
            for (int j=0; j<4; j++)
                current.shape[i][j] = temp[i][j];
    }
}

void UpdateTitle(HWND hwnd) {
    char title[100];
    sprintf(title, "Tetris 2012 - Score: %d", score);
    SetWindowText(hwnd, title);
}

void ClearLines(HWND hwnd) {
    int linesCleared = 0;
    for (int i = BOARD_H - 1; i >= 0; i--) {
        bool full = true;
        for (int j = 0; j < BOARD_W; j++) {
            if (board[i][j] == 0) full = false;
        }
        if (full) {
            linesCleared++;
            // Empurra tudo pra baixo
            for (int k = i; k > 0; k--) {
                for (int j = 0; j < BOARD_W; j++) {
                    board[k][j] = board[k-1][j];
                }
            }
            // Zera a primeira linha
            for (int j = 0; j < BOARD_W; j++) board[0][j] = 0;
            i++; // Verifica a mesma linha novamente
        }
    }
    
    if (linesCleared > 0) {
        score += linesCleared * 100; // Pontua
        if (timerDelay > 200) timerDelay -= linesCleared * 10; // Acelera o jogo
        SetTimer(hwnd, 1, timerDelay, NULL);
        UpdateTitle(hwnd);
    }
}

void MergePiece(HWND hwnd) {
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            if (current.shape[i][j]) {
                if (current.y + i < 0) {
                    gameOver = true; // Empilhou ate o topo
                } else {
                    board[current.y + i][current.x + j] = current.color;
                }
            }
        }
    }
    if (!gameOver) {
        ClearLines(hwnd);
        NewPiece();
        if (CheckCollision(current.shape, current.x, current.y)) {
            gameOver = true; // Nasceu e ja colidiu
        }
    }
}

void ResetGame(HWND hwnd) {
    for (int i=0; i<BOARD_H; i++)
        for (int j=0; j<BOARD_W; j++)
            board[i][j] = 0;
            
    score = 0;
    timerDelay = 800;
    gameOver = false;
    NewPiece();
    SetTimer(hwnd, 1, timerDelay, NULL);
    UpdateTitle(hwnd);
}

// Renderizaçao avançada (Double Buffering)
void DrawGame(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBitmap = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);

    // Pinta o fundo geral
    HBRUSH bgBrush = CreateSolidBrush(RGB(15, 15, 15));
    FillRect(memDC, &rc, bgBrush);
    DeleteObject(bgBrush);

    // Desenha o Tabuleiro com os blocos mortos
    for (int i=0; i<BOARD_H; i++) {
        for (int j=0; j<BOARD_W; j++) {
            if (board[i][j]) {
                HBRUSH br = CreateSolidBrush(COLORS[board[i][j]]);
                RECT r = { j*CELL_SIZE + 1, i*CELL_SIZE + 1, (j+1)*CELL_SIZE - 1, (i+1)*CELL_SIZE - 1 };
                FillRect(memDC, &r, br);
                DeleteObject(br);
            }
        }
    }

    // Desenha a peca caindo atualmente
    if (!gameOver) {
        HBRUSH br = CreateSolidBrush(COLORS[current.color]);
        for (int i=0; i<4; i++) {
            for (int j=0; j<4; j++) {
                if (current.shape[i][j]) {
                    int px = current.x + j;
                    int py = current.y + i;
                    if (py >= 0) { // S desenha se estiver dentro da tela
                        RECT r = { px*CELL_SIZE + 1, py*CELL_SIZE + 1, (px+1)*CELL_SIZE - 1, (py+1)*CELL_SIZE - 1 };
                        FillRect(memDC, &r, br);
                    }
                }
            }
        }
        DeleteObject(br);
    }

    // Copia pra tela
    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

    // Limpeza
    SelectObject(memDC, oldBitmap);
    DeleteObject(memBitmap);
    DeleteDC(memDC);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            srand((unsigned)time(NULL));
            ResetGame(hwnd);
            return 0;

        case WM_TIMER:
            if (!gameOver) {
                if (!CheckCollision(current.shape, current.x, current.y + 1)) {
                    current.y++;
                } else {
                    MergePiece(hwnd);
                }
                if (gameOver) {
                    KillTimer(hwnd, 1);
                    InvalidateRect(hwnd, NULL, FALSE);
                    MessageBox(hwnd, "GAME OVER! Os blocos chegaram no topo.", "Fim de Jogo", MB_OK | MB_ICONERROR);
                    ResetGame(hwnd);
                } else {
                    InvalidateRect(hwnd, NULL, FALSE);
                }
            }
            return 0;

        case WM_KEYDOWN:
            if (!gameOver) {
                switch (wParam) {
                    case VK_LEFT:  
                        if (!CheckCollision(current.shape, current.x - 1, current.y)) current.x--; 
                        break;
                    case VK_RIGHT: 
                        if (!CheckCollision(current.shape, current.x + 1, current.y)) current.x++; 
                        break;
                    case VK_DOWN:  // Acelera a queda
                        if (!CheckCollision(current.shape, current.x, current.y + 1)) current.y++; 
                        break;
                    case VK_UP:    // Gira a peca
                        RotatePiece();
                        break;
                }
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawGame(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1; // Para o Double Buffering nao piscar

        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "TetrisClass";

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClass(&wc);

    // Ajusta o tamanho exato da janela para 10x20 celulas de 30px
    RECT wr = {0, 0, BOARD_W * CELL_SIZE, BOARD_H * CELL_SIZE};
    AdjustWindowRect(&wr, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Tetris 2012",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, wr.right - wr.left, wr.bottom - wr.top,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
