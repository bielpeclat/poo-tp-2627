#ifndef POO_TP_2627_CMDCOMPRA_H
#define POO_TP_2627_CMDCOMPRA_H

#include <string>
#include "Comando.h"

class CmdCompra : public Comando {
public:
   CmdCompra();
   std::string getAjuda() const override;
   bool valida(const Palavras& args, std::string& erro) const override;
   void executa(Simulador& sim, const Palavras& args) override;
};

#endif //POO_TP_2627_CMDCOMPRA_H
