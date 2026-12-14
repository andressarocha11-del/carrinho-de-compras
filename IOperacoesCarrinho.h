#ifndef IOPERACOES_CARRINHO_H
#define IOPERACOES_CARRINHO_H

#include <string>

// Interface: diz O QUE um carrinho faz, sem dizer COMO.
class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() = default;

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const std::string& nome) = 0;
    virtual double consultarTotal() = 0;
    virtual void exibirCarrinho() = 0;
};

#endif
