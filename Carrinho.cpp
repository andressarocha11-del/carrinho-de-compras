#include "Carrinho.h"

#include <iomanip>
#include <iostream>
#include <sstream>

std::string formatarReais(double valor) {
    std::ostringstream saida;
    saida << "R$ " << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0), desconto(0.0) {
    registrar("Carrinho criado para " + cliente);
}

// Retorna a posição do produto ou -1 se não existir.
int Carrinho::buscarItem(const std::string& nome) const {
    for (std::size_t i = 0; i < itens.size(); i++) {
        if (itens[i] == nome) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Carrinho::recalcularTotal() {
    double soma = 0.0;
    for (std::size_t i = 0; i < itens.size(); i++) {
        soma += precos[i] * quantidades[i];
    }
    total = soma * (1.0 - desconto);
}

bool Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco <= 0 || qtd <= 0) {
        registrar("Falha ao adicionar: dados inválidos");
        return false;
    }

    int pos = buscarItem(nome);
    if (pos == -1) {
        itens.push_back(nome);
        precos.push_back(preco);
        quantidades.push_back(qtd);
    } else if (precos[pos] == preco) {
        quantidades[pos] += qtd;
    } else {
        registrar("Falha ao adicionar " + nome + ": já existe com outro preço");
        return false;
    }

    recalcularTotal();
    registrar("Adicionado: " + std::to_string(qtd) + "x " + nome +
              " (" + formatarReais(preco) + " cada)");
    return true;
}

bool Carrinho::removerItem(const std::string& nome) {
    int pos = buscarItem(nome);
    if (pos == -1) {
        registrar("Falha ao remover: " + nome + " não está no carrinho");
        return false;
    }

    itens.erase(itens.begin() + pos);
    precos.erase(precos.begin() + pos);
    quantidades.erase(quantidades.begin() + pos);

    // Carrinho vazio perde o desconto.
    if (itens.empty()) {
        desconto = 0.0;
    }

    recalcularTotal();
    registrar("Removido: " + nome);
    return true;
}

double Carrinho::consultarTotal() {
    registrar("Consulta do total: " + formatarReais(total));
    return total;
}

void Carrinho::registrar(const std::string& operacao) {
    historico.push_back(operacao);
}

void Carrinho::exibirDados() const {
    std::cout << "Código: " << codigo << " | Cliente: " << cliente << '\n';

    if (itens.empty()) {
        std::cout << "  (carrinho vazio)\n";
    }
    for (std::size_t i = 0; i < itens.size(); i++) {
        std::cout << "  " << quantidades[i] << "x " << itens[i]
                  << " - " << formatarReais(precos[i]) << " cada\n";
    }

    std::cout << "Total: " << formatarReais(total) << '\n';
}

void Carrinho::exibirHistorico() const {
    std::cout << "Histórico do carrinho " << codigo << ":\n";
    for (std::size_t i = 0; i < historico.size(); i++) {
        std::cout << "  " << i + 1 << ". " << historico[i] << '\n';
    }
}

int Carrinho::quantidadeTotal() const {
    int soma = 0;
    for (int qtd : quantidades) {
        soma += qtd;
    }
    return soma;
}

bool Carrinho::temDesconto() const {
    return desconto > 0.0;
}

void Carrinho::definirDesconto(double fracao) {
    desconto = fracao;
    recalcularTotal();
}

const std::string& Carrinho::getCodigo() const {
    return codigo;
}

const std::string& Carrinho::getCliente() const {
    return cliente;
}
