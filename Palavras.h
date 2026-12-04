//
// Created by Filipe Fadigas on 04/12/2026.
//

#ifndef POO_TP_2627_PALAVRAS_H
#define POO_TP_2627_PALAVRAS_H


#include <string>

// Lista das palavras de uma linha de comando, sem usar colecoes da biblioteca.
// Guarda um array dinamico de std::string com o tamanho exato.
// Como e dona do array, tem destrutor, construtor por copia e operator= (regra dos tres).
class Palavras {
    std::string* palavras;   // array dinamico (nullptr se nao houver palavras)
    int quantidade;

public:
    Palavras();                                    // lista vazia
    explicit Palavras(const std::string& linha);   // separa a linha pelos espacos
    Palavras(const Palavras& outra);               // copia profunda
    Palavras& operator=(const Palavras& outra);    // atribuicao profunda
    ~Palavras();

    int getQuantidade() const { return quantidade; }
    bool vazia() const { return quantidade == 0; }

    // so chamar com 0 <= i < getQuantidade() (os comandos verificam antes com verificaNumArgs)
    const std::string& get(int i) const { return palavras[i]; }
    const std::string& operator[](int i) const { return palavras[i]; }   // permite escrever args[0]

    Palavras semPrimeira() const;   // {"compra","t","ce","d"} -> {"t","ce","d"}
};

#endif //POO_TP_2627_PALAVRAS_H

