#include "../headers/Cliente.hpp"
using namespace std;

void Cliente::mostrarCliente() const
{
    cout << "Nome: " << nome << endl;
}


void Cliente::mostrarListaClientes(vector<Cliente>& clientes)
{       
    for(int i = 0; i < clientes.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        clientes[i].mostrarCliente();
    }
};


bool Cliente::verificarVendas(vector<Cliente>& clientes)
{
    if (clientes.empty())
    {
        registSell = false;
        registClient = false;
        return false;
    }

    for(const auto& cliente : clientes)
    {
        if(cliente.numVendas > 0)
        {
            registSell = true;
            return true;
        }
    }

    registSell = false;
    return false;
}