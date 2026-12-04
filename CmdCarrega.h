#ifndef POO_TP_2627_CMDCARREGA_H
#define POO_TP_2627_CMDCARREGA_H

#include <string>
#include "Comando.h"

class CmdCarrega : public Comando {
public:
   CmdCarrega();
   std::string getAjuda() const override;
   bool valida(const Palavras& args, std::string& erro) const override;
   void executa(Simulador& sim, const Palavras& args) override;
   bool precisaFabrica() const override;
};

#endif //POO_TP_2627_CMDCARREGA_H
