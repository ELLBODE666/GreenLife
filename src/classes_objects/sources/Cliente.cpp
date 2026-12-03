#include "../headers/Cliente.hpp"
using namespace std;

void Cliente::mostrarCliente() const
{
    cout << "Nome: " << nome << endl;
}


void Cliente::mostrarListaClientes(const vector<Cliente>& clientes)
{
    for(int i = 0; i < clientes.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        clientes[i].mostrarCliente();
        cout << endl;
    }
}


bool Cliente::verificarVendas(const vector<Cliente>& clientes)
{
    for(const auto& cliente : clientes)
    {
        if(!cliente.vendas.empty())
        {
            return true;
        }
    }

    return false;
}
