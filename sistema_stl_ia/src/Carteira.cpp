#include "Carteira.hpp"

#include <algorithm>
#include <functional>
#include <set>
#include <sstream>
#include <stdexcept>

// Auxiliares que existem só neste arquivo: pegam o mês e o ano de uma
// data "DD/MM/AAAA" (a data já passou pela dataValida no registro).
static int extrairMes(const string& data) {
    return (data[3] - '0') * 10 + (data[4] - '0');
}

static int extrairAno(const string& data) {
    return (data[6] - '0') * 1000 + (data[7] - '0') * 100
         + (data[8] - '0') * 10 + (data[9] - '0');
}

static bool espacoBranco(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static string removerEspacos(const string& texto) {
    string::size_type inicio = 0;
    while (inicio < texto.size()
           && espacoBranco(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }
    string::size_type fim = texto.size();
    while (fim > inicio
           && espacoBranco(static_cast<unsigned char>(texto[fim - 1]))) {
        fim--;
    }
    return texto.substr(inicio, fim - inicio);
}

Carteira::Carteira() : proximoId(1) {
}

void Carteira::cadastrarCategoria(const string& nome, double limite) {
    string nomeLimpo = removerEspacos(nome);
    if (nomeLimpo.empty()) {
        throw invalid_argument("Nome de categoria vazio!");
    }
    if (nomeLimpo.find(';') != string::npos) {
        throw invalid_argument("Nome de categoria inválido!");
    }
    if (!limiteValido(limite)) {
        throw invalid_argument("Limite inválido!");
    }
    string chave = Categoria::normalizar(nomeLimpo);
    map<string, Categoria>::iterator it = categorias.find(chave);
    if (it != categorias.end()) {
        throw invalid_argument("Categoria já cadastrada!");
    }
    categorias[chave] = Categoria(nomeLimpo, limite);
}

const map<string, Categoria>& Carteira::listarCategorias() const {
    return categorias;
}

void Carteira::registrarGasto(const string& data, const string& descricao,
                              const string& valorTexto,
                              const string& categoria) {
    string chave = Categoria::normalizar(removerEspacos(categoria));
    map<string, Categoria>::iterator it = categorias.find(chave);
    if (it == categorias.end()) {
        throw invalid_argument("Categoria Inexistente!");
    }
    if (!descricaoValida(descricao)) {
        throw invalid_argument("Descrição vazia!");
    }
    if (!Gasto::dataValida(data)) {
        throw invalid_argument("Data inválida!");
    }

    double valor = 0.0;
    if (!valorValido(valorTexto, valor)) {
        throw invalid_argument("Valor inválido!");
    }

    Gasto gasto(proximoId, data, removerEspacos(descricao), valor,
                it->second.getNome());
    gastos.push_back(gasto);
    proximoId++;
}

const vector<Gasto>& Carteira::listarGastos() const {
    return gastos;
}

void Carteira::excluirGasto(int id) {
    Gasto procurado(id);
    vector<Gasto>::iterator it = find(gastos.begin(), gastos.end(), procurado);
    if (it == gastos.end()) {
        throw invalid_argument("Nenhum gasto encontrado com esse id!");
    }
    gastos.erase(it);
}

int Carteira::ultimoId() const {
    return proximoId - 1;
}

int Carteira::getProximoId() const {
    return proximoId;
}

void Carteira::carregarDados(const vector<Gasto>& gastosLidos,
                             const map<string, Categoria>& categoriasLidas,
                             int proximoIdLido) {
    gastos = gastosLidos;
    categorias = categoriasLidas;
    proximoId = proximoIdLido;
}

map<string, double> Carteira::totaisDoMes(int mes, int ano) const {
    map<string, double> totais;
    map<string, Categoria>::const_iterator cat;
    for (cat = categorias.begin(); cat != categorias.end(); ++cat) {
        double total = 0.0;
        for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
            const Gasto& gasto = gastos[i];
            if (extrairMes(gasto.getData()) != mes) {
                continue;
            }
            if (extrairAno(gasto.getData()) != ano) {
                continue;
            }
            if (Categoria::normalizar(gasto.getCategoria()) == cat->first) {
                total += gasto.getValor();
            }
        }
        totais[cat->second.getNome()] = total;
    }
    return totais;
}

map<string, vector<Gasto> > Carteira::gastosDoMesPorCategoria(int mes,
                                                              int ano) const {
    // Primeiro: quais categorias tiveram gasto no mês. O set não deixa
    // repetir e já entrega os nomes em ordem alfabética.
    set<string> comGasto;
    for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
        const Gasto& gasto = gastos[i];
        if (extrairMes(gasto.getData()) == mes
                && extrairAno(gasto.getData()) == ano) {
            comGasto.insert(gasto.getCategoria());
        }
    }

    // Depois: junta os gastos de cada categoria do set e ordena do maior
    // valor para o menor (no empate, a data mais recente vem primeiro).
    map<string, vector<Gasto> > porCategoria;
    set<string>::const_iterator nome;
    for (nome = comGasto.begin(); nome != comGasto.end(); ++nome) {
        vector<Gasto> doMes;
        for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
            const Gasto& gasto = gastos[i];
            if (extrairMes(gasto.getData()) == mes
                    && extrairAno(gasto.getData()) == ano
                    && gasto.getCategoria() == *nome) {
                doMes.push_back(gasto);
            }
        }
        sort(doMes.begin(), doMes.end(), greater<Gasto>());
        porCategoria[*nome] = doMes;
    }
    return porCategoria;
}

bool Carteira::acimaDoLimite(const string& categoria, int mes,
                             int ano) const {
    map<string, Categoria>::const_iterator it =
        categorias.find(Categoria::normalizar(removerEspacos(categoria)));
    if (it == categorias.end()) {
        return false;
    }

    double total = 0.0;
    for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
        const Gasto& gasto = gastos[i];
        if (extrairMes(gasto.getData()) == mes
                && extrairAno(gasto.getData()) == ano
                && Categoria::normalizar(gasto.getCategoria()) == it->first) {
            total += gasto.getValor();
        }
    }

    // Só é "acima" quando passa do limite; igual ao limite não conta.
    return total > it->second.getLimite();
}

void Carteira::alterarLimite(const string& nome, double novoLimite) {
    if (!limiteValido(novoLimite)) {
        throw invalid_argument("Limite inválido!");
    }
    map<string, Categoria>::iterator it =
        categorias.find(Categoria::normalizar(removerEspacos(nome)));
    if (it == categorias.end()) {
        throw invalid_argument("Categoria Inexistente!");
    }
    it->second.setLimite(novoLimite);
}

bool Carteira::categoriaExiste(const string& nome) const {
    return categorias.find(Categoria::normalizar(removerEspacos(nome)))
           != categorias.end();
}

bool Carteira::descricaoValida(const string& descricao) {
    return !removerEspacos(descricao).empty();
}

bool Carteira::valorValido(const string& valorTexto, double& valor) {
    istringstream stream(valorTexto);
    stream >> valor;
    if (stream.fail() || !(valor > 0.0)) {
        return false;
    }
    stream >> ws;
    return stream.eof();
}

bool Carteira::limiteValido(double limite) {
    return limite >= 0;
}
