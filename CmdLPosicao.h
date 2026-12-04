#ifndef POO_TP_2627_CMDLPOSICAO_H
#define POO_TP_2627_CMDLPOSICAO_H

#include <string>
#include "Comando.h"

class CmdLPosicao : public Comando {
public:
   CmdLPosicao();
   std::string getAjuda() const override;
   bool valida(const Palavras& args, std::string& erro) const override;
   void executa(Simulador& sim, const Palavras& args) override;
};

#endif //POO_TP_2627_CMDLPOSICAO_H
