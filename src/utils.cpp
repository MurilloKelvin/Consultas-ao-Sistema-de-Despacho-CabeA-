#include "utils.h"
#include "cmath" 

/* Fun��es utilit�rias de parsing simples e transforma��o de texto. */

void split_semicolon(const std::string &linha,
                     std::string campos[], int maxCampos, int &qtdCampos) {
    qtdCampos = 0;
    std::size_t start = 0;
    while (qtdCampos < maxCampos) {
        std::size_t pos = linha.find(';', start);       // Localiza delimitador
        if (pos == std::string::npos) {                 // �ltimo campo
            campos[qtdCampos] = linha.substr(start);
            qtdCampos++;
            break;
        } else {
            campos[qtdCampos] = linha.substr(start, pos - start); // Extrai campo
            qtdCampos++;
            start = pos + 1;                                     // Avan�a in�cio
        }
    }
}

void split_palavras(const std::string &texto,
                    std::string palavras[], int maxPalavras, int &qtd) {
    qtd = 0;
    std::size_t i = 0;
    int n = (int)texto.size();

    while (i < (std::size_t)n && qtd < maxPalavras) {
        while (i < (std::size_t)n && texto[i] == ' ') {      // Ignora espa�os
            i++;
        }
        if (i >= (std::size_t)n) break;

        std::size_t inicio = i;
        while (i < (std::size_t)n && texto[i] != ' ') {      // Avan�a palavra
            i++;
        }
        std::size_t fim = i;
        palavras[qtd] = texto.substr(inicio, fim - inicio);  // Registra palavra
        qtd++;
    }
}

void to_upper_inplace(std::string &s) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c >= 'a' && c <= 'z') {
            s[i] = (char)(c - 'a' + 'A'); // Converte manualmente (ASCII)
        }
    }
}

double distancia(double x1, double y1, double x2, double y2) {
    double dx = x1 - x2;
    double dy = y1 - y2;
    return std::sqrt(dx * dx + dy * dy); // Dist�ncia euclidiana
}
