#include "Gelo.h"
#include "Agua.h"
#include "Settings.h"

std::string Gelo::getNome() const {
   return "Gelo";
}

char Gelo::getCaracter() const {
   return 'g';
}

int Gelo::getValor() const {
   return Settings::valor_gelo;
}

Item* Gelo::duplica() const {
   return new Gelo(*this);
}

Item* Gelo::transforma() const {
   return new Agua();
}