#include "vetor_logradouros.h"

/* VetorLogradouros: vetor dinâmico de Logradouro com expansão por duplicação.
   Uso:
   - Inicialize com vetor_logs_init.
   - Após uso, libere com vetor_logs_free.
   - vetor_logs_obter_ou_criar agrega por idLog (evita duplicatas). */

void vetor_logs_init(VetorLogradouros &v, int capInicial) {
    if (capInicial <= 0) {          // Capacidade mínima garantida
        capInicial = 4;
    }
    v.dados = new Logradouro[capInicial]; // Aloca buffer
    v.tamanho = 0;                        // Começa vazio
    v.capacidade = capInicial;
}

void vetor_logs_free(VetorLogradouros &v) {
    if (v.dados != NULL) {          // Só libera se alocado
        delete[] v.dados;
        v.dados = NULL;
    }
    v.tamanho = 0;
    v.capacidade = 0;
}

int vetor_logs_procurar(const VetorLogradouros &v, int idLog) {
    for (int i = 0; i < v.tamanho; ++i) {      // Busca linear
        if (v.dados[i].idLog == idLog) {
            return i;                          // Encontrado
        }
    }
    return -1;                                 // Ausente
}

int vetor_logs_obter_ou_criar(VetorLogradouros &v, int idLog,
                              const std::string &nome,
                              const std::string &tipoLog) {
    int idx = vetor_logs_procurar(v, idLog);
    if (idx != -1) {                // Já existe: reutiliza
        return idx;
    }

    if (v.tamanho >= v.capacidade) {      // Necessário crescer?
        int novaCap = v.capacidade * 2;
        if (novaCap <= 0) {
            novaCap = 4;
        }
        Logradouro *novo = new Logradouro[novaCap]; // Novo buffer
        for (int i = 0; i < v.tamanho; ++i) {
            novo[i] = v.dados[i];               // Copia elementos
        }
        delete[] v.dados;                       // Descarta antigo
        v.dados = novo;
        v.capacidade = novaCap;
    }

    idx = v.tamanho;                            // Próxima posição livre
    logradouro_init(v.dados[idx], idLog, nome, tipoLog); // Inicializa registro
    v.tamanho++;                                // Atualiza tamanho lógico
    return idx;
}
