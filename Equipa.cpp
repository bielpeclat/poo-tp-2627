#include "Equipa.h"

// Corpos minimos do Passo 0: o G3 substitui-os.

int Equipa::getQuantidade() const {
    return 0;
}

void Equipa::pagaSalarios(int&) {
}

void Equipa::verificaAbandono(int) {
}

void Equipa::libertaDe(const Maquina*) {
}

int Equipa::reducao(const Maquina*) const {
    return 0;
}

std::string Equipa::listagem() const {
    return "Nenhum";
}