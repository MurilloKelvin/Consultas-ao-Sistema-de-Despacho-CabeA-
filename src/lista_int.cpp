#include "lista_int.h"
#include <cstdlib> 

/* Implementa��o de lista din�mica simples de inteiros (ListaInt).
   Conven��es:
   - Inicialize com lista_init.
   - Libere recursos com lista_free.
   - Crescimento autom�tico por duplica��o de capacidade. */

void lista_init(ListaInt &l, int capInicial) {
    if (capInicial <= 0) { // Ajusta capacidade inv�lida para m�nimo
        capInicial = 4;
    }
    l.dados = new int[capInicial]; // Aloca armazenamento
    l.tamanho = 0;                 // Come�a vazia
    l.capacidade = capInicial;     // Registra capacidade
}

void lista_free(ListaInt &l) {
    if (l.dados != NULL) { // Libera somente se houver aloca��o
        delete[] l.dados;
        l.dados = NULL;    // Evita ponteiro pendente
    }
    l.tamanho = 0;
    l.capacidade = 0;
}

void lista_push_back(ListaInt &l, int valor) {
    if (l.tamanho >= l.capacidade) {        // Necess�rio crescer?
        int novaCap = l.capacidade * 2;     // Estrat�gia: duplicar
        if (novaCap <= 0) {                 // Salvaguarda degenerada
            novaCap = 4;
        }
        int *novo = new int[novaCap];       // Novo buffer
        for (int i = 0; i < l.tamanho; ++i) {
            novo[i] = l.dados[i];           // Copia elementos existentes
        }
        delete[] l.dados;                   // Descarta antigo
        l.dados = novo;
        l.capacidade = novaCap;
    }
    l.dados[l.tamanho] = valor;             // Insere no final
    l.tamanho++;                            // Atualiza tamanho l�gico
}

bool lista_contem(const ListaInt &l, int valor) {
    for (int i = 0; i < l.tamanho; ++i) {   // Varredura linear
        if (l.dados[i] == valor) {
            return true;                    // Encontrado
        }
    }
    return false;                           // Ausente
}

void lista_clear(ListaInt &l) {
    l.tamanho = 0;                          // Esvazia logicamente (mant�m capacidade)
}

void lista_copia(const ListaInt &orig, ListaInt &dest) {
    lista_free(dest);                       // Limpa destino anterior
    if (orig.capacidade <= 0) {             // Origem inv�lida ou n�o inicializada
        dest.dados = NULL;
        dest.tamanho = 0;
        dest.capacidade = 0;
        return;
    }
    dest.dados = new int[orig.capacidade];  // Aloca capacidade igual
    dest.capacidade = orig.capacidade;
    dest.tamanho = orig.tamanho;
    for (int i = 0; i < orig.tamanho; ++i) {
        dest.dados[i] = orig.dados[i];      // C�pia profunda
    }
}
