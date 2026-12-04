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

Comando** criaTodosComandos(int& quantidade) {
   const int total = 17;
   Comando** lista = new Comando*[total];
   int n = 0;
   lista[n++] = new CmdFim();
   lista[n++] = new CmdAjuda();
   lista[n++] = new CmdExecuta();
   lista[n++] = new CmdLPosicao();
   lista[n++] = new CmdFabrica();
   lista[n++] = new CmdCarrega();
   lista[n++] = new CmdRecupera();
   lista[n++] = new CmdGrava();
   lista[n++] = new CmdDespede();
   lista[n++] = new CmdAtribui();
   lista[n++] = new CmdContrata();
   lista[n++] = new CmdMelhora();
   lista[n++] = new CmdEstado();
   lista[n++] = new CmdAvanca();
   lista[n++] = new CmdRoda();
   lista[n++] = new CmdVende();
   lista[n++] = new CmdCompra();
   quantidade = n;   // 17
   return lista;
}
