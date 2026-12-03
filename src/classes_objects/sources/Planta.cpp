#include "../headers/Planta.hpp"
#include "../../functions/headers/functions_main.hpp"
using namespace std;

void Planta::mostrarQuadro() const
{
    cout << "Nome: " << nome << endl;
}


void Planta::mostrarListaQuadros(const vector<Planta>& plantas)
{
    for(int i = 0; i < plantas.size(); i++)
    {
        cout << "[" << i+1 << "] - ";
        plantas[i].mostrarQuadro();
        cout << endl;
    }
}


void Planta::ordenarPorData(vector<Planta>& plantas)
{
    for(int i = 1; i < plantas.size(); i++)
    {
        for(int j = 0; j < plantas.size() - i; j++)
        {
            if(funcPrincipal::valorData(plantas[j].data) > funcPrincipal::valorData(plantas[j+1].data))
            {
                swap(plantas[j], plantas[j+1]);
            }
        }
    }
}
