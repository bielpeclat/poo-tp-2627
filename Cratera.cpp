#include "Cratera.h"

char Cratera::getCaracter() const { return '#'; }
std::string Cratera::getDescricao() const { return "Cratera"; }
Terreno* Cratera::duplica() const { return new Cratera(*this); }
bool Cratera::permiteMaquina() const { return false; }