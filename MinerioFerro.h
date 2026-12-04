#ifndef POO_TP_2627_MINERIOFERRO_H
#define POO_TP_2627_MINERIOFERRO_H

#include "MateriaPrima.h"

class MinerioFerro : public MateriaPrima {
public:
   std::string getNome() const override;
   char getCaracter() const override;
   int getValor() const override;
   Item* duplica() const override;
   Item* transforma() const override;
};

#endif //POO_TP_2627_MINERIOFERRO_H
