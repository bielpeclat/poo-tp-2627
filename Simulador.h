#ifndef POO_TP_2627_SIMULADOR_H
#define POO_TP_2627_SIMULADOR_H

#include <string>
#include <vector>

class Fabrica; // Apenas usado para as funções saberem da existência destas classes.
class Comando; // Declaração antecipada - .h só usa ponteiros e referências, portanto basta saber que as classes existem.
// Usado para evitar includes circulares, os #includes verdadeiros ficam no .cpp

class Simulador {
    Fabrica* fabrica;                 // nullptr até a fábrica ser criada. Ponteiro porque a fábrica ainda não existe quando o Simulador é criado, e o tamanho só se conhece depois
    std::vector<Comando*> comandos;   // vector que contem 1 objeto para cada comando. Ponteiros porque não se pode guardar uma classe abstrata por valor num vetor.
    bool terminado;                   // passa a true com o fim da simulação - condição de paragem do ciclo principal.
    bool aExecutarFicheiro;           // True enquanto está a correr um executa - impede um executa dentro de outro.

    static std::vector<std::string> separaPalavras(const std::string& linha); // usa istringstream que trata a string como o cin
    // >> salta espaços seguidos.

public:
    Simulador();
    ~Simulador();

    //proibição que objetos da classe Simulador sejam copiados.
    Simulador(const Simulador&) = delete; // Construtor por cópia, criação de um objeto novo a partir de outro que já existe
    Simulador& operator=(const Simulador&) = delete; // Operador de atribuição: 2 objetos já existem e faz-se a = b.
    // ambos = delete porque estamos a dizer: Esta classe não pode ser copiada.

    void corre(); // Ciclo principal do Simulador, vai ler do teclado
    // Mostra a mensagem inicial e entra em while (!terminado)
    // Lê a linha inteira, se getline falhar faz break e o programa termina de forma limpa.

    void processaLinha(const std::string& linha);        // 1. separa em palavras         → {"compra", "t", "ce", "d"}
                                                         // 2. procura o comando          → "compra" → CmdCompra
    // validação antes da verificação de fábrica         // 3. pede-lhe para validar      → cmd->valida({"t","ce","d"}, erro)
                                                         // 4. verifica se precisa da fabrica e se ela existe
                                                         // 5. manda executar             → cmd->executa(*this, {"t","ce","d"})

    bool executaFicheiro(const std::string& nomeFicheiro); // lê um ficheiro inteiro de comandos.
    // Abre um ifstream, se !f devolve false e o CmdExecuta mostra erro.
    // aExecutarFicheiro = true;
    // Lê linha a linha, "fim" pára a leitura.
    // Salta as linhas vazias.

    // Propriedade dos Comandos
    bool temFabrica() const { return fabrica != nullptr; }
    Fabrica& getFabrica() { return *fabrica; }           // Chamada depois do temFabrica()
    void defineFabrica(Fabrica* nova);                   // defineFabrica() guarda o ponteiro, é o Simulador fica encarregue do delete no fim, e não o comando que fez o new.
    // Ou seja, faz delete fabrica e depois fabrica = nova. Existe porque o atributo é privado e os comandos não lhe podem escrever diretamente.
    // Na prática o delete nunca apaga nada, pq os comandos recusam criar uma segunda fábrica, mas protege contra fugas de memórias.
    void mostraEcra() const; // Cria um ecra na stack, tamanho pelas funções getAlturaEcra e getLarguraEcra, chama preparaEcra e depois ecra.mostra.
    // Ecra é destruido no fim da função. Acontece a cada Instante.

    void termina() { terminado = true; }
    bool estaAExecutarFicheiro() const { return aExecutarFicheiro; }

    Comando* procuraComando(const std::string& nome) const; // Encontra um comando apartir do seu nome. - getNome()
                                                            // Percorre o vetor e devolve o comando cujo nome coincide, ou nullptr se não houver nenhum.
    const std::vector<Comando*>& getComandos() const { return comandos; } // É usada pelo ajuda sem parâmetro, que tem de mostrar a sintaxe de todos os comandos.
};

#endif //POO_TP_2627_SIMULADOR_H
