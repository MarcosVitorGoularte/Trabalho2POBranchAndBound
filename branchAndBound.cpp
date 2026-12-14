#include "branchAndBound.hpp"
#include <vector>
#include <cmath>
#include "simplex.hpp"
#include <limits>
#include <iostream>
#include <string>

void BranchAndBound::montarRestricoesDoNo(const No& no, int variaveisDecisao, int restricoes, 
        std::vector<double>& matriz, std::vector<Operador>& operadores, 
        std::vector<double>& ladosDireitos)
{
    matriz.resize(restricoes * variaveisDecisao);
    operadores.resize(restricoes);
    ladosDireitos.resize(restricoes);

    for(const Ramificacao& ramificacao : no.ramificacoes){
        int inicioLinha = int(matriz.size());
        matriz.resize(inicioLinha + variaveisDecisao, 0.0);
        matriz[inicioLinha + ramificacao.variavel] = 1.0;
        operadores.push_back(ramificacao.operador);
        ladosDireitos.push_back(ramificacao.valor);
    }

}
int BranchAndBound::primeiraFracionaria(const std::vector<double>&x, const std::vector<bool>& ehInteira){
    for(int j=0; j < int(x.size()); ++j){
        if(ehInteira[j] && std::fabs(x[j] - std::round(x[j])) > EPS_INTEIRO ){
            return j;
        }
    }
    return -1;
}

void BranchAndBound::ramificar(const No& no, int variavel, double valor, std::vector<No>& pilha){
    double piso = std::floor(valor);

    No filhoMaior = no;
    filhoMaior.ramificacoes.push_back({variavel, MAIOR_IGUAL, piso + 1});
    pilha.push_back(filhoMaior);

    No filhoMenor = no;
    filhoMenor.ramificacoes.push_back({variavel, MENOR_IGUAL, piso});
    pilha.push_back(filhoMenor);
}

void BranchAndBound::imprimirNo(int numero, const No& no, const ResultadoLP& relaxacao, const std::string& decisao){
    std::cout << "[P" << numero << "] prof=" << no.ramificacoes.size() << " | ";
    if(no.ramificacoes.empty()){
        std::cout << "raiz | ";
    }
    else{
        const Ramificacao& ultima = no.ramificacoes.back();
        std::cout << "x" << ultima.variavel + 1 << (ultima.operador == MENOR_IGUAL ? " <= " : " >= ")
        << Caso::formatarNumerosImpressao(ultima.valor, 0) << " | ";
    }

    if(relaxacao.status == OTIMA){
        std::cout << "Z=" << Caso::formatarNumerosImpressao(relaxacao.z, 6) << " X=(";
        for(int j = 0; j < int(relaxacao.x.size()); ++j){
            if(j > 0){
                std::cout << ", ";
            }
            std::cout << Caso::formatarNumerosImpressao(relaxacao.x[j], 6);
        }
        std::cout << ") | ";
    }
    std::cout << decisao << '\n';
}

ResultadoPLI BranchAndBound::resolver(const Caso& caso, const std::vector<bool>& ehInteira, bool modoImpressao){
    int variaveisDecisao = caso.getVariaveisDecisao();
    int restricoes = caso.getRestricoes();
    std::vector<double> matriz = caso.getMatrizCoeficientesLadoEsquerdo();
    std::vector<Operador> operadores = caso.getOperadores();
    std::vector<double> ladosDireitos = caso.getLadosDireitos();

    ResultadoPLI resultado;
    resultado.status = INVIAVEL;
    resultado.z = 0.0;
    resultado.nos = 0;
    resultado.incumbentes = 0;
    resultado.limiteAtingido = false;

    double zIncumbente = -std::numeric_limits<double>::infinity();
    std::vector<No> pilha;
    pilha.push_back(No());

    while(!pilha.empty()){
        if(resultado.nos >= LIMITE_NOS){
            resultado.limiteAtingido = true;
            return resultado;
        }
        No no = pilha.back();
        pilha.pop_back();
        ++resultado.nos;

        montarRestricoesDoNo(no, variaveisDecisao, restricoes, matriz, operadores, ladosDireitos);
        ResultadoLP relaxacao = Simplex::resolverProgramacaoLinear(variaveisDecisao, int(operadores.size()), caso.getSentido(), caso.getCoeficientesFuncaoObjetivo(), matriz, operadores, ladosDireitos);

        if(relaxacao.status == INVIAVEL){
            if(modoImpressao){
                imprimirNo(resultado.nos, no, relaxacao, "INVIAVEL -> poda por inviabilidade");
            }
            continue;
        }
        if(relaxacao.status != OTIMA){
            if(modoImpressao){
                imprimirNo(resultado.nos, no, relaxacao,
                    relaxacao.status == ILIMITADA ? "ILIMITADA -> encerra a busca" : "falha no Simplex -> encerra a busca");
            }
            resultado.status = relaxacao.status;
            return resultado;
        }

        double zInterno = relaxacao.z;
        if(caso.getSentido() == MINIMIZAR){
            zInterno = -zInterno;
        }
        if(zInterno <= zIncumbente + EPS_PODA){
            if(modoImpressao){
                imprimirNo(resultado.nos, no, relaxacao,
                    "poda por limitante (incumbente " + Caso::formatarNumerosImpressao(resultado.z, 6) + ")");
            }
            continue;
        }

        int variavel = primeiraFracionaria(relaxacao.x, ehInteira);
        if(variavel == -1){
            zIncumbente = zInterno;
            resultado.status = OTIMA;
            resultado.z = relaxacao.z;
            resultado.x = relaxacao.x;
            ++resultado.incumbentes;
            if(modoImpressao){
                imprimirNo(resultado.nos, no, relaxacao,
                    "INTEIRA -> novo incumbente " + Caso::formatarNumerosImpressao(resultado.z, 6));
            }
            continue;
        }

        if(modoImpressao){
            imprimirNo(resultado.nos, no, relaxacao, "fracionaria: ramifica em x" + std::to_string(variavel + 1)
                + "=" + Caso::formatarNumerosImpressao(relaxacao.x[variavel], 6));
        }
        ramificar(no, variavel, relaxacao.x[variavel], pilha);
    }
    return resultado;
}

void BranchAndBound::imprimirResultado(const ResultadoPLI& resultado, const std::vector<bool>& ehInteira){
    if(resultado.limiteAtingido){
        std::cout << "STATUS: LIMITE\n";
    }
    else if(resultado.status == OTIMA){
        std::cout << "STATUS: OTIMA\n";
    }
    else if(resultado.status == ILIMITADA){
        std::cout << "STATUS: ILIMITADA\n";
    }
    else{
        std::cout << "STATUS: INVIAVEL\n";
    }

    if(resultado.incumbentes > 0){
        std::cout << "Z: " << Caso::formatarNumerosImpressao(resultado.z, 6) << '\n';
        std::cout << "X:";
        for(int j = 0; j < int(resultado.x.size()); ++j){
            double valor = resultado.x[j];
            if(ehInteira[j]){
                valor = std::round(valor);
            }
            std::cout << ' ' << Caso::formatarNumerosImpressao(valor, 6);
        }
        std::cout << '\n';
    }

    std::cout << "NOS: " << resultado.nos << '\n';
    if(resultado.limiteAtingido || resultado.status == OTIMA){
        std::cout << "INCUMBENTES: " << resultado.incumbentes << '\n';
    }
}