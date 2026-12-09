#include "Arquivo.hpp"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Categoria.hpp"
#include "Gasto.hpp"

using namespace std;

void Arquivo::salvar(const Carteira& carteira, const string& nomeArquivo) {
    string nomeTemporario = nomeArquivo + ".tmp";
    ofstream arquivo(nomeTemporario.c_str());
    if (!arquivo) {
        throw runtime_error("Não foi possível salvar " + nomeArquivo);
    }

    arquivo << setprecision(15);
    arquivo << "N;" << carteira.getProximoId() << "\n";

    const map<string, Categoria>& categorias = carteira.listarCategorias();
    map<string, Categoria>::const_iterator cat;
    for (cat = categorias.begin(); cat != categorias.end(); ++cat) {
        arquivo << "C;" << cat->second.getNome() << ";"
                << cat->second.getLimite() << "\n";
    }

    const vector<Gasto>& gastos = carteira.listarGastos();
    for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
        const Gasto& gasto = gastos[i];
        arquivo << "G;" << gasto.getId() << ";"
                << gasto.getData() << ";"
                << gasto.getValor() << ";"
                << gasto.getCategoria() << ";"
                << gasto.getDescricao() << "\n";
    }

    arquivo.close();
    if (!arquivo) {
        remove(nomeTemporario.c_str());
        throw runtime_error("Não foi possível salvar " + nomeArquivo);
    }

    if (rename(nomeTemporario.c_str(), nomeArquivo.c_str()) != 0) {
        remove(nomeTemporario.c_str());
        throw runtime_error("Não foi possível salvar " + nomeArquivo);
    }
}

void Arquivo::carregar(Carteira& carteira, const string& nomeArquivo) {
    ifstream arquivo(nomeArquivo.c_str());
    if (!arquivo) {
        return;
    }

    vector<Gasto> gastos;
    map<string, Categoria> categorias;
    int proximoId = 1;
    bool temContador = false;

    string linha;
    while (getline(arquivo, linha)) {
        if (linha.empty()) {
            continue;
        }

        istringstream campos(linha);
        string tag;
        getline(campos, tag, ';');

        if (tag == "N") {
            string texto;
            getline(campos, texto, ';');
            istringstream leitor(texto);
            leitor >> proximoId;
            if (leitor.fail() || proximoId < 1) {
                throw runtime_error("Arquivo de dados inválido");
            }
            leitor >> ws;
            if (!leitor.eof()) {
                throw runtime_error("Arquivo de dados inválido");
            }
            if (campos.peek() != EOF) {
                throw runtime_error("Arquivo de dados inválido");
            }
            temContador = true;
        } else if (tag == "C") {
            string nome;
            string textoLimite;
            getline(campos, nome, ';');
            getline(campos, textoLimite, ';');
            double limite = 0.0;
            istringstream leitor(textoLimite);
            leitor >> limite;
            if (nome.empty() || leitor.fail() || limite < 0.0) {
                throw runtime_error("Arquivo de dados inválido");
            }
            leitor >> ws;
            if (!leitor.eof()) {
                throw runtime_error("Arquivo de dados inválido");
            }
            if (campos.peek() != EOF) {
                throw runtime_error("Arquivo de dados inválido");
            }
            categorias[Categoria::normalizar(nome)] = Categoria(nome, limite);
        } else if (tag == "G") {
            string textoId;
            string data;
            string textoValor;
            string categoria;
            string descricao;
            getline(campos, textoId, ';');
            getline(campos, data, ';');
            getline(campos, textoValor, ';');
            getline(campos, categoria, ';');
            getline(campos, descricao);

            int id = 0;
            double valor = 0.0;
            istringstream leitorId(textoId);
            leitorId >> id;
            if (leitorId.fail() || id <= 0) {
                throw runtime_error("Arquivo de dados inválido");
            }
            leitorId >> ws;
            if (!leitorId.eof()) {
                throw runtime_error("Arquivo de dados inválido");
            }

            istringstream leitorValor(textoValor);
            leitorValor >> valor;
            if (leitorValor.fail() || valor <= 0.0) {
                throw runtime_error("Arquivo de dados inválido");
            }
            leitorValor >> ws;
            if (!leitorValor.eof()) {
                throw runtime_error("Arquivo de dados inválido");
            }

            if (!Gasto::dataValida(data) || categoria.empty()
                    || descricao.empty()) {
                throw runtime_error("Arquivo de dados inválido");
            }

            gastos.push_back(Gasto(id, data, descricao, valor, categoria));
        } else {
            throw runtime_error("Arquivo de dados inválido");
        }
    }

    if (!arquivo.eof()) {
        throw runtime_error("Não foi possível ler " + nomeArquivo);
    }

    vector<Gasto> gastosCorrigidos;
    set<int> idsLidos;
    int maiorId = 0;
    for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
        const Gasto& gasto = gastos[i];
        if (!idsLidos.insert(gasto.getId()).second) {
            throw runtime_error("Arquivo de dados inválido");
        }
        map<string, Categoria>::const_iterator catIt =
            categorias.find(Categoria::normalizar(gasto.getCategoria()));
        if (catIt == categorias.end()) {
            throw runtime_error("Arquivo de dados inválido");
        }
        gastosCorrigidos.push_back(Gasto(gasto.getId(), gasto.getData(),
                                         gasto.getDescricao(),
                                         gasto.getValor(),
                                         catIt->second.getNome()));
        if (gasto.getId() > maiorId) {
            maiorId = gasto.getId();
        }
    }
    gastos = gastosCorrigidos;

    if (!temContador || proximoId <= maiorId) {
        proximoId = maiorId + 1;
    }

    carteira.carregarDados(gastos, categorias, proximoId);
}
