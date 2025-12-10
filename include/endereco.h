#ifndef ENDERECO_H
#define ENDERECO_H

#include <string>

/* Registro simples de endereço bruto conforme entrada. */
struct Endereco {
    std::string idEnd;
    int idLog;
    std::string tipoLog;
    std::string log;
    std::string num;
    std::string bairro;
    std::string regiao;
    std::string cep;
    double lat;
    double lon;
};

#endif
