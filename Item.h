#ifndef POO_TP_2627_ITEM_H
#define POO_TP_2627_ITEM_H

#include <string>

class MateriaPrima;   // so usado em ponteiros

class Item { // Classe -abstrata- para todos os itens que circulam pela fabrica
public:
   virtual ~Item() = default;

   virtual std::string getNome() const = 0;
   virtual char getCaracter() const = 0;
   virtual int getValor() const = 0;  // valor em creditos

   virtual Item* duplica() const = 0;   // copia polimorfica (para copiar maquinas e a fabrica)

   // devolve este item visto como materia-prima, ou nullptr se nao for uma (usado pela refinaria)
   virtual const MateriaPrima* comoMateriaPrima() const { return nullptr; }
};

#endif //POO_TP_2627_ITEM_H