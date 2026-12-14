#include "CarrinhoPremium.h"

#include <iostream>

CarrinhoPremium::CarrinhoPremium(const std::string& codigo,
                                 const std::string& cliente,
                                 double taxaDesconto)
    : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto) {}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    // Sem limite de itens.
    return inserirItem(nome, preco, qtd);
}

void CarrinhoPremium::exibirCarrinho() {
    std::cout << "\n=== Carrinho Premium ===\n";
    exibirDados();
    std::cout << "Desconto: " << (temDesconto() ? "aplicado" : "não aplicado")
              << " (" << taxaDesconto * 100 << "%)\n";
    registrar("Carrinho exibido");
}

void CarrinhoPremium::aplicarDesconto() {
    if (quantidadeTotal() == 0) {
        std::cout << "Carrinho vazio: nada para descontar.\n";
        registrar("Falha no desconto: carrinho vazio");
        return;
    }
    if (temDesconto()) {
        std::cout << "O desconto já foi aplicado.\n";
        registrar("Falha no desconto: já aplicado");
        return;
    }

    definirDesconto(taxaDesconto);
    std::cout << "Desconto aplicado!\n";
    registrar("Desconto aplicado ao carrinho");
}
