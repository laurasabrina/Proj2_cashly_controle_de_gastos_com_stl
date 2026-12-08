#ifndef ARQUIVO_HPP
#define ARQUIVO_HPP

#include <string>

#include "Carteira.hpp"

using namespace std;

class Arquivo {
public:
    static void salvar(const Carteira& carteira, const string& nomeArquivo);
    static void carregar(Carteira& carteira, const string& nomeArquivo);
};

#endif
