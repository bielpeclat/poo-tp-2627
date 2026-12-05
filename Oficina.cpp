#include <algorithm>   // std::max

#include "Oficina.h"
#include "Item.h"
#include "PlacaFerro.h"
#include "SilicioPuro.h"
#include "Agua.h"
#include "KitHabitat.h"
#include "Fabrica.h"
#include "Settings.h"

Oficina::Oficina(const Coordenada& pos, Direcao dir)
    : Maquina(pos, dir), aProduzir(false), instanteInicio(0), progresso(0),
      kit(nullptr), instanteKit(0), melhorias(0) {
    // a receita vem do Settings; o caracter e o nome vem do proprio item
    PlacaFerro placa;
    SilicioPuro silicio;
    Agua agua;

    ingrediente[0] = placa.getCaracter();
    nomeIngrediente[0] = placa.getNome();
    necessario[0] = Settings::oficina_receita_placas_ferro;

    ingrediente[1] = silicio.getCaracter();
    nomeIngrediente[1] = silicio.getNome();
    necessario[1] = Settings::oficina_receita_silicio_puro;

    ingrediente[2] = agua.getCaracter();
    nomeIngrediente[2] = agua.getNome();
    necessario[2] = Settings::oficina_receita_agua;

    for (int i = 0; i < numIngredientes; i++) {
        tem[i] = 0;
    }
}

Oficina::~Oficina() {
    delete kit;   // se for vendida com o kit por entregar, o kit perde-se
}

Oficina::Oficina(const Oficina& outra)
    : Maquina(outra), aProduzir(outra.aProduzir), instanteInicio(outra.instanteInicio),
      progresso(outra.progresso), kit(nullptr), instanteKit(outra.instanteKit),
      melhorias(outra.melhorias) {
    for (int i = 0; i < numIngredientes; i++) {
        ingrediente[i] = outra.ingrediente[i];
        nomeIngrediente[i] = outra.nomeIngrediente[i];
        necessario[i] = outra.necessario[i];
        tem[i] = outra.tem[i];
    }
    if (outra.kit != nullptr) {
        kit = outra.kit->duplica();
    }
}

Oficina& Oficina::operator=(const Oficina& outra) {
    if (this == &outra) {
        return *this;
    }
    Maquina::operator=(outra);
    for (int i = 0; i < numIngredientes; i++) {
        ingrediente[i] = outra.ingrediente[i];
        nomeIngrediente[i] = outra.nomeIngrediente[i];
        necessario[i] = outra.necessario[i];
        tem[i] = outra.tem[i];
    }
    aProduzir = outra.aProduzir;
    instanteInicio = outra.instanteInicio;
    progresso = outra.progresso;
    delete kit;
    kit = (outra.kit != nullptr) ? outra.kit->duplica() : nullptr;
    instanteKit = outra.instanteKit;
    melhorias = outra.melhorias;
    return *this;
}

int Oficina::getCusto() const { return Settings::oficina_custo; }
char Oficina::getCaracter() const { return 'O'; }
std::string Oficina::getNome() const { return "Oficina"; }

std::string Oficina::getDescricao() const {
    std::string texto;
    if (kit != nullptr) {
        texto = "kit pronto por entregar";
    } else if (aProduzir) {
        texto = "a produzir (" + std::to_string(progresso) + "/"
              + std::to_string(Settings::oficina_duracao - melhorias * Settings::oficina_melhoria_reducao_duracao)
              + " instantes)";
    } else {
        texto = "receita:";
        for (int i = 0; i < numIngredientes; i++) {
            texto += " " + nomeIngrediente[i] + " " + std::to_string(tem[i]) + "/"
                   + std::to_string(necessario[i]) + (i < numIngredientes - 1 ? "," : "");
        }
    }
    return texto + "; melhorias " + std::to_string(melhorias) + "/"
         + std::to_string(Settings::oficina_melhoria_max);
}

// reconhece um ingrediente comparando-o com a receita (pelo caracter do item)
int Oficina::indiceIngrediente(const Item* item) const {
    for (int i = 0; i < numIngredientes; i++) {
        if (item->getCaracter() == ingrediente[i]) {
            return i;
        }
    }
    return -1;
}

bool Oficina::receitaCompleta() const {
    for (int i = 0; i < numIngredientes; i++) {
        if (tem[i] < necessario[i]) {
            return false;
        }
    }
    return true;
}

// so aceita um ingrediente da receita que ainda falte, e so se nao estiver ocupada
bool Oficina::aceita(const Item* item) const {
    if (item == nullptr || kit != nullptr || aProduzir) {
        return false;
    }
    int i = indiceIngrediente(item);
    return i >= 0 && tem[i] < necessario[i];
}

bool Oficina::recebe(Item* item, int instante) {
    if (!aceita(item)) {
        return false;                // nao ficou com ele: quem o tentou entregar continua dono
    }
    tem[indiceIngrediente(item)]++;
    delete item;                     // o ingrediente fica guardado na contagem e vai ser gasto no kit

    if (receitaCompleta()) {         // comeca a produzir assim que tem tudo
        aProduzir = true;
        instanteInicio = instante;
        progresso = 0;
    }
    return true;
}

void Oficina::atua(Fabrica& fabrica) {
    std::string pos = getPosicao().toString();

    // 1. Com o kit pronto: tenta entrega-lo (num instante depois de ficar pronto)
    if (kit != nullptr) {
        if (instanteKit >= fabrica.getInstante()) {
            return;
        }
        Maquina* vizinha = fabrica.getMaquinaVizinha(getPosicao(), getDirecao());
        if (vizinha != nullptr && vizinha->aceita(kit)
            && vizinha->recebe(kit, fabrica.getInstante())) {
            kit = nullptr;           // ja nao e meu: sem delete
        } else {
            fabrica.registaEvento("oficina " + pos + " cheia");
        }
        return;
    }

    // 2. A produzir: conta um instante (o instante em que a receita ficou completa nao conta)
    if (aProduzir) {
        if (instanteInicio >= fabrica.getInstante()) {
            return;
        }
        progresso++;
        int duracao = std::max(Settings::maquina_duracao_minima,
                               Settings::oficina_duracao
                               - melhorias * Settings::oficina_melhoria_reducao_duracao
                               - fabrica.getReducaoDuracao(*this));
        if (progresso < duracao) {
            return;
        }
        kit = new KitHabitat();      // os ingredientes foram gastos
        for (int i = 0; i < numIngredientes; i++) {
            tem[i] = 0;
        }
        aProduzir = false;
        progresso = 0;
        instanteKit = fabrica.getInstante();
        fabrica.registaEvento("oficina " + pos + " produziu " + kit->getCaracter());
    }
}

Maquina* Oficina::duplica() const {
    return new Oficina(*this);
}

// melhoria: -1 instante de producao por 30 creditos, so uma vez
int Oficina::getCustoMelhoria() const {
    if (melhorias >= Settings::oficina_melhoria_max) {
        return 0;                    // ja no maximo
    }
    return Settings::oficina_melhoria_custo;
}

void Oficina::melhora() {
    if (melhorias < Settings::oficina_melhoria_max) {
        melhorias++;
    }
}