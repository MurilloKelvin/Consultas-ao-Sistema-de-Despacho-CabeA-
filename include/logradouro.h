#ifndef LOGRADOURO_H
#define LOGRADOURO_H

#include <string>

/* Logradouro: agrega vários endereços para calcular centro médio. */
struct Logradouro {
    int idLog;
    std::string nome;
    std::string tipoLog;
    int qtdEnderecos;
    double somaLat;
    double somaLon;
    double mediaLat;
    double mediaLon;
};

// Inicializa campos acumuladores
void logradouro_init(Logradouro &log, int idLog, const std::string &nome,
                     const std::string &tipoLog);

// Acumula endereço (somatório + contagem)
void logradouro_adiciona_endereco(Logradouro &log, double lat, double lon);

// Calcula médias (se houver ao menos 1 endereço)
void logradouro_calcula_media(Logradouro &log);

#endif
