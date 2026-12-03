#include "../headers/Canteiro.hpp"
#include "../../functions/headers/functions_main.hpp"
using namespace std;

void Canteiro::mostrarCanteiro() const
{
    cout << "Nome: " << nome << endl;
}


void Canteiro::mostrarListaCanteiros(const vector<Canteiro>& canteiros)
{
    for(int i = 0; i < canteiros.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        canteiros[i].mostrarCanteiro();
        cout << endl;
    }
}


void Canteiro::ordenarPorData(vector<Canteiro>& canteiros)
{
    for(int i = 1; i < canteiros.size(); i++)
    {
        for(int j = 0; j < canteiros.size() - i; j++)
        {
            if(funcPrincipal::valorData(canteiros[j].data) > funcPrincipal::valorData(canteiros[j+1].data))
            {
                swap(canteiros[j], canteiros[j+1]);
            }
        }
    }
}
