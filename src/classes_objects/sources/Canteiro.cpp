#include "../headers/Canteiro.hpp"
using namespace std;

void Canteiro::mostrarCanteiro() const
{
    cout << "Nome: " << nome << endl;
}


void Canteiro::mostrarListaCanteiros(vector<Canteiro>& canteiros)
{
    for(int i = 0; i < canteiros.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        canteiros[i].mostrarCanteiro();
        cout << endl;
    }
}