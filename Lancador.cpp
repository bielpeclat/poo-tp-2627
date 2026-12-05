#include <cstdlib>     // rand
#include <algorithm>   // std::max

#include "Lancador.h"
#include "Item.h"
#include "Fabrica.h"
#include "Settings.h"

// comeca carregado: o primeiro item pode ser lancado logo no instante a seguir a chegar
Lancador::Lancador(const Coordenada& pos, Direcao dir)
    : Maquina(pos, dir), item(nullptr), instanteRececao(0),
      energia(Settings::lancador_recarga), probPerda(Settings::lancador_prob_perda) {}

Lancador::~Lancador() {
    delete item;   // se for vendido com um item por lancar, o item perde-se
}

Lancador::Lancador(const Lancador& outro)
    : Maquina(outro), item(nullptr), instanteRececao(outro.instanteRececao),
      energia(outro.energia), probPerda(outro.probPerda) {
    if (outro.item != nullptr) {
        item = outro.item->duplica();
    }
}

Lancador& Lancador::operator=(const Lancador& outro) {
    if (this == &outro) {
        return *this;
    }
    Maquina::operator=(outro);
    delete item;
    item = (outro.item != nullptr) ? outro.item->duplica() : nullptr;
    instanteRececao = outro.instanteRececao;
    energia = outro.energia;
    probPerda = outro.probPerda;
    return *this;
}

int Lancador::getCusto() const { return Settings::lancador_custo; }
char Lancador::getCaracter() const { return 'L'; }
std::string Lancador::getNome() const { return "Lancador"; }

std::string Lancador::getDescricao() const {
    std::string texto = (item != nullptr) ? "por lancar: " + item->getNome() : "sem item";
    return texto + "; recarga " + std::to_string(energia) + "/"
         + std::to_string(Settings::lancador_recarga) + "; perda " + std::to_string(probPerda) + "%";
}

// aceita qualquer item, desde que nao tenha nenhum por lancar
bool Lancador::aceita(const Item* novo) const {
    return novo != nullptr && item == nullptr;
}

bool Lancador::recebe(Item* novo, int instante) {
    if (!aceita(novo)) {
        return false;          // nao ficou com ele: quem o tentou entregar continua dono
    }
    item = novo;
    instanteRececao = instante;
    return true;
}

void Lancador::atua(Fabrica& fabrica) {
    // recarga: cada engenheiro associado tira 1 instante, nunca abaixo do minimo
    int recarga = std::max(Settings::maquina_duracao_minima,
                           Settings::lancador_recarga - fabrica.getReducaoDuracao(*this));
    if (energia < recarga) {
        energia++;             // continua a acumular energia, com ou sem item
    }

    if (item == nullptr || instanteRececao >= fabrica.getInstante() || energia < recarga) {
        return;                // nada para lancar, chegou agora, ou ainda nao recarregou
    }

    bool perdido = (rand() % 100 < probPerda);
    fabrica.registaVenda(*item, perdido);   // soma os creditos e conta o envio (se nao se perdeu)
    delete item;                            // o item saiu da fabrica
    item = nullptr;
    energia = 0;                            // volta a recarregar
}

Maquina* Lancador::duplica() const {
    return new Lancador(*this);
}

// melhoria: -10% de perda por 25 creditos, ate chegar a 0%
int Lancador::getCustoMelhoria() const {
    if (probPerda <= 0) {
        return 0;
    }
    return Settings::lancador_melhoria_custo;
}

void Lancador::melhora() {
    probPerda = std::max(0, probPerda - Settings::lancador_melhoria_reducao_prob);
}