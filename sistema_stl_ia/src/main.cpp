#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Arquivo.hpp"
#include "Carteira.hpp"

using namespace std;

void mostrarMenu() {
    cout << "===== Cashly =====" << endl;
    cout << "01. cadastrar categoria" << endl;
    cout << "02. listar categorias" << endl;
    cout << "03. registrar gasto" << endl;
    cout << "04. listar gastos" << endl;
    cout << "05. consultar total por categoria" << endl;
    cout << "06. listar maiores gastos do mês" << endl;
    cout << "07. verificar limites" << endl;
    cout << "08. alterar limite" << endl;
    cout << "09. excluir gasto" << endl;
    cout << "00. sair" << endl;
    cout << "Escolha uma opcao: ";
}

double lerDouble(const string& texto) {
    istringstream stream(texto);
    double valor = 0.0;
    stream >> valor;
    if (stream.fail()) {
        throw invalid_argument("Valor inválido!");
    }
    stream >> ws;
    if (!stream.eof()) {
        throw invalid_argument("Valor inválido!");
    }
    return valor;
}

int lerInteiro(const string& texto) {
    istringstream stream(texto);
    int valor = 0;
    stream >> valor;
    if (stream.fail()) {
        throw invalid_argument("Número inválido!");
    }
    stream >> ws;
    if (!stream.eof()) {
        throw invalid_argument("Número inválido!");
    }
    return valor;
}

// Conta caracteres de verdade (não bytes): "Alimentação" tem 11 caracteres,
// mas 13 bytes, porque ç e ã ocupam 2 bytes no UTF-8.
int contarCaracteres(const string& texto) {
    int total = 0;
    for (string::size_type i = 0; i < texto.size(); ++i) {
        unsigned char c = texto[i];
        if ((c & 0xC0) != 0x80) {
            total++;
        }
    }
    return total;
}

string removerEspacos(const string& texto) {
    string::size_type inicio = 0;
    while (inicio < texto.size()
           && (texto[inicio] == ' ' || texto[inicio] == '\t'
               || texto[inicio] == '\r' || texto[inicio] == '\n')) {
        inicio++;
    }
    string::size_type fim = texto.size();
    while (fim > inicio
           && (texto[fim - 1] == ' ' || texto[fim - 1] == '\t'
               || texto[fim - 1] == '\r' || texto[fim - 1] == '\n')) {
        fim--;
    }
    return texto.substr(inicio, fim - inicio);
}

string nomeMes(int mes) {
    static const char* nomes[] = {"Janeiro", "Fevereiro", "Março", "Abril",
                                  "Maio", "Junho", "Julho", "Agosto",
                                  "Setembro", "Outubro", "Novembro",
                                  "Dezembro"};
    return nomes[mes - 1];
}

// Pede mês e ano separadamente, repetindo cada um até ser válido, como na
// opção 03. Devolve false se a entrada acabar.
bool lerMesAno(int& mes, int& ano) {
    while (true) {
        cout << "Digite o mês: ";
        string mesTexto;
        getline(cin, mesTexto);
        if (!cin) {
            return false;
        }
        try {
            mes = lerInteiro(mesTexto);
            if (mes < 1 || mes > 12) {
                throw invalid_argument("Mês inválido!");
            }
            break;
        } catch (const exception&) {
            cout << "Mês inválido!" << endl;
        }
    }

    while (true) {
        cout << "Digite o ano: ";
        string anoTexto;
        getline(cin, anoTexto);
        if (!cin) {
            return false;
        }
        try {
            ano = lerInteiro(anoTexto);
            if (ano < 1) {
                throw invalid_argument("Ano inválido!");
            }
            break;
        } catch (const exception&) {
            cout << "Ano inválido!" << endl;
        }
    }
    return true;
}

// Mês e ano de uma data "DD/MM/AAAA" já validada pela Carteira.
int mesDaData(const string& data) {
    return (data[3] - '0') * 10 + (data[4] - '0');
}

int anoDaData(const string& data) {
    return (data[6] - '0') * 1000 + (data[7] - '0') * 100
         + (data[8] - '0') * 10 + (data[9] - '0');
}

