#ifndef POO_TP_2627_POSICAO_H
#define POO_TP_2627_POSICAO_H

#include <string>

class Terreno;   // so guardamos ponteiros
class Maquina;

// Uma celula da grelha: o terreno e a maquina que la estiver.
// A Posicao so aponta para eles; quem os cria e apaga e a Fabrica.
class Posicao {
   Terreno* terreno;   // nunca nullptr nas posicoes usadas da fabrica
   Maquina* maquina;   // nullptr se nao houver maquina

public:
   Posicao();

   // terreno
   Terreno* getTerreno() const { return terreno; }
   void defineTerreno(Terreno* t) { terreno = t; }   // nao apaga o antigo: a Fabrica trata disso
   Terreno* retiraTerreno() { Terreno* t = terreno; terreno = nullptr; return t; }
   char getCaracter() const;            // caracter do terreno
   std::string getDescricao() const;    // descricao do terreno

   // maquina colocada nesta posicao
   Maquina* getMaquina() const { return maquina; }
   void colocaMaquina(Maquina* m) { maquina = m; }
   Maquina* retiraMaquina() { Maquina* m = maquina; maquina = nullptr; return m; }
};

#endif //POO_TP_2627_POSICAO_H