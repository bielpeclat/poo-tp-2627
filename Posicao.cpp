#include "Posicao.h"
#include "Terreno.h"

Posicao::Posicao() : terreno(nullptr), maquina(nullptr) {}

char Posicao::getCaracter() const {
   if (terreno == nullptr) return ' ';
   return terreno->getCaracter();
}

std::string Posicao::getDescricao() const {
   if (terreno == nullptr) return "?";
   return terreno->getDescricao();
}