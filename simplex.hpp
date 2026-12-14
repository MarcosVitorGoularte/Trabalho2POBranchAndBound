#ifndef SIMPLEX_HPP
#define SIMPLEX_HPP

#include "caso.hpp"
#include "primeiraFase.hpp"
#include <vector>

struct ResultadoLP {
    Status status;
    double z;
    std::vector<double> x;
    int iteracoesFase1;
    int iteracoesFase2;
    Caso casoFinal;
};

class Simplex
{
private:
    static Caso montarCaso(int variaveisDecisao, int restricoes, Sentido sentido,
        const std::vector<double>& coeficientesFuncaoObjetivo, const std::vector<double>& matrizCoeficientesLadoEsquerdo,
        const std::vector<Operador>& operadores, const std::vector<double>& ladosDireitos);
    static Status executarFases(Caso& caso, int& iteracoesFase1, int& iteracoesFase2);
    static double extrairZ(const Caso& caso);
public:
    static ResultadoLP resolverProgramacaoLinear(int variaveisDecisao, int restricoes, Sentido sentido,
        const std::vector<double>& coeficientesFuncaoObjetivo, const std::vector<double>& matrizCoeficientesLadoEsquerdo,
        const std::vector<Operador>& operadores, const std::vector<double>& ladosDireitos, bool modoImpressao = false);
    static std::vector<double> extrairX(const std::vector<double>& tableau, const std::vector<int>& base,
        int variaveisDecisao, int restricoes, int totalColunas);
};

#endif
