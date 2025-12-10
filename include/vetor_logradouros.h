#ifndef VETOR_LOGRADOUROS_H
#define VETOR_LOGRADOUROS_H

#include "logradouro.h"
#include <string>

/* VetorLogradouros: armazenamento dinâmico de Logradouro (sem ordenação). */
struct VetorLogradouros {
    Logradouro *dados;
    int tamanho;
    int capacidade;
};

void vetor_logs_init(VetorLogradouros &v, int capInicial);
void vetor_logs_free(VetorLogradouros &v);

// Retorna índice do idLog ou -1 se não encontrado
int vetor_logs_procurar(const VetorLogradouros &v, int idLog);

// Retorna índice; cria registro caso não exista (expande se necessário)
int vetor_logs_obter_ou_criar(VetorLogradouros &v, int idLog,
                              const std::string &nome,
                              const std::string &tipoLog);

#endif
