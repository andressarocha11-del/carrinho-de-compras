#ifndef IDESCONTO_H
#define IDESCONTO_H

// Interface: capacidade de receber desconto.
class IDesconto {
public:
    virtual ~IDesconto() = default;

    virtual void aplicarDesconto() = 0;
};

#endif
