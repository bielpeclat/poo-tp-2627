#include <algorithm>   // std::max

#include "Refinaria.h"
#include "Item.h"
#include "MateriaPrima.h"
#include "Fabrica.h"
#include "Settings.h"

Refinaria::Refinaria(const Coordenada& pos, Direcao dir)
    : Maquina(pos, dir), materia(nullptr), produto(nullptr),
      instanteRececao(0), instanteProduto(0), progresso(0) {}

Refinaria::~Refinaria() {
    delete materia;
    delete produto;
}

Refinaria::Refinaria(const Refinaria& outra)
    : Maquina(outra), materia(nullptr), produto(nullptr),
      instanteRececao(outra.instanteRececao), instanteProduto(outra.instanteProduto),
      progresso(outra.progresso) {
    if (outra.materia != nullptr) materia = outra.materia->duplica();
    if (outra.produto != nullptr) produto = outra.produto->duplica();
}

Refinaria& Refinaria::operator=(const Refinaria& outra) {
    if (this == &outra) {
        return *this;
    }
    Maquina::operator=(outra);
    delete materia;
    delete produto;
    materia = (outra.materia != nullptr) ? outra.materia->duplica() : nullptr;
    produto = (outra.produto != nullptr) ? outra.produto->duplica() : nullptr;
    instanteRececao = outra.instanteRececao;
    instanteProduto = outra.instanteProduto;
    progresso = outra.progresso;
    return *this;
}

int Refinaria::getCusto() const { return Settings::refinaria_custo; }
char Refinaria::getCaracter() const { return 'R'; }
std::string Refinaria::getNome() const { return "Refinaria"; }

std::string Refinaria::getDescricao() const {
    if (produto != nullptr) {
        return "produto pronto por entregar: " + produto->getNome();
    }
    if (materia != nullptr) {
        return "a refinar " + materia->getNome() + " (" + std::to_string(progresso) + "/"
             + std::to_string(Settings::refinaria_duracao) + " instantes)";
    }
    return "vazia";
}

// so aceita materia-prima, 1 de cada vez, e so se estiver completamente vazia
bool Refinaria::aceita(const Item* item) const {
    return item != nullptr && materia == nullptr && produto == nullptr
           && item->comoMateriaPrima() != nullptr;
}

bool Refinaria::recebe(Item* item, int instante) {
    if (!aceita(item)) {
        return false;            // nao ficou com ele: quem o tentou entregar continua dono
    }
    materia = item;              // a transformacao comeca ja
    instanteRececao = instante;
    progresso = 0;
    return true;
}

void Refinaria::atua(Fabrica& fabrica) {
    std::string pos = getPosicao().toString();

    // 1. Com o produto pronto: tenta entrega-lo (num instante depois de ficar pronto)
    if (produto != nullptr) {
        if (instanteProduto >= fabrica.getInstante()) {
            return;
        }
        Maquina* vizinha = fabrica.getMaquinaVizinha(getPosicao(), getDirecao());
        if (vizinha != nullptr && vizinha->aceita(produto)
            && vizinha->recebe(produto, fabrica.getInstante())) {
            produto = nullptr;   // ja nao e meu: sem delete
        } else {
            fabrica.registaEvento("refinaria " + pos + " cheia");
        }
        return;
    }

    // 2. A refinar: conta um instante (o da rececao nao conta)
    if (materia != nullptr) {
        if (instanteRececao >= fabrica.getInstante()) {
            return;
        }
        progresso++;
        int duracao = std::max(Settings::maquina_duracao_minima,
                               Settings::refinaria_duracao - fabrica.getReducaoDuracao(*this));
        if (progresso < duracao) {
            return;
        }
        // cada materia-prima sabe em que se transforma
        produto = materia->comoMateriaPrima()->transforma();
        delete materia;
        materia = nullptr;
        progresso = 0;
        instanteProduto = fabrica.getInstante();
        fabrica.registaEvento("refinaria " + pos + " produziu " + produto->getCaracter());
    }
}

Maquina* Refinaria::duplica() const {
    return new Refinaria(*this);
}