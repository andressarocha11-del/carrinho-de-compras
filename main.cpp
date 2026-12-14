#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"

using Carrinhos = std::vector<std::unique_ptr<Carrinho>>;

// ---------- Leitura de dados ----------

std::string lerTexto(const std::string& mensagem) {
    std::string linha;
    while (true) {
        std::cout << mensagem;
        if (!std::getline(std::cin, linha)) {
            std::cout << "\nEntrada encerrada.\n";
            std::exit(0);
        }
        if (!linha.empty()) {
            return linha;
        }
        std::cout << "O campo não pode ficar vazio.\n";
    }
}

// Lê um número entre minimo e maximo. Aceita vírgula ou ponto.
double lerNumero(const std::string& mensagem, double minimo, double maximo) {
    while (true) {
        std::string texto = lerTexto(mensagem);
        for (char& c : texto) {
            if (c == ',') c = '.';
        }
        try {
            std::size_t usados = 0;
            double valor = std::stod(texto, &usados);
            if (usados == texto.size() && std::isfinite(valor) &&
                valor >= minimo && valor <= maximo) {
                return valor;
            }
        } catch (const std::exception&) {
            // texto não é um número: cai na mensagem abaixo
        }
        std::cout << "Valor inválido.\n";
    }
}

int lerInteiro(const std::string& mensagem, int minimo, int maximo) {
    while (true) {
        double valor = lerNumero(mensagem, minimo, maximo);
        if (valor == std::floor(valor)) {
            return static_cast<int>(valor);
        }
        std::cout << "Digite um número inteiro.\n";
    }
}

// ---------- Operações do menu ----------

Carrinho* buscarCarrinho(const Carrinhos& carrinhos, const std::string& codigo) {
    for (const auto& carrinho : carrinhos) {
        if (carrinho->getCodigo() == codigo) {
            return carrinho.get();
        }
    }
    return nullptr;
}

// Pede o código e devolve o carrinho (ou nullptr).
Carrinho* escolherCarrinho(const Carrinhos& carrinhos) {
    if (carrinhos.empty()) {
        std::cout << "Nenhum carrinho cadastrado.\n";
        return nullptr;
    }

    std::cout << "Carrinhos cadastrados:\n";
    for (const auto& carrinho : carrinhos) {
        std::cout << "  " << carrinho->getCodigo() << " - "
                  << carrinho->getCliente() << '\n';
    }

    Carrinho* escolhido = buscarCarrinho(carrinhos, lerTexto("Código: "));
    if (escolhido == nullptr) {
        std::cout << "Carrinho não encontrado.\n";
    }
    return escolhido;
}

void cadastrarCarrinho(Carrinhos& carrinhos) {
    int tipo = lerInteiro("Tipo (1 - Comum, 2 - Premium): ", 1, 2);
    std::string codigo = lerTexto("Código: ");
    if (buscarCarrinho(carrinhos, codigo) != nullptr) {
        std::cout << "Já existe um carrinho com esse código.\n";
        return;
    }
    std::string cliente = lerTexto("Cliente: ");

    if (tipo == 1) {
        int limite = lerInteiro("Limite de itens: ", 1, 1000);
        carrinhos.push_back(
            std::make_unique<CarrinhoComum>(codigo, cliente, limite));
    } else {
        double percentual = lerNumero("Desconto em % (1 a 90): ", 1, 90);
        carrinhos.push_back(
            std::make_unique<CarrinhoPremium>(codigo, cliente, percentual / 100.0));
    }
    std::cout << "Carrinho cadastrado!\n";
}

void exibirMenu() {
    std::cout << "\n===== LOJA VIRTUAL =====\n"
              << "1 - Cadastrar carrinho\n"
              << "2 - Adicionar produto\n"
              << "3 - Remover produto\n"
              << "4 - Consultar total\n"
              << "5 - Exibir carrinho\n"
              << "6 - Aplicar desconto (Premium)\n"
              << "7 - Ver histórico\n"
              << "0 - Sair\n";
}

int main() {
    Carrinhos carrinhos;
    int opcao;

    do {
        exibirMenu();
        opcao = lerInteiro("Opção: ", 0, 7);

        if (opcao == 0) {
            std::cout << "Até logo!\n";
        } else if (opcao == 1) {
            cadastrarCarrinho(carrinhos);
        } else {
            // Ponteiro da classe base: a chamada certa é decidida
            // em tempo de execução (polimorfismo).
            Carrinho* carrinho = escolherCarrinho(carrinhos);
            if (carrinho == nullptr) continue;

            switch (opcao) {
                case 2: {
                    std::string nome = lerTexto("Produto: ");
                    double preco = lerNumero("Preço unitário: ", 0.01, 1000000);
                    int qtd = lerInteiro("Quantidade: ", 1, 1000);
                    if (carrinho->adicionarItem(nome, preco, qtd)) {
                        std::cout << "Produto adicionado!\n";
                    } else {
                        std::cout << "Não foi possível adicionar (veja o histórico).\n";
                    }
                    break;
                }
                case 3:
                    if (carrinho->removerItem(lerTexto("Produto: "))) {
                        std::cout << "Produto removido!\n";
                    } else {
                        std::cout << "Produto não encontrado.\n";
                    }
                    break;
                case 4:
                    std::cout << "Total: "
                              << formatarReais(carrinho->consultarTotal()) << '\n';
                    break;
                case 5:
                    carrinho->exibirCarrinho();
                    break;
                case 6: {
                    // Só funciona se o carrinho também realizar IDesconto.
                    IDesconto* comDesconto = dynamic_cast<IDesconto*>(carrinho);
                    if (comDesconto != nullptr) {
                        comDesconto->aplicarDesconto();
                    } else {
                        std::cout << "Desconto disponível apenas no Premium.\n";
                    }
                    break;
                }
                case 7:
                    carrinho->exibirHistorico();
                    break;
            }
        }
    } while (opcao != 0);

    return 0;
}
