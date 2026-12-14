#include "CarrinhoComum.h"

#include <iostream>

CarrinhoComum::CarrinhoComum(const std::string& codigo,
                             const std::string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens) {}

bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    // Escrito como subtração para não estourar o int com valores enormes.
    if (qtd > limiteItens - quantidadeTotal()) {
        registrar("Falha ao adicionar " + nome + ": limite de " +
                  std::to_string(limiteItens) + " itens excedido");
        return false;
    }
    return inserirItem(nome, preco, qtd);
}

void CarrinhoComum::exibirCarrinho() {
    std::cout << "\n=== Carrinho Comum ===\n";
    exibirDados();
    std::cout << "Itens: " << quantidadeTotal() << " de " << limiteItens << '\n';
    registrar("Carrinho exibido");
}
