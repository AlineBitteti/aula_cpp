#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <fstream>

using namespace std;

struct Pos { int x, y; };

int lar = 20, alt = 10;
vector<Pos> cobra = {{5,5}};
Pos comida = {10,5};
int dirX = 1, dirY = 0;
int pts = 0;

string nome;
string recNome = "Nenhum";
int recPts = 0;

// Esconde cursor que voces pediram na última reunião
void escondeCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

// Carrega recorde(também pedido)
void carregaRec() {
    ifstream arq("recorde.txt");
    if (arq.is_open()) {
        arq >> recNome >> recPts;
        arq.close();
    }
}

// Salva recorde
void salvaRec() {
    ofstream arq("recorde.txt");
    if (arq.is_open()) {
        arq << recNome << " " << recPts;
        arq.close();
    }
}

// Desenha tela
void desenho() {
    COORD pos = {0,0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

    cout << "Jogador: " << nome << "  Pontos: " << pts 
         << "  \tRecorde: " << recNome << " - " << recPts << " pts\n";

    for (int y=0; y<alt; y++) {
        for (int x=0; x<lar; x++) {
            bool printou = false;
            if (x == comida.x && y == comida.y) {
                cout << "C"; printou = true;
            }
            for (auto &p : cobra) {
                if (p.x == x && p.y == y) {
                    cout << "O"; printou = true;
                }
            }
            if (!printou) cout << ".";
        }
        cout << "\n";
    }
}

// Pega tecla
void input() {
    if (_kbhit()) {
        char tecla = _getch();
        if (tecla == 'w') { dirX=0; dirY=-1; }
        if (tecla == 's') { dirX=0; dirY=1; }
        if (tecla == 'a') { dirX=-1; dirY=0; }
        if (tecla == 'd') { dirX=1; dirY=0; }
    }
}

// Nova comida(como Daniel percebeu, não verificava se era parte do corpo da cobra)
void novaComida() {
    while (true) {
        int x = rand() % lar;
        int y = rand() % alt;
        bool temCorpo = false;
        for (auto &p : cobra) {
            if (p.x == x && p.y == y) {
                temCorpo = true;
                break;
            }
        }
        if (!temCorpo) {
            comida.x = x;
            comida.y = y;
            break;
        }
    }
}

// Atualiza jogo
void atualiza() {
    Pos novaCabeca = { cobra[0].x + dirX, cobra[0].y + dirY };

    // bateu na parede
    if (novaCabeca.x<0 || novaCabeca.x>=lar || novaCabeca.y<0 || novaCabeca.y>=alt) {
        cout << "Fim de Jogo!\n";
        if (pts > recPts) {
            recPts = pts;
            recNome = nome;
            salvaRec();
            cout << "Novo recorde! Parabens " << nome << " com " << pts << " pontos!\n";
        }
        exit(0);
    }

    // bateu no corpo
    for (auto &p : cobra) {
        if (p.x == novaCabeca.x && p.y == novaCabeca.y) {
            cout << "Fim de Jogo!\n";
            if (pts > recPts) {
                recPts = pts;
                recNome = nome;
                salvaRec();
                cout << "Novo recorde! Parabens " << nome << " com " << pts << " pontos!\n";
            }
            exit(0);
        }
    }

    // comeu comida
    if (novaCabeca.x == comida.x && novaCabeca.y == comida.y) {
        cobra.insert(cobra.begin(), novaCabeca);
        pts++;
        novaComida();
    } else {
        cobra.insert(cobra.begin(), novaCabeca);
        cobra.pop_back();
    }
}

int main() {
    cout << "Digite seu nome: ";
    cin >> nome;
    escondeCursor();
    carregaRec();

    while (true) {
        desenho();
        input();
        atualiza();
        Sleep(180);
    }

    return 0;
}