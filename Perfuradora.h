#ifndef POO_TP_2627_PERFURADORA_H
#define POO_TP_2627_PERFURADORA_H

#include "Maquina.h"

// Extrai materia-prima do deposito onde esta e entrega-a na sua direcao.
// Guarda no maximo 1 item por entregar e nao aceita itens de outras maquinas.
class Perfuradora : public Maquina {
    Item* item;              // unidade extraida por entregar (nullptr se nao tiver)
    int instanteExtracao;    // instante em que extraiu o item (so o entrega num instante seguinte)
    int contador;            // instantes passados, sem item, desde a ultima extracao
    int probPerda;           // % de perder o item extraido (desce com as melhorias)

public:
    Perfuradora(const Coordenada& pos, Direcao dir);
    ~Perfuradora() override;

    // e dona de um Item*: copia profunda
    Perfuradora(const Perfuradora& outra);
    Perfuradora& operator=(const Perfuradora& outra);

    int getCusto() const override;
    char getCaracter() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;

    bool aceita(const Item* item) const override;
    bool recebe(Item* item, int instante) override;
    void atua(Fabrica& fabrica) override;
    Maquina* duplica() const override;

    int getCustoMelhoria() const override;
    void melhora() override;
};

#endif //POO_TP_2627_PERFURADORA_H