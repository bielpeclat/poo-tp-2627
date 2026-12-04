#include "Resumo.h"

Resumo::Resumo() : textos(nullptr), quantidade(0) {}

Resumo::Resumo(const Resumo& outro) : textos(nullptr), quantidade(outro.quantidade) {
    if (quantidade > 0) {
        textos = new std::string[quantidade];
        for (int i = 0; i < quantidade; i++) {
            textos[i] = outro.textos[i];
        }
    }
}

Resumo& Resumo::operator=(const Resumo& outro) {
    if (this == &outro) {
        return *this;
    }
    delete[] textos;
    textos = nullptr;
    quantidade = outro.quantidade;
    if (quantidade > 0) {
        textos = new std::string[quantidade];
        for (int i = 0; i < quantidade; i++) {
            textos[i] = outro.textos[i];
        }
    }
    return *this;
}

Resumo::~Resumo() {
    delete[] textos;
}

// cria um array com mais uma posicao, copia os antigos, poe o novo no fim e liberta o antigo
void Resumo::adiciona(const std::string& texto) {
    std::string* novo = new std::string[quantidade + 1];
    for (int i = 0; i < quantidade; i++) {
        novo[i] = textos[i];
    }
    novo[quantidade] = texto;

    delete[] textos;
    textos = novo;
    quantidade++;
}

void Resumo::limpa() {
    delete[] textos;
    textos = nullptr;
    quantidade = 0;
}