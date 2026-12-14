#ifndef LEITORCASO_HPP
#define LEITORCASO_HPP
#include "caso.hpp"
#include <string>
#include <vector>

class LeitorCaso
{
private:
public:
    LeitorCaso() = delete;
    static bool interpretaSentido(const std::string& lerSentido, Sentido& sentido);
    static bool interpretaOperador(const std::string& lerOperador, Operador& operador);
    static bool lerVariaveisInteiras(std::istream& in, int variaveisDecisao, std::vector<bool>& ehInteira);
    static bool lerCaso(std::istream& in, Caso& caso);
};

#endif