#ifndef POO_TP_2627_SOLO_H
#define POO_TP_2627_SOLO_H

#include "Terreno.h"

// Posicao normal: pode receber qualquer maquina.
class Solo : public Terreno {
public:
    char getCaracter() const override;
    std::string getDescricao() const override;
    Terreno* duplica() const override;
    bool eSolo() const override;
};

#endif //POO_TP_2627_SOLO_H