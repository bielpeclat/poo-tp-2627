#include <cstdlib>
#include <ctime>

#include "Simulador.h"

int main() {

   srand(static_cast<unsigned>(time(nullptr))); // Afeta as posições das crateras e dos depósitos
                                                // Quantidade inicial de depósito
                                                // Perda de items no Silo
    // time(nullptr) devolve a hora atual em segundos, srand define essa hora como semente do gerador
    // static_cast<unsigned> converte esse valor time_t para unsigned - tipo que o srand recebe.

   Simulador sim;
   sim.corre();

   return 0;   // ao sair do main, o destrutor do Simulador liberta tudo.
}