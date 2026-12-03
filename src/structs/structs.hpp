#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include <string>

struct Data{int dia; int mes; int ano;};
struct Adubo{std::string tipoDeAdubo; std::string dataDeAdubagem;};
struct PlantaVendida{std::string nome; std::string poteUsado; int quantidade; double valor;};

#endif