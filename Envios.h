#ifndef POO_TP_2627_ENVIOS_H
#define POO_TP_2627_ENVIOS_H

#include <string>

class Item;

// Itens enviados com sucesso para a Terra, contados por tipo (mostrado no estado).
// Passo 0: so a interface. A contagem e feita no F6 (Filipe).
class Envios {
public:
    void regista(const Item& item);   // um item foi enviado com sucesso
    std::string listagem() const;     // texto para o comando estado
};

#endif //POO_TP_2627_ENVIOS_H