#include <sstream>
#include "Palavras.h"

Palavras::Palavras() : palavras(nullptr), quantidade(0) {}

// Duas passagens pela linha: a primeira conta as palavras, para o array
// ser criado logo com o tamanho exato; a segunda copia-as para o array.
Palavras::Palavras(const std::string& linha) : palavras(nullptr), quantidade(0) {
    std::string palavra;

    std::istringstream contar(linha);
    while (contar >> palavra) {
        quantidade++;
    }
    if (quantidade == 0) {
        return;
    }

    palavras = new std::string[quantidade];
    std::istringstream ler(linha);
    for (int i = 0; i < quantidade; i++) {
        ler >> palavras[i];
    }
}

Palavras::Palavras(const Palavras& outra) : palavras(nullptr), quantidade(outra.quantidade) {
    if (quantidade > 0) {
        palavras = new std::string[quantidade];
        for (int i = 0; i < quantidade; i++) {
            palavras[i] = outra.palavras[i];
        }
    }
}

Palavras& Palavras::operator=(const Palavras& outra) {
    if (this == &outra) {
        return *this;                 // a = a: nao fazer nada (senao apagava o proprio array)
    }
    delete[] palavras;               // liberta o array antigo

    quantidade = outra.quantidade;
    palavras = nullptr;
    if (quantidade > 0) {
        palavras = new std::string[quantidade];
        for (int i = 0; i < quantidade; i++) {
            palavras[i] = outra.palavras[i];
        }
    }
    return *this;
}

Palavras::~Palavras() {
    delete[] palavras;               // delete[] porque foi criado com new[]
}

Palavras Palavras::semPrimeira() const {
    Palavras resto;
    if (quantidade <= 1) {
        return resto;                 // so havia o nome do comando: sem argumentos
    }
    resto.quantidade = quantidade - 1;
    resto.palavras = new std::string[resto.quantidade];
    for (int i = 1; i < quantidade; i++) {
        resto.palavras[i - 1] = palavras[i];
    }
    return resto;
}