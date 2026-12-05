#ifndef POO_TP_2627_REFINARIA_H
#define POO_TP_2627_REFINARIA_H

#include "Maquina.h"

// Transforma 1 materia-prima num produto refinado (ferro -> placa, silicio bruto -> puro,
// gelo -> agua). A transformacao demora N instantes; depois tenta entregar o produto.
// Enquanto estiver ocupada (a refinar ou com o produto por entregar) nao aceita nada.
class Refinaria : public Maquina {
    Item* materia;          // materia-prima a ser refinada (nullptr se nao houver)
    Item* produto;          // produto pronto, por entregar (nullptr se nao houver)
    int instanteRececao;    // instante em que recebeu a materia-prima
    int instanteProduto;    // instante em que o produto ficou pronto (so sai num instante seguinte)
    int progresso;          // instantes de transformacao ja feitos

public:
    Refinaria(const Coordenada& pos, Direcao dir);
    ~Refinaria() override;

    // e dona de dois Item*: copia profunda
    Refinaria(const Refinaria& outra);
    Refinaria& operator=(const Refinaria& outra);

    int getCusto() const override;
    char getCaracter() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;

    bool aceita(const Item* item) const override;
    bool recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;
    // nao e melhoravel: fica com o getCustoMelhoria/melhora da Maquina
};

#endif //POO_TP_2627_REFINARIA_H