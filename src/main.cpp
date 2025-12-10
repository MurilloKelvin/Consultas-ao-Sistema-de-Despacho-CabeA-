#include <iostream>
#include <string>
#include <cstdlib>

#include "endereco.h"
#include "logradouro.h"
#include "vetor_logradouros.h"
#include "lista_int.h"
#include "palavra.h"
#include "consulta.h"
#include "utils.h"

/* Pipeline principal:
   1. Carrega endereços.
   2. Agrega por logradouro (centro médio).
   3. Indexa palavras em AVL.
   4. Processa consultas, intersecta termos, ordena por distância. */

struct Resultado {
    int idxLog;
    double dist;
};

// Quicksort custom: ordena por distância e depois por idLog
void troca(Resultado &a, Resultado &b) {
    Resultado tmp = a;
    a = b;
    b = tmp;
}

bool menor_resultado(const Resultado &a, const Resultado &b,
                     Logradouro *logs) {
    if (a.dist < b.dist) return true;
    if (a.dist > b.dist) return false;
    return logs[a.idxLog].idLog < logs[b.idxLog].idLog; // Desempate
}

int particiona(Resultado vet[], int inicio, int fim, Logradouro *logs) {
    Resultado pivo = vet[fim];
    int i = inicio - 1;
    for (int j = inicio; j < fim; ++j) {
        if (menor_resultado(vet[j], pivo, logs)) {
            i++;
            troca(vet[i], vet[j]);
        }
    }
    troca(vet[i + 1], vet[fim]);
    return i + 1;
}

