#include "Solo.h"

char Solo::getCaracter() const { return ' '; }
std::string Solo::getDescricao() const { return "Solo"; }
Terreno* Solo::duplica() const { return new Solo(*this); }
bool Solo::eSolo() const { return true; }