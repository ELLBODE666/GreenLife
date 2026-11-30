#include "../headers/Planta.hpp"
using namespace std;

void Planta::mostrarQuadro() const
{
    cout << "Nome: " << nome << endl;
}


void Planta::mostrarListaQuadros(vector<Planta>& plantas)
{
    for(int i = 0; i < plantas.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        plantas[i].mostrarQuadro();
    }
}