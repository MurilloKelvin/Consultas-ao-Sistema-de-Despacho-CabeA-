#ifndef PALAVRA_H
#define PALAVRA_H

#include <string>
#include "lista_int.h"

/* Nó de árvore AVL de palavras indexando logradouros por termo. */
struct PalavraNode {
    std::string palavra;
    ListaInt logradouros; // índices no VetorLogradouros
    PalavraNode *esq;
    PalavraNode *dir;
    int altura;
};

// Inicializa raiz (ponteiro nulo)
void palavra_init(PalavraNode* &raiz);

// Busca palavra (retorna nó ou 0)
PalavraNode* palavra_buscar(PalavraNode *raiz, const std::string &p);

// Insere palavra; associa idxLog (evita duplicatas na lista)
void palavra_inserir(PalavraNode* &raiz, const std::string &p, int idxLog);

// Libera toda a árvore
void palavra_destruir(PalavraNode* &raiz);

#endif
