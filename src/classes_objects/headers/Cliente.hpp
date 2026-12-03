#ifndef CLIENTE_HPP
#define CLIENTE_HPP

#include "Venda.hpp"

class Cliente
{
    public:
        std::string nome;
        std::string contato;
        std::vector <Venda> vendas;
        double divida = 0;

        Cliente(std::string nm = "Nome", std::string cnt = "[**]*********", double dvd = 0.0) : nome(nm), contato(cnt), divida(dvd) {}

        void mostrarCliente() const;
        static void mostrarListaClientes(const std::vector<Cliente>&);
        static bool verificarVendas(const std::vector<Cliente>&);
};

#endif
