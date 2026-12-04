#ifndef POO_TP_2627_DEPOSITOSILICIO_H
#define POO_TP_2627_DEPOSITOSILICIO_H

#include "Deposito.h"

class DepositoSilicio : public Deposito {
protected:
    Item* criaItem() const override;
    std::string getNomeMateria() const override;

public:
    explicit DepositoSilicio(int quantidade);

    char getCaracter() const override;
    Terreno* duplica() const override;
};

#endif //POO_TP_2627_DEPOSITOSILICIO_H