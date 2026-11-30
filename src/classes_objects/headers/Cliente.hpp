#ifndef CLIENTE.HPP
#define CLIENTE.HPP

#include "Venda.hpp"

class Cliente
{
    public:
        std::string nome;
        std::string contato;
        std::vector <Venda> vendas;
        double divida = 0;
        int numVendas = 0;  

    Cliente(std::string nm = "Nome", std::string cnt = "[**]*********", double dvd = 0.0, int nv = 0) : nome(nm), contato(cnt), divida(dvd), numVendas(nv) {}

    void mostrarCliente() const;

    static void mostrarListaClientes(std::vector<Cliente>&);
    
    static bool verificarVendas(std::vector<Cliente>&);
};

#endif