// O aviso de categoria estourada, usado pela opção 03 (logo após registrar)
// e pela opção 07 (debaixo da categoria que passou do limite).
void mostrarAvisoEstouro(Carteira& carteira, const string& categoria,
                         int mes, int ano) {
    const map<string, Categoria>& categorias = carteira.listarCategorias();
    map<string, Categoria>::const_iterator achou =
        categorias.find(Categoria::normalizar(categoria));
    if (achou == categorias.end()) {
        throw runtime_error("Categoria não encontrada");
    }
    map<string, double> totais = carteira.totaisDoMes(mes, ano);
    map<string, double>::const_iterator totalIt =
        totais.find(achou->second.getNome());
    if (totalIt == totais.end()) {
        throw runtime_error("Categoria não encontrada");
    }
    double total = totalIt->second;
    double limite = achou->second.getLimite();

    cout << fixed << setprecision(2);
    cout << "ATENÇÃO: " << achou->second.getNome()
         << " estourou o limite! Gasto: R$ " << total
         << " - Limite: R$ " << limite
         << " - Excedido: R$ " << (total - limite) << endl;
}

void opcaoCadastrarCategoria(Carteira& carteira) {
    string nome;
    while (true) {
        cout << "Digite o nome da categoria: ";
        getline(cin, nome);
        if (!cin) {
            return;
        }
        nome = removerEspacos(nome);
        if (nome.empty()) {
            cout << "Nome de categoria vazio!" << endl;
            continue;
        }
        if (nome.find(';') != string::npos) {
            cout << "Nome de categoria inválido!" << endl;
            continue;
        }
        if (carteira.categoriaExiste(nome)) {
            cout << "Categoria já cadastrada!" << endl;
            continue;
        }
        break;
    }

    string limiteTexto;
    double limite = 0.0;
    while (true) {
        cout << "Digite o limite mensal: ";
        getline(cin, limiteTexto);
        if (!cin) {
            return;
        }
        try {
            limite = lerDouble(limiteTexto);
            if (!Carteira::limiteValido(limite)) {
                throw invalid_argument("Limite inválido!");
            }
            break;
        } catch (const exception&) {
            cout << "Limite inválido!" << endl;
        }
    }

    try {
        carteira.cadastrarCategoria(nome, limite);
        cout << "Categoria cadastrada com sucesso!" << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }
}

void opcaoListarCategorias(Carteira& carteira) {
    const map<string, Categoria>& categorias = carteira.listarCategorias();
    if (categorias.empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        return;
    }

    cout << "Categorias cadastradas:" << endl;
    map<string, Categoria>::const_iterator it;
    for (it = categorias.begin(); it != categorias.end(); ++it) {
        cout << fixed << setprecision(2);
        cout << it->second.getNome() << " - Limite: R$ "
             << it->second.getLimite() << endl;
    }
}

