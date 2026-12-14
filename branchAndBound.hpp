#ifndef BRANCHANDBOUND_HPP
#define BRANCHANDBOUND_HPP

#include "caso.hpp"
#include "primeiraFase.hpp"
#include <vector>
#include "simplex.hpp"
#include <string>

constexpr int LIMITE_NOS = 1000000;
constexpr double EPS_INTEIRO = 1e-6;
constexpr double EPS_PODA = 1e-7;

struct Ramificacao{
    int variavel;
    Operador operador;
    double valor;
};

struct No{
    std::vector<Ramificacao> ramificacoes;
};

struct ResultadoPLI{
    Status status;
    double z;
    std::vector<double> x;
    int nos;
    int incumbentes;
    bool limiteAtingido;
};

class BranchAndBound
{
private:
    
public:
    static void montarRestricoesDoNo(const No& no, int variaveisDecisao, int restricoes, 
        std::vector<double>& matriz, std::vector<Operador>& operadores, 
        std::vector<double>& ladosDireitos);
    
    static int primeiraFracionaria(const std::vector<double>&x, const std::vector<bool>& ehInteira);
    static void ramificar(const No& no, int variavel, double valor, std::vector<No>& pilha);
    static void imprimirNo(int numero, const No& no, const ResultadoLP& relaxacao, const std::string& decisao);
    static ResultadoPLI resolver(const Caso& caso, const std::vector<bool>& ehInteira, bool modoImpressao = false);
    static void imprimirResultado(const ResultadoPLI& resultado, const std::vector<bool>& ehInteira);
};

#endif