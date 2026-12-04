#ifndef POO_TP_2627_TERRENO_H
#define POO_TP_2627_TERRENO_H

#include <string>

class Item;   // so usado em ponteiros

// Classe base abstrata do terreno de uma posicao: solo, cratera ou deposito.
// Substitui o antigo enum de tipos de terreno: cada tipo de terreno sabe o seu caracter,
// a sua descricao e o que permite fazer (polimorfismo em vez de switch).
class Terreno {
public:
    virtual ~Terreno() = default;

    virtual char getCaracter() const = 0;
    virtual std::string getDescricao() const = 0;
    virtual Terreno* duplica() const = 0;          // copia polimorfica (para a copia da Fabrica)

    virtual bool permiteMaquina() const { return true; }   // so a cratera devolve false
    virtual bool eSolo() const { return false; }           // so o solo devolve true (geracao aleatoria)
    virtual Item* extrai() { return nullptr; }             // so os depositos extraem materia-prima
    virtual bool esgotado() const { return false; }        // deposito sem materia-prima
};

#endif //POO_TP_2627_TERRENO_H