#ifndef CARRINHO_PREMIUM_H
#define CARRINHO_PREMIUM_H

#include "Carrinho.h"
#include "IDesconto.h"

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;  // 0.10 = 10%

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente,
                    double taxaDesconto);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() override;
    void aplicarDesconto() override;
};

#endif
