#include "../headers/Venda.hpp"
using namespace std;

double Venda::aplicarDesconto()
{
    this->desconto = 0;

    while(true)
    {
        cout << "Insira o desconto dado na venda: R$";
        cin >> this->desconto;

        if(this->desconto >= 0 && this->desconto <= this->valorGeral)
        {
            break;
        }

        wcout << L"O valor do desconto não pode ser maior que o valor total da venda!" << endl
              << endl;
        
    }

    this->valorGeral -= this->desconto;
    return valorGeral;
}

void Venda::excluirVenda(vector<Venda>& vendas, int op)
{
    vendas.erase(vendas.begin() + op);
}