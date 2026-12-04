#ifndef POO_TP_2627_DEPOSITO_H
#define POO_TP_2627_DEPOSITO_H

#include "Terreno.h"

// Classe intermedia abstrata: um deposito com uma quantidade finita de uma materia-prima.
// O que e comum (quantidade, extrair, esgotar) fica aqui; cada deposito concreto
// so diz o seu caracter, o nome da materia e que item cria.
class Deposito : public Terreno {
    int quantidade;   // unidades que ainda tem

protected:
    virtual Item* criaItem() const = 0;               // a materia-prima deste deposito (new)
    virtual std::string getNomeMateria() const = 0;   // "Ferro", "Silicio" ou "Gelo"

public:
    explicit Deposito(int quantidade);

    int getQuantidade() const { return quantidade; }

    std::string getDescricao() const override;
    Item* extrai() override;                  // tira 1 unidade; quem chama fica dono do item
    bool esgotado() const override;
};

#endif //POO_TP_2627_DEPOSITO_H