#ifndef POO_TP_2627_OFICINA_H
#define POO_TP_2627_OFICINA_H

#include <string>
#include "Maquina.h"

// Produz kits de habitat com uma receita fixa (Settings):
// 2 placas de ferro + 1 silicio puro + 1 agua -> 1 kit de habitat.
// Aceita so os ingredientes que ainda faltam; quando os tem todos, produz durante N instantes;
// depois guarda o kit ate o conseguir entregar e, ate la, nao aceita nada.
class Oficina : public Maquina {
    static const int numIngredientes = 3;

    // a receita: o caracter de cada ingrediente (tirado do proprio item), o nome,
    // quantos sao precisos e quantos ja tem
    char ingrediente[numIngredientes];
    std::string nomeIngrediente[numIngredientes];
    int necessario[numIngredientes];
    int tem[numIngredientes];

    bool aProduzir;         // true depois de ter a receita completa
    int instanteInicio;     // instante em que a receita ficou completa (a producao conta a partir do seguinte)
    int progresso;          // instantes de producao ja feitos
    Item* kit;              // kit pronto, por entregar (nullptr se nao houver)
    int instanteKit;        // instante em que o kit ficou pronto (so sai num instante seguinte)
    int melhorias;          // melhorias de velocidade ja feitas (no maximo Settings::oficina_melhoria_max)

    int indiceIngrediente(const Item* item) const;   // posicao na receita, ou -1 se nao fizer parte
    bool receitaCompleta() const;

public:
    Oficina(const Coordenada& pos, Direcao dir);
    ~Oficina() override;

    // e dona de um Item* (o kit): copia profunda
    Oficina(const Oficina& outra);
    Oficina& operator=(const Oficina& outra);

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

#endif //POO_TP_2627_OFICINA_H