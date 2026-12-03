#include "../headers/Viveiro.hpp"
using namespace std;

void Viveiro::mostrarViveiro() const
{
    cout << "Nome: " << nome;
}


void Viveiro::mostrarListaViveiros(const vector<Viveiro>& viveiros)
{
    for(int i = 0; i < viveiros.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        viveiros[i].mostrarViveiro();
        cout << endl;

        if(viveiros[i].canteiros.empty())
        {
            cout << "      Viveiro sem registro de canteiros" << endl;
        }
        else
        {
            for(const auto& canteiro : viveiros[i].canteiros)
            {
                cout << "      " << canteiro.nome << endl;
            }
        }

        cout << endl;
    }
}


bool Viveiro::checarCanteiros(const vector<Viveiro>& viveiros)
{
    for(const auto& viveiro : viveiros)
    {
        if(!viveiro.canteiros.empty())
        {
            return true;
        }
    }

    return false;
}
