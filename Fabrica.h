#ifndef POO_TP_2627_FABRICA_H
#define POO_TP_2627_FABRICA_H

#include <string>
#include "Ecra.h"
#include "Posicao.h"
#include "Settings.h"
#include "Maquina.h"
#include "Equipa.h"
#include "Resumo.h"
#include "Envios.h"

class Terreno;   // so usados em ponteiros
class Item;


class Fabrica {

    int tam_Linhas_f, tam_Colunas_f;  // tamanho da fabrica sem contar com a regua (ABC...) e os +2 espacos da moldura.
    int creditos;
    int instante;

   Posicao grelha[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
   void colocaAleatorio(char simbolo, int quantos);
   void geraElementosAleatorios(); // colocar as crateras e os depositos

   void desenhaPainel(Ecra &ecra, int lInicial, int cInicial, int altura) const;

    static int quantidadeAleatoria();

    inline static const int larguraPainel = 30;
    inline static const int alturaMinimaPainel = 10;

    Equipa equipa;     // engenheiros
    Resumo resumo;     // o que aconteceu no ultimo instante (painel)
    Envios envios;     // itens enviados com sucesso para a Terra (estado)

    // Funções de apoio
    bool dentro(int l, int c) const; // (l,c) esta dentro da fabrica?
    int contaMaquinas() const;
    static Maquina* criaMaquina(char tipo, const Coordenada& pos, Direcao dir);
    static Terreno* criaTerreno(char simbolo);                  // '.', '#', '%', '$', '~' -> new do terreno certo
    void substituiTerreno(int l, int c, Terreno* novo);

   Fabrica(int l, int c, bool aleatoria);


public:
    Fabrica(int l, int c); // O nosso construtor pedido no Enunciado
    // esse construtor tem posicoes aleatorias (delegacao para outro construtor)

    ~Fabrica(); // Para apagar todas as máquinas
    Fabrica(const Fabrica& outra);              // copia profunda: definidos em FabricaCopia.cpp (G2)
    Fabrica& operator=(const Fabrica& outra);

    static Fabrica* carrega(const std::string& nomeFicheiro);
    void preparaEcra(Ecra &ecra, int lInicial = 0, int cInicial = 0) const;
    int getAlturaEcra() const;
    int getLarguraEcra() const;
    int getAlturaPainel() const;

   int getLinhas() const {return tam_Linhas_f;}
   int getColunas() const {return tam_Colunas_f;}

   int getCreditos() const {return creditos;}
   int getInstante() const {return instante;}
   const Posicao& getPosicao(int l, int c) const {return grelha[l][c];}

   std::string listaPosicao(const std::string& lc, int raio = 0) const;

    bool compraMaquina(char tipo, const Coordenada& pos, Direcao dir, std::string& erro);
    bool vendeMaquina(const Coordenada& pos, std::string& erro);
    bool rodaMaquina(const Coordenada& pos, Direcao dir, std::string& erro);

    void avancaInstante();        // Instante: maquinas atuam e guarda-se o resumo
    std::string estado() const;   // texto do comando estado

    // ----- usadas pelas maquinas -----
    void registaEvento(const std::string& texto); // Cada maquina anuncia o que aconteceu
    int getReducaoDuracao(const Maquina& m) const;          // engenheiros associados a m
    Item* extraiMateria(const Coordenada& pos);             // nullptr se nao houver deposito
    void registaVenda(const Item& item, bool perdido);      // lancador: creditos + envios + resumo
    void gasta(int valor);                                  // desconta e verifica o abandono dos engenheiros
    bool melhoraMaquina(const Coordenada& pos, std::string& erro);   // comando melhora (F5)

    // ----- engenheiros, usadas pelos comandos (G3) -----
    bool contrata(const std::string& nome, std::string& erro);
    bool atribui(int id, const Coordenada& pos, std::string& erro);
    bool despede(int id, std::string& erro);
    
    Maquina* getMaquinaVizinha(const Coordenada& pos, Direcao dir) const; // Transportador precisa
    // de perguntar à fábrica que máquina está ao seu lado, na sua direção.

};

#endif //POO_TP_2627_FABRICA_H
