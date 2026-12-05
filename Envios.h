#ifndef POO_TP_2627_ENVIOS_H
#define POO_TP_2627_ENVIOS_H

#include <string>

class Item;

// Itens enviados com sucesso para a Terra, contados por tipo (mostrado no estado).
// Array dinamico com uma posicao por tipo de item ja enviado (tamanho exato),
// sem colecoes da biblioteca. Como e dono do array: destrutor, copia e operator=.
class Envios {
    struct Contagem {
        std::string nome;   // nome do tipo de item (ex: "Kit de habitat")
        int quantidade;     // quantos foram enviados com sucesso
    };

    Contagem* contagens;    // nullptr se ainda nao foi enviado nada
    int numTipos;

public:
    Envios();
    Envios(const Envios& outro);
    Envios& operator=(const Envios& outro);
    ~Envios();

    void regista(const Item& item);   // um item foi enviado com sucesso
    int getTotal() const;             // total de itens enviados, de todos os tipos
    std::string listagem() const;     // texto para o comando estado
};

#endif //POO_TP_2627_ENVIOS_H