#ifndef POO_TP_2627_RESUMO_H
#define POO_TP_2627_RESUMO_H

#include <string>

// O que aconteceu no ultimo instante (mostrado no painel).
// Array dinamico de std::string com o tamanho exato, sem colecoes da biblioteca.
// Como e dono do array: destrutor, construtor por copia e operator= (regra dos tres).
class Resumo {
    std::string* textos;   // nullptr se estiver vazio
    int quantidade;

public:
    Resumo();
    Resumo(const Resumo& outro);
    Resumo& operator=(const Resumo& outro);
    ~Resumo();

    void adiciona(const std::string& texto);   // acrescenta no fim
    void limpa();                              // fica vazio (inicio de cada instante)

    int getQuantidade() const { return quantidade; }
    const std::string& get(int i) const { return textos[i]; }   // so com 0 <= i < getQuantidade()
};

#endif //POO_TP_2627_RESUMO_H