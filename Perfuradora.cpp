#include <cstdlib>     // rand
#include <algorithm>   // std::max

#include "Perfuradora.h"
#include "Item.h"
#include "Fabrica.h"
#include "Settings.h"

Perfuradora::Perfuradora(const Coordenada& pos, Direcao dir)
    : Maquina(pos, dir), item(nullptr), instanteExtracao(0), contador(0),
      probPerda(Settings::perfuradora_prob_perda) {}

Perfuradora::~Perfuradora() {
    delete item;   // se for vendida com um item, o item perde-se
}

Perfuradora::Perfuradora(const Perfuradora& outra)
    : Maquina(outra), item(nullptr), instanteExtracao(outra.instanteExtracao),
      contador(outra.contador), probPerda(outra.probPerda) {
    if (outra.item != nullptr) {
        item = outra.item->duplica();
    }
}

Perfuradora& Perfuradora::operator=(const Perfuradora& outra) {
    if (this == &outra) {
        return *this;
    }
    Maquina::operator=(outra);
    delete item;
    item = nullptr;
    if (outra.item != nullptr) {
        item = outra.item->duplica();
    }
    instanteExtracao = outra.instanteExtracao;
    contador = outra.contador;
    probPerda = outra.probPerda;
    return *this;
}

int Perfuradora::getCusto() const { return Settings::perfuradora_custo; }
char Perfuradora::getCaracter() const { return 'P'; }
std::string Perfuradora::getNome() const { return "Perfuradora"; }

std::string Perfuradora::getDescricao() const {
    std::string texto;
    if (item != nullptr) {
        texto = "por entregar: " + item->getNome();
    } else {
        texto = "sem item; " + std::to_string(contador) + "/"
              + std::to_string(Settings::perfuradora_periodo) + " instantes ate extrair";
    }
    return texto + "; perda " + std::to_string(probPerda) + "%";
}

// Enunciado: a perfuradora nao aceita itens vindos de outras maquinas
bool Perfuradora::aceita(const Item*) const { return false; }
bool Perfuradora::recebe(Item*, int) { return false; }

void Perfuradora::atua(Fabrica& fabrica) {
    std::string pos = getPosicao().toString();

    // 1. Com item: tenta entrega-lo (so num instante depois de o extrair)
    if (item != nullptr) {
        if (instanteExtracao >= fabrica.getInstante()) {
            return;
        }
        Maquina* vizinha = fabrica.getMaquinaVizinha(getPosicao(), getDirecao());
        if (vizinha != nullptr && vizinha->aceita(item)
            && vizinha->recebe(item, fabrica.getInstante())) {
            item = nullptr;                              // ja nao e meu: sem delete
        } else {
            fabrica.registaEvento("perfuradora " + pos + " cheia");
        }
        return;
    }

    // 2. Sem item: conta os instantes e extrai quando chegar ao periodo
    //    (cada engenheiro associado tira 1 instante, nunca abaixo do minimo)
    int periodo = std::max(Settings::maquina_duracao_minima,
                           Settings::perfuradora_periodo - fabrica.getReducaoDuracao(*this));
    contador++;
    if (contador < periodo) {
        return;
    }
    contador = 0;

    Item* extraido = fabrica.extraiMateria(getPosicao());   // nullptr se nao estiver num deposito
    if (extraido == nullptr) {
        return;
    }

    if (rand() % 100 < probPerda) {                         // perdeu-se
        fabrica.registaEvento("perfuradora " + pos + " perdeu " + extraido->getCaracter());
        delete extraido;
        return;
    }

    item = extraido;                                        // passa a ser dona do item
    instanteExtracao = fabrica.getInstante();
    fabrica.registaEvento("perfuradora " + pos + " extraiu " + item->getCaracter());
}

Maquina* Perfuradora::duplica() const {
    return new Perfuradora(*this);
}

// melhoria: -10% de perda por 15 creditos, ate chegar a 0%
int Perfuradora::getCustoMelhoria() const {
    if (probPerda <= 0) {
        return 0;                                           // ja no maximo
    }
    return Settings::perfuradora_melhoria_custo;
}

void Perfuradora::melhora() {
    probPerda = std::max(0, probPerda - Settings::perfuradora_melhoria_reducao_prob);
}