void quicksort(Resultado vet[], int inicio, int fim, Logradouro *logs) {
    if (inicio < fim) {
        int p = particiona(vet, inicio, fim, logs);
        quicksort(vet, inicio, p - 1, logs);
        quicksort(vet, p + 1, fim, logs);
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N;
    if (!(std::cin >> N)) {      // Falha de leitura: encerra
        return 0;
    }
    std::string linha;
    std::getline(std::cin, linha); // Consome '\n' residual

    Endereco *enderecos = new Endereco[N];

    for (int i = 0; i < N; ++i) {             // Leitura de registros
        std::getline(std::cin, linha);

        std::string campos[10];
        int qtdCampos = 0;
        split_semicolon(linha, campos, 10, qtdCampos);

        enderecos[i].idEnd   = campos[0];
        enderecos[i].idLog   = std::atoi(campos[1].c_str());
        enderecos[i].tipoLog = campos[2];
        enderecos[i].log     = campos[3];
        enderecos[i].num     = campos[4];
        enderecos[i].bairro  = campos[5];
        enderecos[i].regiao  = campos[6];
        enderecos[i].cep     = campos[7];
        enderecos[i].lat     = std::atof(campos[8].c_str());
        enderecos[i].lon     = std::atof(campos[9].c_str());
    }

    int M, R;
    std::cin >> M >> R;
    std::getline(std::cin, linha); // Consome '\n'

    // 1) Agregação por logradouro
    VetorLogradouros vlogs;
    vetor_logs_init(vlogs, N / 2 + 1); // Estimativa inicial

    for (int i = 0; i < N; ++i) {
        int idLog = enderecos[i].idLog;
        const std::string &nomeLog = enderecos[i].log;
        const std::string &tipoLog = enderecos[i].tipoLog;

        int idx = vetor_logs_obter_ou_criar(vlogs, idLog, nomeLog, tipoLog);
        logradouro_adiciona_endereco(vlogs.dados[idx],
                                     enderecos[i].lat,
                                     enderecos[i].lon);
    }

    for (int i = 0; i < vlogs.tamanho; ++i) {
        logradouro_calcula_media(vlogs.dados[i]);
    }

    delete[] enderecos; // Vetor de endereços não mais necessário

    // 2) Índice de palavras (AVL)
    PalavraNode *indicePalavras;
    palavra_init(indicePalavras);

    std::string palavras[16];
    int qtdPalavras;

    for (int i = 0; i < vlogs.tamanho; ++i) {
        std::string nome = vlogs.dados[i].nome;
        to_upper_inplace(nome); // Normalização

        split_palavras(nome, palavras, 16, qtdPalavras);

        for (int j = 0; j < qtdPalavras; ++j) {
            palavra_inserir(indicePalavras, palavras[j], i);
        }
    }

    // 3) Processamento de consultas
    std::cout << M << "\n"; // Primeira linha da saída

    for (int k = 0; k < M; ++k) {
        std::getline(std::cin, linha);
        if (linha.size() == 0) { // Linha vazia: repete iteração
            k--;
            continue;
        }

        std::string camposC[4];
        int qtdCamposC = 0;
        split_semicolon(linha, camposC, 4, qtdCamposC);

        Consulta c;
        c.idConsulta = std::atoi(camposC[0].c_str());
        c.texto      = camposC[1];
        c.latOrigem  = std::atof(camposC[2].c_str());
        c.lonOrigem  = std::atof(camposC[3].c_str());

        std::string palavrasC[16];
        int qtdPC = 0;
        to_upper_inplace(c.texto);
        split_palavras(c.texto, palavrasC, 16, qtdPC);

        bool falhou = false;
        ListaInt listas[16];
        int numListas = 0;

        for (int i = 0; i < qtdPC; ++i) {
            PalavraNode *no = palavra_buscar(indicePalavras, palavrasC[i]);
            if (no == 0) {        // Termo ausente: consulta sem resultado
                falhou = true;
                break;
            }
            lista_init(listas[numListas], no->logradouros.capacidade);
            lista_copia(no->logradouros, listas[numListas]); // Cópia defensiva
            numListas++;
        }

        if (falhou || numListas == 0) {
            std::cout << c.idConsulta << ";0\n";
            for (int i = 0; i < numListas; ++i) {
                lista_free(listas[i]);
            }
            continue;
        }

        // Interseção das listas
        ListaInt resultado;
        lista_init(resultado, listas[0].tamanho);
        lista_copia(listas[0], resultado);

        ListaInt tmp;
        lista_init(tmp, resultado.tamanho);

        for (int i = 1; i < numListas; ++i) {
            lista_clear(tmp);
            for (int a = 0; a < resultado.tamanho; ++a) {
                int idxLog = resultado.dados[a];
                if (lista_contem(listas[i], idxLog)) {
                    lista_push_back(tmp, idxLog);
                }
            }
            lista_copia(tmp, resultado); // Atualiza resultado
        }

        for (int i = 0; i < numListas; ++i) {
            lista_free(listas[i]);
        }
        lista_free(tmp);

        if (resultado.tamanho == 0) {
            std::cout << c.idConsulta << ";0\n";
            lista_free(resultado);
            continue;
        }

        int qtdResultados = resultado.tamanho;
        Resultado *vetRes = new Resultado[qtdResultados];

        for (int i = 0; i < qtdResultados; ++i) {
            int idxLog = resultado.dados[i];
            double d = distancia(c.latOrigem, c.lonOrigem,
                                 vlogs.dados[idxLog].mediaLat,
                                 vlogs.dados[idxLog].mediaLon);
            vetRes[i].idxLog = idxLog;
            vetRes[i].dist = d;
        }

        quicksort(vetRes, 0, qtdResultados - 1, vlogs.dados);

        int qtdImprimir = qtdResultados;
        if (qtdImprimir > R) {
            qtdImprimir = R;
        }

        std::cout << c.idConsulta << ";" << qtdImprimir << "\n";
        for (int i = 0; i < qtdImprimir; ++i) {
            int idxLog = vetRes[i].idxLog;
            std::cout << vlogs.dados[idxLog].idLog << ";"
                      << vlogs.dados[idxLog].nome << "\n";
        }

        delete[] vetRes;
        lista_free(resultado);
    }

    // limpa estruturas globais
    palavra_destruir(indicePalavras);
    vetor_logs_free(vlogs);

    return 0;
}
