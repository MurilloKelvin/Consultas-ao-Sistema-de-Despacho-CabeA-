#include "palavra.h"

/* Índice AVL de palavras: insere termos e lista de logradouros associados. */

static int altura(PalavraNode *n) {
    if (n == 0) return 0;
    return n->altura;
}

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int fator_balanceamento(PalavraNode *n) {
    if (n == 0) return 0;
    return altura(n->esq) - altura(n->dir); // Positivo: mais pesado à esquerda
}

static PalavraNode* rotacao_direita(PalavraNode *y) {
    PalavraNode *x = y->esq;
    PalavraNode *T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    y->altura = 1 + max_int(altura(y->esq), altura(y->dir));
    x->altura = 1 + max_int(altura(x->esq), altura(x->dir));
    return x;
}

static PalavraNode* rotacao_esquerda(PalavraNode *x) {
    PalavraNode *y = x->dir;
    PalavraNode *T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    x->altura = 1 + max_int(altura(x->esq), altura(x->dir));
    y->altura = 1 + max_int(altura(y->esq), altura(y->dir));
    return y;
}

void palavra_init(PalavraNode* &raiz) {
    raiz = 0;
}

PalavraNode* palavra_buscar(PalavraNode *raiz, const std::string &p) {
    PalavraNode *atual = raiz;
    while (atual != 0) {                 // Caminho binário
        if (p == atual->palavra) {
            return atual;
        } else if (p < atual->palavra) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return 0;                            // Não encontrado
}

static PalavraNode* criar_no(const std::string &p, int idxLog) {
    PalavraNode *no = new PalavraNode;
    no->palavra = p;
    lista_init(no->logradouros, 4);      // Lista inicial
    lista_push_back(no->logradouros, idxLog);
    no->esq = 0;
    no->dir = 0;
    no->altura = 1;
    return no;
}

static PalavraNode* inserir_rec(PalavraNode *no, const std::string &p, int idxLog) {
    if (no == 0) {
        return criar_no(p, idxLog);      // Novo termo
    }

    if (p < no->palavra) {
        no->esq = inserir_rec(no->esq, p, idxLog);
    } else if (p > no->palavra) {
        no->dir = inserir_rec(no->dir, p, idxLog);
    } else {
        if (!lista_contem(no->logradouros, idxLog)) { // Evita duplicata
            lista_push_back(no->logradouros, idxLog);
        }
        return no;                        // Sem rebalanceamento adicional
    }

    no->altura = 1 + max_int(altura(no->esq), altura(no->dir));
    int fb = fator_balanceamento(no);

    // Casos clássicos de rotação AVL
    if (fb > 1 && p < no->esq->palavra) {
        return rotacao_direita(no);      // Left-Left
    }
    if (fb < -1 && p > no->dir->palavra) {
        return rotacao_esquerda(no);     // Right-Right
    }
    if (fb > 1 && p > no->esq->palavra) { // Left-Right
        no->esq = rotacao_esquerda(no->esq);
        return rotacao_direita(no);
    }
    if (fb < -1 && p < no->dir->palavra) { // Right-Left
        no->dir = rotacao_direita(no->dir);
        return rotacao_esquerda(no);
    }

    return no;                            // Já balanceado
}

void palavra_inserir(PalavraNode* &raiz, const std::string &p, int idxLog) {
    raiz = inserir_rec(raiz, p, idxLog);
}

static void destruir_rec(PalavraNode *no) {
    if (no == 0) return;
    destruir_rec(no->esq);
    destruir_rec(no->dir);
    lista_free(no->logradouros);          // Libera lista associada
    delete no;
}

void palavra_destruir(PalavraNode* &raiz) {
    destruir_rec(raiz);
    raiz = 0;
}
