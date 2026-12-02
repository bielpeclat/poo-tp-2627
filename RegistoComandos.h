//
// Created by gabriel-costa on 11/19/26.
//

#ifndef POO_TP_2627_REGISTOCOMANDOS_H
#define POO_TP_2627_REGISTOCOMANDOS_H

#include <vector>
#include "Comando.h"

std::vector<Comando*> criaTodosComandos(); // Não é uma classe.
// É uma função livre que não pertence a nenhuma class.
// Cria um objeto de cada um dos 17 comandos com new, põe-nos num vector e devolve-o.

#endif //POO_TP_2627_REGISTOCOMANDOS_H