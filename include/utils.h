#ifndef UTILS_H
#define UTILS_H

#include <string>

/* Split por ';' limitado por maxCampos. */
void split_semicolon(const std::string &linha,
                     std::string campos[], int maxCampos, int &qtdCampos);

/* Split por espaços simples (sequências de espaços ignoradas). */
void split_palavras(const std::string &texto,
                    std::string palavras[], int maxPalavras, int &qtd);

/* Converte caracteres a-z para maiúsculo in-place (ASCII). */
void to_upper_inplace(std::string &s);

/* Distância euclidiana entre dois pontos (lat/lon genéricos). */
double distancia(double x1, double y1, double x2, double y2);

#endif
