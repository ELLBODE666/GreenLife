#include "../headers/Venda.hpp"
#include "../../functions/headers/functions_main.hpp"
using namespace std;

void Venda::aplicarDesconto()
{
    while(true)
    {
        cout << "Insira o desconto dado na venda: R$";
        funcPrincipal::lerNumero(desconto);

        if(desconto >= 0 && desconto <= valorGeral)
        {
            break;
        }

        wcout << L"O valor do desconto não pode ser maior que o valor total da venda!" << endl
              << endl;
    }

    valorGeral -= desconto;
}


void Venda::mostrarPlantas() const
{
    for(int i = 0; i < plantasVendidas.size(); i++)
    {
        cout << plantasVendidas[i].nome;

        if(i < plantasVendidas.size() - 1)
        {
            cout << ", ";
        }
    }
}


void Venda::mostrarListaVendas(const vector<Venda>& vendas)
{
    for(int i = 0; i < vendas.size(); i++)
    {
        cout << "[" << i+1 << "] - " << vendas[i].data << endl
             << "Plantas: ";
        vendas[i].mostrarPlantas();
        cout << endl
             << endl;
    }
}


void Venda::ordenarPorData(vector<Venda>& vendas)
{
    for(int i = 1; i < vendas.size(); i++)
    {
        for(int j = 0; j < vendas.size() - i; j++)
        {
            if(funcPrincipal::valorData(vendas[j].data) > funcPrincipal::valorData(vendas[j+1].data))
            {
                swap(vendas[j], vendas[j+1]);
            }
        }
    }
}
