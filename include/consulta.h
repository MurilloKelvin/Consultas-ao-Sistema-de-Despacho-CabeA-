#ifndef CONSULTA_H
#define CONSULTA_H

#include <string>

/* Consulta: termos de busca + ponto de origem para cálculo de distância. */
struct Consulta {
    int idConsulta;
    std::string texto;
    double latOrigem;
    double lonOrigem;
};

#endif
