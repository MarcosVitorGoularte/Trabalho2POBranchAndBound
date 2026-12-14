#include "caso.hpp"
#include "leitorCaso.hpp"
#include <cstring>
#include <iostream>
#include <vector>
#include "branchAndBound.hpp"

using namespace std;

int main(int argc, char** argv){
    bool modoImpressao = false;
    for(int i = 1; i < argc; ++i){
        if(strcmp(argv[i], "-t") == 0){
            modoImpressao = true;
        }
    }

    Caso caso;
    if(!LeitorCaso::lerCaso(cin, caso)){
        return 1;
    }
    vector<bool> ehInteira;
    if(!LeitorCaso::lerVariaveisInteiras(cin, caso.getVariaveisDecisao(), ehInteira)){
        cerr << "Linha INT invalida\n";
        return 1;
    }

    ResultadoPLI resultado = BranchAndBound::resolver(caso, ehInteira, modoImpressao);
    if(resultado.status == LIMITE_ITERACOES || resultado.status == FALHA_NUMERICA){
        cerr << "Falha no Simplex em um no da arvore\n";
        return 1;
    }

    if(modoImpressao){
        cout << '\n';
    }
    BranchAndBound::imprimirResultado(resultado, ehInteira);
    return 0;
}
