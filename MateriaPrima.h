#ifndef POO_TP_2627_MATERIAPRIMA_H
#define POO_TP_2627_MATERIAPRIMA_H

#include "Item.h"

// Classe intermedia abstrata: minerio de ferro, silicio bruto e gelo.
// Cada materia-prima sabe em que produto refinado se transforma.
class MateriaPrima : public Item {
public:
    const MateriaPrima* comoMateriaPrima() const override { return this; }

    virtual Item* transforma() const = 0;   // cria o produto refinado (quem chama fica dono)
};

#endif //POO_TP_2627_MATERIAPRIMA_H