bool opcaoRegistrarGasto(Carteira& carteira) {
    if (carteira.listarCategorias().empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        while (true) {
            cout << "Deseja cadastrar uma categoria? (s/n): ";
            string resposta;
            getline(cin, resposta);
            if (!cin) {
                return false;
            }
            resposta = removerEspacos(resposta);
            if (resposta == "s" || resposta == "S") {
                opcaoCadastrarCategoria(carteira);
                return true;
            }
            if (resposta == "n" || resposta == "N") {
                cout << "Até logo!" << endl;
                return false;
            }
        }
    }

    string data;
    while (true) {
        cout << "Digite a data: ";
        getline(cin, data);
        if (!cin) {
            return false;
        }
        if (Gasto::dataValida(data)) {
            break;
        }
        cout << "Data inválida!" << endl;
    }

    string descricao;
    while (true) {
        cout << "Digite a descrição: ";
        getline(cin, descricao);
        if (!cin) {
            return false;
        }
        descricao = removerEspacos(descricao);
        if (Carteira::descricaoValida(descricao)) {
            break;
        }
        cout << "Descrição vazia!" << endl;
    }

    string valorTexto;
    double valor = 0.0;
    while (true) {
        cout << "Digite o valor: ";
        getline(cin, valorTexto);
        if (!cin) {
            return false;
        }
        if (Carteira::valorValido(valorTexto, valor)) {
            break;
        }
        cout << "Valor inválido!" << endl;
    }

    string categoria;
    while (true) {
        cout << "Digite a categoria: ";
        getline(cin, categoria);
        if (!cin) {
            return false;
        }
        categoria = removerEspacos(categoria);
        if (carteira.categoriaExiste(categoria)) {
            break;
        }
        cout << "Categoria Inexistente!" << endl;
    }

    try {
        carteira.registrarGasto(data, descricao, valorTexto, categoria);
        cout << "Gasto registrado com o id " << carteira.ultimoId()
             << "!" << endl;
        if (carteira.acimaDoLimite(categoria, mesDaData(data),
                                   anoDaData(data))) {
            mostrarAvisoEstouro(carteira, categoria, mesDaData(data),
                                anoDaData(data));
        }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    return true;
}

void opcaoListarGastos(Carteira& carteira) {
    const vector<Gasto>& gastos = carteira.listarGastos();
    if (gastos.empty()) {
        cout << "Nenhum gasto registrado" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    for (vector<Gasto>::size_type i = 0; i < gastos.size(); ++i) {
        const Gasto& gasto = gastos[i];
        cout << gasto.getId() << " | " << gasto.getData() << " | "
             << gasto.getDescricao() << " | R$ " << gasto.getValor()
             << " | " << gasto.getCategoria() << endl;
    }
}

void opcaoTotalPorCategoria(Carteira& carteira) {
    if (carteira.listarCategorias().empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        return;
    }

    int mes = 0;
    int ano = 0;
    if (!lerMesAno(mes, ano)) {
        return;
    }

    map<string, double> totais = carteira.totaisDoMes(mes, ano);
    const map<string, Categoria>& categorias = carteira.listarCategorias();

    double soma = 0.0;
    map<string, double>::const_iterator it;
    for (it = totais.begin(); it != totais.end(); ++it) {
        soma += it->second;
    }

    cout << endl;
    cout << "Resumo de Gastos - " << nomeMes(mes) << "/" << ano << endl;
    cout << endl;
    if (soma == 0.0) {
        cout << "Nenhum gasto registrado no período selecionado" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    for (it = totais.begin(); it != totais.end(); ++it) {
        int caracteres = contarCaracteres(it->first);
        cout << it->first << " ";
        for (int i = caracteres; i < 21; ++i) {
            cout << "-";
        }

        map<string, Categoria>::const_iterator achou =
            categorias.find(Categoria::normalizar(it->first));
        if (achou == categorias.end()) {
            throw runtime_error("Categoria não encontrada");
        }
        cout << " R$ " << left << setw(7) << it->second << right
             << "(Limite: R$ " << achou->second.getLimite() << ")" << endl;
    }
}

void opcaoMaioresGastos(Carteira& carteira) {
    if (carteira.listarCategorias().empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        return;
    }

    int mes = 0;
    int ano = 0;
    if (!lerMesAno(mes, ano)) {
        return;
    }

    map<string, vector<Gasto> > porCategoria =
        carteira.gastosDoMesPorCategoria(mes, ano);
    if (porCategoria.empty()) {
        cout << endl;
        cout << "Nenhum gasto registrado no período selecionado" << endl;
        return;
    }

    cout << endl;
    cout << fixed << setprecision(2);
    map<string, vector<Gasto> >::const_iterator it;
    for (it = porCategoria.begin(); it != porCategoria.end(); ++it) {
        if (it != porCategoria.begin()) {
            cout << endl;
        }
        cout << it->first << ":" << endl;
        const vector<Gasto>& doMes = it->second;
        for (vector<Gasto>::size_type i = 0; i < doMes.size(); ++i) {
            const Gasto& gasto = doMes[i];
            cout << gasto.getData() << " | " << gasto.getDescricao()
                 << " | R$ " << gasto.getValor() << endl;
        }
    }
}

void opcaoVerificarLimites(Carteira& carteira) {
    if (carteira.listarCategorias().empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        return;
    }

    int mes = 0;
    int ano = 0;
    if (!lerMesAno(mes, ano)) {
        return;
    }

    map<string, double> totais = carteira.totaisDoMes(mes, ano);

    double soma = 0.0;
    map<string, double>::const_iterator it;
    for (it = totais.begin(); it != totais.end(); ++it) {
        soma += it->second;
    }

    cout << endl;
    if (soma == 0.0) {
        cout << "Nenhum gasto registrado no período selecionado" << endl;
        return;
    }

    const map<string, Categoria>& categorias = carteira.listarCategorias();
    cout << fixed << setprecision(2);
    for (it = totais.begin(); it != totais.end(); ++it) {
        map<string, Categoria>::const_iterator achou =
            categorias.find(Categoria::normalizar(it->first));
        if (achou == categorias.end()) {
            throw runtime_error("Categoria não encontrada");
        }
        double limite = achou->second.getLimite();
        cout << it->first << " - Limite: R$ " << limite
             << " - Utilizado: R$ " << it->second
             << " - Disponível: R$ " << (limite - it->second) << endl;

        if (carteira.acimaDoLimite(it->first, mes, ano)) {
            mostrarAvisoEstouro(carteira, it->first, mes, ano);
        }
    }
}

void opcaoAlterarLimite(Carteira& carteira) {
    if (carteira.listarCategorias().empty()) {
        cout << "Nenhuma categoria registrada" << endl;
        return;
    }

    string nome;
    while (true) {
        cout << "Digite o nome da categoria: ";
        getline(cin, nome);
        if (!cin) {
            return;
        }
        nome = removerEspacos(nome);
        if (carteira.categoriaExiste(nome)) {
            break;
        }
        cout << "Categoria Inexistente!" << endl;
    }

    string limiteTexto;
    double limite = 0.0;
    while (true) {
        cout << "Digite o novo limite: ";
        getline(cin, limiteTexto);
        if (!cin) {
            return;
        }
        try {
            limite = lerDouble(limiteTexto);
            if (!Carteira::limiteValido(limite)) {
                throw invalid_argument("Limite inválido!");
            }
            break;
        } catch (const exception&) {
            cout << "Limite inválido!" << endl;
        }
    }

    try {
        carteira.alterarLimite(nome, limite);
        cout << "Limite alterado com sucesso!" << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }
}

void opcaoExcluirGasto(Carteira& carteira) {
    string idTexto;

    cout << "Digite o id do gasto: ";
    getline(cin, idTexto);
    if (!cin) {
        return;
    }

    try {
        int id = lerInteiro(idTexto);
        if (id <= 0) {
            throw invalid_argument("Nenhum gasto encontrado com esse id!");
        }
        carteira.excluirGasto(id);
        cout << "Gasto excluído com sucesso!" << endl;
    } catch (const exception&) {
        cout << "Nenhum gasto encontrado com esse id!" << endl;
    }
}

int main() {
    Carteira carteira;
    string opcao;

    try {
        Arquivo::carregar(carteira, "dados.txt");
    } catch (const exception& e) {
        cout << e.what() << endl;
        return 1;
    }

    while (true) {
        mostrarMenu();
        getline(cin, opcao);
        if (!cin) {
            break;
        }
        if (opcao.size() == 1) {
            opcao = "0" + opcao;
        }

        try {
            if (opcao == "01") {
                opcaoCadastrarCategoria(carteira);
            } else if (opcao == "02") {
                opcaoListarCategorias(carteira);
            } else if (opcao == "03") {
                if (!opcaoRegistrarGasto(carteira)) {
                    break;
                }
            } else if (opcao == "04") {
                opcaoListarGastos(carteira);
            } else if (opcao == "05") {
                opcaoTotalPorCategoria(carteira);
            } else if (opcao == "06") {
                opcaoMaioresGastos(carteira);
            } else if (opcao == "07") {
                opcaoVerificarLimites(carteira);
            } else if (opcao == "08") {
                opcaoAlterarLimite(carteira);
            } else if (opcao == "09") {
                opcaoExcluirGasto(carteira);
            } else if (opcao == "00") {
                cout << "Até logo!" << endl;
                break;
            } else {
                cout << "Opção inválida!" << endl;
            }
        } catch (const exception& e) {
            cout << e.what() << endl;
        }
    }

    try {
        Arquivo::salvar(carteira, "dados.txt");
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    return 0;
}
