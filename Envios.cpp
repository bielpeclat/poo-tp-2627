#include "Envios.h"
#include "Item.h"

Envios::Envios() : contagens(nullptr), numTipos(0) {}

Envios::Envios(const Envios& outro) : contagens(nullptr), numTipos(outro.numTipos) {
    if (numTipos > 0) {
        contagens = new Contagem[numTipos];
        for (int i = 0; i < numTipos; i++) {
            contagens[i] = outro.contagens[i];
        }
    }
}

Envios& Envios::operator=(const Envios& outro) {
    if (this == &outro) {
        return *this;
    }
    delete[] contagens;
    contagens = nullptr;
    numTipos = outro.numTipos;
    if (numTipos > 0) {
        contagens = new Contagem[numTipos];
        for (int i = 0; i < numTipos; i++) {
            contagens[i] = outro.contagens[i];
        }
    }
    return *this;
}

Envios::~Envios() {
    delete[] contagens;
}

void Envios::regista(const Item& item) {
    // 1. se este tipo ja foi enviado antes, so soma 1
    for (int i = 0; i < numTipos; i++) {
        if (contagens[i].nome == item.getNome()) {
            contagens[i].quantidade++;
            return;
        }
    }

    // 2. tipo novo: array com mais uma posicao, copia os antigos e poe o novo no fim
    Contagem* novo = new Contagem[numTipos + 1];
    for (int i = 0; i < numTipos; i++) {
        novo[i] = contagens[i];
    }
    novo[numTipos].nome = item.getNome();
    novo[numTipos].quantidade = 1;

    delete[] contagens;
    contagens = novo;
    numTipos++;
}

int Envios::getTotal() const {
    int total = 0;
    for (int i = 0; i < numTipos; i++) {
        total += contagens[i].quantidade;
    }
    return total;
}

// ex: "3 (Kit de habitat: 2, Gelo: 1)"
std::string Envios::listagem() const {
    if (numTipos == 0) {
        return "Nenhum";
    }
    std::string texto = std::to_string(getTotal()) + " (";
    for (int i = 0; i < numTipos; i++) {
        if (i > 0) {
            texto += ", ";
        }
        texto += contagens[i].nome + ": " + std::to_string(contagens[i].quantidade);
    }
    return texto + ")";
}