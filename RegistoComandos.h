//
// Created by gabriel-costa on 11/19/26.
//

#ifndef POO_TP_2627_REGISTOCOMANDOS_H
#define POO_TP_2627_REGISTOCOMANDOS_H

#include "Comando.h"

// Funcao livre (nao pertence a nenhuma classe).
// Cria um objeto de cada comando com new, guarda-os num array dinamico de Comando*
// e devolve-o; em "quantidade" fica o numero de comandos criados.
// Quem chama (o Simulador) passa a ser dono: apaga cada comando e depois o array.
Comando** criaTodosComandos(int& quantidade);

#endif //POO_TP_2627_REGISTOCOMANDOS_H