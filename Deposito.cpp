#include "Deposito.h"

Deposito::Deposito(int quantidade) : quantidade(quantidade) {}

std::string Deposito::getDescricao() const {
    return "Deposito de " + getNomeMateria() + " com " + std::to_string(quantidade) + " unidades";
}

Item* Deposito::extrai() {
    if (quantidade <= 0) {
        return nullptr;
    }
    quantidade--;
    return criaItem();
}

bool Deposito::esgotado() const {
    return quantidade <= 0;
}