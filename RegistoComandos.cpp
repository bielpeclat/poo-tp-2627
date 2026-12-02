//
// Created by gabriel-costa on 11/19/26.
//

#include "RegistoComandos.h"
#include "CmdFim.h"
#include "CmdAjuda.h"
#include "CmdExecuta.h"
#include "CmdLPosicao.h"
#include "CmdFabrica.h"
#include "CmdCarrega.h"
#include "CmdRecupera.h"
#include "CmdGrava.h"
#include "CmdDespede.h"
#include "CmdAtribui.h"
#include "CmdContrata.h"
#include "CmdMelhora.h"
#include "CmdEstado.h"
#include "CmdAvanca.h"
#include "CmdRoda.h"
#include "CmdVende.h"
#include "CmdCompra.h"

std::vector<Comando*> criaTodosComandos() {
   std::vector<Comando*> local;
   local.push_back(new CmdFim());
   local.push_back(new CmdAjuda());
   local.push_back(new CmdExecuta());
   local.push_back(new CmdLPosicao());
   local.push_back(new CmdFabrica());
   local.push_back(new CmdCarrega());
   local.push_back(new CmdRecupera());
   local.push_back(new CmdGrava());
   local.push_back(new CmdDespede());
   local.push_back(new CmdAtribui());
   local.push_back(new CmdContrata());
   local.push_back(new CmdMelhora());
   local.push_back(new CmdEstado());
   local.push_back(new CmdAvanca());
   local.push_back(new CmdRoda());
   local.push_back(new CmdVende());
   local.push_back(new CmdCompra());
   return local;
}

// push_back() é uma função do std::vector que acrescenta um elemento
// no fim do vetor, que cresce uma posição.
// A partir daqui, o Simulador é dono dos 17 objetos e apaga-os no destrutor.

// new CmdFim devolve CmdFim* que é convertido em Comando* porque CmdFim deriva de Comando.

// Upcasting: um ponteiro para a derivada pode ser guardado num ponteiro para a base.
// (Comando* c = new CmdFim();).
// É isto que permite ter 17 tipos diferentes num único vector.

// Slicing: guardar um objeto derivado por valor numa variável da base copia só a parte da base.
// A parte da derivada perde-se e as funções virtuais chamam a versão da base.
// Por isso, polimorfismo implica ponteiros ou referências.

// Quem faz new e quem faz delete: o new é feito aqui e o delete é feito no destrutor do Simulador.
// A posse passa do registo para o Simulador no momento do return.
// Isto tem de estar claro na tua cabeça, porque a pergunta "quem liberta esta memória?" aparece sempre.