#include "DepositoGelo.h"
#include "Gelo.h"

DepositoGelo::DepositoGelo(int quantidade) : Deposito(quantidade) {}

char DepositoGelo::getCaracter() const { return '~'; }
std::string DepositoGelo::getNomeMateria() const { return "Gelo"; }
Item* DepositoGelo::criaItem() const { return new Gelo(); }
Terreno* DepositoGelo::duplica() const { return new DepositoGelo(*this); }