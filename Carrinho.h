#ifndef CARRINHO_H
#define CARRINHO_H

#include <string>
#include <vector>

#include "IOperacoesCarrinho.h"

// Formata um valor como "R$ 10.50".
std::string formatarReais(double valor);

// Classe abstrata: adicionarItem e exibirCarrinho ficam para as filhas.
class Carrinho : public IOperacoesCarrinho {
private:
    std::string codigo;
    std::string cliente;
    double total;
    double desconto;  // fração aplicada ao total (0 = sem desconto)

    // Vetores paralelos: a posição i de cada um é o mesmo produto.
    std::vector<std::string> itens;
    std::vector<double> precos;
    std::vector<int> quantidades;

    std::vector<std::string> historico;

    int buscarItem(const std::string& nome) const;
    void recalcularTotal();

protected:
    // Usados apenas pelas classes filhas.
    bool inserirItem(const std::string& nome, double preco, int qtd);
    void registrar(const std::string& operacao);
    void exibirDados() const;
    int quantidadeTotal() const;
    bool temDesconto() const;
    void definirDesconto(double fracao);

public:
    Carrinho(const std::string& codigo, const std::string& cliente);

    bool removerItem(const std::string& nome) override;
    double consultarTotal() override;
    void exibirHistorico() const;

    const std::string& getCodigo() const;
    const std::string& getCliente() const;
};

#endif
