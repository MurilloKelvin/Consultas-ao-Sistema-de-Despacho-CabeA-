#include "logradouro.h"

/* Operações básicas de agregação para Logradouro. */

void logradouro_init(Logradouro &log, int idLog, const std::string &nome,
                     const std::string &tipoLog) {
    log.idLog = idLog;
    log.nome = nome;
    log.tipoLog = tipoLog;
    log.qtdEnderecos = 0;
    log.somaLat = 0.0;
    log.somaLon = 0.0;
    log.mediaLat = 0.0;
    log.mediaLon = 0.0;
}

void logradouro_adiciona_endereco(Logradouro &log, double lat, double lon) {
    log.qtdEnderecos++;
    log.somaLat += lat;       // Soma incremental
    log.somaLon += lon;
}

void logradouro_calcula_media(Logradouro &log) {
    if (log.qtdEnderecos > 0) {
        log.mediaLat = log.somaLat / log.qtdEnderecos;
        log.mediaLon = log.somaLon / log.qtdEnderecos;
    }
}
