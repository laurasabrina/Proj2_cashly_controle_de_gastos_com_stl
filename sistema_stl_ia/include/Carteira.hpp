#ifndef CARTEIRA_HPP
#define CARTEIRA_HPP

#include <map>
#include <string>
#include <vector>

#include "Categoria.hpp"
#include "Gasto.hpp"

using namespace std;

class Carteira {
public:
    Carteira();

    void cadastrarCategoria(const string& nome, double limite);
    const map<string, Categoria>& listarCategorias() const;
    void registrarGasto(const string& data, const string& descricao,
                        const string& valorTexto, const string& categoria);
    const vector<Gasto>& listarGastos() const;
    void excluirGasto(int id);
    map<string, double> totaisDoMes(int mes, int ano) const;
    map<string, vector<Gasto> > gastosDoMesPorCategoria(int mes,
                                                        int ano) const;
    bool acimaDoLimite(const string& categoria, int mes, int ano) const;
    void alterarLimite(const string& nome, double novoLimite);
    int ultimoId() const;
    int getProximoId() const;
    void carregarDados(const vector<Gasto>& gastosLidos,
                       const map<string, Categoria>& categoriasLidas,
                       int proximoIdLido);

    bool categoriaExiste(const string& nome) const;
    static bool descricaoValida(const string& descricao);
    static bool valorValido(const string& valorTexto, double& valor);
    static bool limiteValido(double limite);

private:
    vector<Gasto> gastos;
    map<string, Categoria> categorias;
    int proximoId;
};

#endif
