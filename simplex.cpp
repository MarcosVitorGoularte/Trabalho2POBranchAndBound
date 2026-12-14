#include "simplex.hpp"
#include "caso.hpp"
#include "preProcessamento.hpp"
#include "primeiraFase.hpp"
#include "segundaFase.hpp"
#include <string>
#include <utility>
#include <vector>

Caso Simplex::montarCaso(int variaveisDecisao, int restricoes, Sentido sentido,
        const std::vector<double>& coeficientesFuncaoObjetivo, const std::vector<double>& matrizCoeficientesLadoEsquerdo,
        const std::vector<Operador>& operadores, const std::vector<double>& ladosDireitos){
    std::vector<std::string> nomesVariaveisOrdem;
    std::vector<TipoVariavel> tiposVariaveis;

    for(int j = 0; j < variaveisDecisao; ++j){
        nomesVariaveisOrdem.push_back("x" + std::to_string(j + 1));
        tiposVariaveis.push_back(DECISAO);
    }
    return Caso(variaveisDecisao, restricoes, sentido, coeficientesFuncaoObjetivo, matrizCoeficientesLadoEsquerdo,
        operadores, ladosDireitos, nomesVariaveisOrdem, tiposVariaveis);
}

Status Simplex::executarFases(Caso& caso, int& iteracoesFase1, int& iteracoesFase2){
    PreProcessamento::verificarDireitaNegativa(caso);
    PreProcessamento::criarVariaveisAuxiliares(caso);
    PreProcessamento::ajustarSentido(caso);

    StatusFinalPrimeiraFase fase1 = PrimeiraFase::executarPrimeiraFase(caso);
    iteracoesFase1 = fase1.iteracoes;
    if(fase1.status == ILIMITADA){
        return FALHA_NUMERICA;
    }
    if(fase1.status != OTIMA && fase1.status != SEM_ARTIFICIAL){
        return fase1.status;
    }

    StatusFinalSegundaFase fase2 = SegundaFase::executarSegundaFase(caso);
    iteracoesFase2 = fase2.iteracoes;
    return fase2.status;
}

double Simplex::extrairZ(const Caso& caso){
    int restricoes = caso.getRestricoes();
    int totalColunas = caso.getTotalColunasTableau();
    const std::vector<double>& tableau = caso.getTableau();

    double z = tableau[restricoes * totalColunas + totalColunas - 1];
    if(caso.getSentido() == MINIMIZAR){
        z = -z;
    }
    return z;
}

std::vector<double> Simplex::extrairX(const std::vector<double>& tableau, const std::vector<int>& base,
        int variaveisDecisao, int restricoes, int totalColunas){
    std::vector<double> x(variaveisDecisao, 0.0);
    for(int i = 0; i < restricoes; ++i){
        if(base[i] < variaveisDecisao){
            x[base[i]] = tableau[i * totalColunas + totalColunas - 1];
        }
    }
    return x;
}

ResultadoLP Simplex::resolverProgramacaoLinear(int variaveisDecisao, int restricoes, Sentido sentido,
        const std::vector<double>& coeficientesFuncaoObjetivo, const std::vector<double>& matrizCoeficientesLadoEsquerdo,
        const std::vector<Operador>& operadores, const std::vector<double>& ladosDireitos, bool modoImpressao){
    Caso caso = montarCaso(variaveisDecisao, restricoes, sentido, coeficientesFuncaoObjetivo,
        matrizCoeficientesLadoEsquerdo, operadores, ladosDireitos);
    caso.setModoImpressao(modoImpressao);

    ResultadoLP resultado;
    resultado.z = 0.0;
    resultado.iteracoesFase1 = 0;
    resultado.iteracoesFase2 = 0;
    resultado.status = executarFases(caso, resultado.iteracoesFase1, resultado.iteracoesFase2);

    if(resultado.status == OTIMA){
        resultado.z = extrairZ(caso);
        resultado.x = extrairX(caso.getTableau(), caso.getBaseInicial(), variaveisDecisao,
            caso.getRestricoes(), caso.getTotalColunasTableau());
    }
    resultado.casoFinal = std::move(caso);
    return resultado;
}
