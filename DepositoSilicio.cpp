#include "DepositoSilicio.h"
#include "SilicioBruto.h"

DepositoSilicio::DepositoSilicio(int quantidade) : Deposito(quantidade) {}

char DepositoSilicio::getCaracter() const { return '$'; }
std::string DepositoSilicio::getNomeMateria() const { return "Silicio"; }
Item* DepositoSilicio::criaItem() const { return new SilicioBruto(); }
Terreno* DepositoSilicio::duplica() const { return new DepositoSilicio(*this); }