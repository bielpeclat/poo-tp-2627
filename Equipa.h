#ifndef POO_TP_2627_EQUIPA_H
#define POO_TP_2627_EQUIPA_H

#include <string>

class Maquina;

// Os engenheiros da fabrica.
// Passo 0: so a interface, com corpos minimos. A implementacao e o G3 (Gabriel).
class Equipa {
public:
    int getQuantidade() const;                   // quantos engenheiros ha
    void pagaSalarios(int& creditos);            // desconta o salario de cada um
    void verificaAbandono(int creditos);         // creditos <= 0: saem todos
    void libertaDe(const Maquina* m);            // a maquina foi vendida: os seus engenheiros ficam livres
    int reducao(const Maquina* m) const;         // instantes a menos nas operacoes desta maquina
    std::string listagem() const;                // texto para o comando estado
};

#endif //POO_TP_2627_EQUIPA_H