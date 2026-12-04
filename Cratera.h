#ifndef POO_TP_2627_CRATERA_H
#define POO_TP_2627_CRATERA_H

#include "Terreno.h"

// Posicao onde nao pode ser colocado nada.
class Cratera : public Terreno {
public:
    char getCaracter() const override;
    std::string getDescricao() const override;
    Terreno* duplica() const override;
    bool permiteMaquina() const override;
};

#endif //POO_TP_2627_CRATERA_H