#ifndef POO_TP_2627_COMANDO_H
#define POO_TP_2627_COMANDO_H

#include <string>
#include <vector>
#include "Maquina.h"   // enum Direcao

// Hierarquia polimórfica - Cada comando é uma classe própria, classe chama-se Comando e há um executa() virtual.
// O Simulador só trabalha com Comando* e nunca sabe qual comando está a usar.

class Simulador;
class Fabrica;

class Comando { // Classe -abstrata- para TODOS os Comandos

    std::string nome; // "compra"
    std::string sintaxe; // "compra <tipo> <lc> <dir>"
    // privados, as derivadas passam os valores pelo construtor:
    // CmdCompra::CmdCompra() : Comando("compra", "compra <tipo> <lc> <dir>") {}

public:
    Comando(const std::string& nome, const std::string& sintaxe); // ex: "compra", "compra <tipo> <lc> <dir>"
    virtual ~Comando() = default; // Simulador faz delete de um Comando*. Sem virtual, o destrutor da derivada não seria chamado.

    const std::string& getNome() const { return nome; }
    const std::string& getSintaxe() const { return sintaxe; }
    // procuraComando usa o nome, o ajuda e as mensagens de erro usam a sintaxe.
    // Devolvem const std::string&, uma referência, para não copiarem a string.

    virtual std::string getAjuda() const = 0;   // - "ajuda <comando>"
    // Cada comando escreve a sua ajuda detalhada.

    // a maioria dos comandos so funciona depois de a fabrica existir;
    // fabrica, carrega, executa, ajuda e fim fazem override para devolver false
    virtual bool precisaFabrica() const { return true; } // Maior parte dos comandos precisa da fábrica portanto
                                                         // esta função serve de verificação.

    virtual bool valida(const std::vector<std::string>& args, std::string& erro) const = 0; // Recebe os argumentos passados na sintaxe.
                                                                                            // Se tem 3 argumentos, se a máquina é válida, se as coordenadas têm 2 letras
                                                                                            // e se a letra da direção é válida.

    virtual void executa(Simulador& sim, const std::vector<std::string>& args) = 0; // valida devolveu true? então executa o comando. Recebe Simulador& para poder aceder à fábrica.

protected: // Para que apenas a própria classe Comando e as suas derivadas possam usar estas funções.

    static bool verificaNumArgs(const std::vector<std::string>& args, int min, int max, std::string& erro);
    // args é o vetor com as palavras que vêm depois do nome do comando:
    // Cada comando (ex: compra, avanca, fim, etc.) aceita um número diferente de argumentos. O min e o max dizem quantos aceita.

    static bool eInteiro(const std::string& s);
    static bool eDirecao(const std::string& s);             // c, b, e, d -  se é uma das 4 direções.
    static Direcao paraDirecao(const std::string& s);       // "c|b|e|d" -> Direcao (so chamar depois de eDirecao ter dado true)
    static bool eTipoMaquina(const std::string& s);         // p, t, r, o, s, l - se é um tipo de máquina válido
    static bool eFormatoPosicao(const std::string& s);      // se são 2 letras minúsculas dentro do máximo 26x26. (Não precisa da Fábrica - Pode ser usada no valida)
    static bool posicaoNaFabrica(const Fabrica& f, const std::string& lc); // Se a posição cabe dentro da fábrica em questão. (Precisa da Fábrica - Só pode ser usada no executa)
};

// Classe abstrata: é a classe que tem pelo menos uma função virtual pura (= 0) - getAjuda(), executa(), valida(). Não se pode instanciar: new Comando(...) não compila. Só se criam as derivadas.

// Virtual pura e virtual normal: a virtual pura (= 0) obriga as derivadas a implementá-la. A virtual normal tem uma versão por omissão que as derivadas podem substituir.
// O precisaFabrica é o exemplo da segunda.

// Polimorfismo em ação: em cmd->executa(*this, args), o cmd é um Comando*, mas corre o executa da classe verdadeira do objeto (CmdCompra, CmdAvanca, …).
// Isto chama-se ligação dinâmica e só funciona porque a função é virtual e é chamada através de um ponteiro ou de uma referência.

// Destrutor virtual: em qualquer classe base com funções virtuais, o destrutor tem de ser virtual. Senão, o delete de um ponteiro da base só chama o destrutor da base.

// Override: nas derivadas, faz o compilador confirmar que a função existe mesmo na base com a mesma assinatura. Se te enganares num const ou num parâmetro,
// dá erro em vez de criar uma função nova sem dares por isso.

// Porque é que valida é const e executa não: validar só lê. Executar pode mudar o estado, no Simulador ou na Fábrica.

// Erro por referência: é a forma de uma função devolver duas coisas, o bool (se correu bem) e a string (porquê falhou).

#endif //POO_TP_2627_COMANDO_H
