#ifndef POO_TP_2627_LANCADOR_H
#define POO_TP_2627_LANCADOR_H

#include "Maquina.h"

// Catapulta que envia itens para a Terra. Aceita qualquer item se nao tiver nenhum por lancar.
// So consegue lancar 1 item de N em N instantes (tem de recarregar).
// Ao lancar, a venda conta logo (Fabrica::registaVenda); o item pode perder-se (sem creditos).
// A direcao de saida e irrelevante.
class Lancador : public Maquina {
    Item* item;             // item por lancar (nullptr se nao tiver)
    int instanteRececao;    // instante em que recebeu o item (so o lanca num instante seguinte)
    int energia;            // instantes de recarga acumulados desde o ultimo lancamento
    int probPerda;          // % de o item se perder no lancamento (desce com as melhorias)

public:
    Lancador(const Coordenada& pos, Direcao dir);
    ~Lancador() override;

    // e dono de um Item*: copia profunda
    Lancador(const Lancador& outro);
    Lancador& operator=(const Lancador& outro);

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

#endif //POO_TP_2627_LANCADOR_H