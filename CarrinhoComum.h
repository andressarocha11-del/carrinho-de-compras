#ifndef CARRINHO_COMUM_H
#define CARRINHO_COMUM_H

#include "Carrinho.h"

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;  // máximo de unidades no carrinho

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente,
                  int limiteItens);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() override;
};

#endif
