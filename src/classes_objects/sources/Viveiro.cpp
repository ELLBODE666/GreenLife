#include "../headers/Viveiro.hpp"
using namespace std;

void Viveiro::mostrarViveiro() const
{
    cout << "Nome: " << nome;
};


void Viveiro::mostrarListaViveiros(const vector<Viveiro>& viveiros)
{
    for(int i = 0; i < viveiros.size(); i++)
    {
        cout << i+1 << "- ";
        viveiros[i].mostrarViveiro();
        cout << endl;
        
        if(viveiros[i].canteiros.empty())
        {
            cout << "      Viveiro sem registro de canteiros" << endl
                 << endl;
        }
        else
        {
            for(int j = 0; j < viveiros[i].canteiros.size(); j++)
            {
                cout << "      " << viveiros[i].canteiros[j].nome << endl;
            }
            cout << endl;
        }

        cout << endl;
    }
};


bool Viveiro::checarViveiros(const vector<Viveiro>* viveiros)
{
    return !viveiros->empty();
};


bool Viveiro::checarCanteiros(const vector<Viveiro>* viveiros)
{
    for(const auto& viveiro : *viveiros)
    {
        if(!viveiro.canteiros.empty())
        {
            return true;
        }
    }
    return false;
};