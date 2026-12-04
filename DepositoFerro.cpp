#include "DepositoFerro.h"
#include "MinerioFerro.h"

DepositoFerro::DepositoFerro(int quantidade) : Deposito(quantidade) {}

char DepositoFerro::getCaracter() const { return '%'; }
std::string DepositoFerro::getNomeMateria() const { return "Ferro"; }
Item* DepositoFerro::criaItem() const { return new MinerioFerro(); }
Terreno* DepositoFerro::duplica() const { return new DepositoFerro(*this); }