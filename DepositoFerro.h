#ifndef POO_TP_2627_DEPOSITOFERRO_H
#define POO_TP_2627_DEPOSITOFERRO_H

#include "Deposito.h"

class DepositoFerro : public Deposito {
protected:
    Item* criaItem() const override;
    std::string getNomeMateria() const override;

public:
    explicit DepositoFerro(int quantidade);

    char getCaracter() const override;
    Terreno* duplica() const override;
};

#endif //POO_TP_2627_DEPOSITOFERRO_H