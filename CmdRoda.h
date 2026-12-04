#ifndef POO_TP_2627_CMDRODA_H
#define POO_TP_2627_CMDRODA_H

#include <string>
#include "Comando.h"

class CmdRoda : public Comando {
public:
   CmdRoda();
   std::string getAjuda() const override;
   bool valida(const Palavras& args, std::string& erro) const override;
   void executa(Simulador& sim, const Palavras& args) override;
};

#endif //POO_TP_2627_CMDRODA_H
