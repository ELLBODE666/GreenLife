#ifndef FUNCTIONS_MAIN_HPP
#define FUNCTIONS_MAIN_HPP

#include <iostream>
#include <string>
#include <vector>

#include "../../structs/structs.hpp"

namespace funcPrincipal
{
    std::string barraSublinhada();

    void pressionarEnter();

    void converterData(std::string&, Data);

    void converterContato(std::string&, int, int);

    int valorData(const std::string&);

    bool validarData(Data);

    void lerNumero(int&);

    void lerNumero(double&);

    void lerData(std::string&);

    void lerDataAdubagem(std::string&, const std::string&);

    void lerAdubagem(Adubo&, const std::string&);

    bool editarDataPlantio(std::string&, std::vector<Adubo>&);

    void mostrarListaAdubagens(const std::vector<Adubo>&);

    bool validarIndice(int&, int);

    bool confirmar();

    void opcaoInvalida();

    void retornando();

    void cancelando();

    void avisarSemRegistro(const std::string&);
}

#endif
