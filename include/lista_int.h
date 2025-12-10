#ifndef LISTA_INT_H
#define LISTA_INT_H

struct ListaInt {
    int *dados;
    int tamanho;
    int capacidade;
};

void lista_init(ListaInt &l, int capInicial);
void lista_free(ListaInt &l);
void lista_push_back(ListaInt &l, int valor);
bool lista_contem(const ListaInt &l, int valor);
void lista_clear(ListaInt &l);

//copia conteudo de orig para dest (realocando dest)
void lista_copia(const ListaInt &orig, ListaInt &dest);


#endif
