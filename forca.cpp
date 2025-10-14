#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Desenha o boneco na forca
void boneco(int erros) {
    cout << "  _______" << endl;
    cout << " |/      |" << endl;

    if (erros >= 1) cout << " |      ( )" << endl;
    else cout << " |" << endl;

    if (erros == 2) cout << " |       |" << endl;
    else if (erros == 3) cout << " |      /|" << endl;
    else if (erros >= 4) cout << " |      /|\\" << endl;
    else cout << " |" << endl;

    if (erros == 5) cout << " |      /" << endl;
    else if (erros >= 6) cout << " |      / \\" << endl;
    else cout << " |" << endl;

    cout << " |" << endl;
    cout << "|" << endl;
}

int main() {
    string palavra;
    cout << "Digite a palavra da forca: ";
    cin >> palavra;

    // Converte pra minúsculo
    for (char &c : palavra) {
        c = tolower(c);
    }

    // Limpa a tela(pra nao aparecer a palavra)
    for (int i = 0; i < 50; i++) cout << "\n";

    string palavraAtual(palavra.size(), '_');
    vector<char> tentadas;
    vector<char> erradas;
    int erros = 0, maxErros = 6;
    char letra;

    cout << "=== Jogo da Forca ===" << endl;

    while (erros < maxErros && palavraAtual != palavra) {
        boneco(erros);

        cout << "\nPalavra: ";
        for (char c : palavraAtual) cout << c << " ";
        cout << endl;

        cout << "Tentativas: " << maxErros - erros << endl;

        if (!erradas.empty()) {
            cout << "Erradas: ";
            for (char c : erradas) cout << c << " ";
            cout << endl;
        }

        cout << "Digite uma letra: ";
        cin >> letra;
        letra = tolower(letra);

        // Verifica se já tentou
        bool jaTentou = false;
        for (char c : tentadas) {
            if (c == letra) {
                jaTentou = true;
                break;
            }
        }

        if (jaTentou) {
            cout << "Ja tentou essa. Tente outra." << endl;
            continue; 
        }

        tentadas.push_back(letra);

        bool achou = false;
        for (size_t i = 0; i < palavra.size(); i++) {
            if (palavra[i] == letra && palavraAtual[i] == '_') {
                palavraAtual[i] = letra;
                achou = true;
            }
        }

        if (!achou) {
            erradas.push_back(letra);
            erros++;
            cout << "Errou! Letra nao existe." << endl;
        } else {
            cout << "Acertou!" << endl;
        }
    }

    boneco(erros);

    if (palavraAtual == palavra) {
        cout << "\nParabens! A palavra era: " << palavra << endl;
    } else {
        cout << "\nPerdeu! A palavra era: " << palavra << endl;
    }

    return 0;
}