#ifndef POO_TP_2627_CMDGRAVA_H
#define POO_TP_2627_CMDGRAVA_H

#include <string>
#include "Comando.h"

class CmdGrava : public Comando {
public:
   CmdGrava();
   std::string getAjuda() const override;
   bool valida(const Palavras& args, std::string& erro) const override;
   void executa(Simulador& sim, const Palavras& args) override;
};

#endif //POO_TP_2627_CMDGRAVA_H
