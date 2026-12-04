#ifndef POO_TP_2627_GELO_H
#define POO_TP_2627_GELO_H

#include "MateriaPrima.h"

class Gelo : public MateriaPrima {
public:
   std::string getNome() const override;
   char getCaracter() const override;
   int getValor() const override;
   Item* duplica() const override;
   Item* transforma() const override;
};

#endif //POO_TP_2627_GELO_H
