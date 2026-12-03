#include <locale>

#include "functions/headers/functions_main.hpp"
#include "functions/headers/functions_load.hpp"
#include "functions/headers/functions_plant.hpp"
#include "functions/headers/functions_flowerbed.hpp"
#include "functions/headers/functions_client.hpp"
#include "functions/headers/functions_sell.hpp"

using namespace std;

void menuQuadros(vector<Planta>& plantas)
{
    int ind;

    system("cls");

    do
    {
        wcout << "__________________________________________________________Menu__________________________________________________________" << endl
              << endl
              << "                                       [1] - Mostrar quadros de plantas registrados                                      " << endl
              << "                                       [2] - Editar status de um quadro                                                  " << endl
              << "                                       [3] - Registrar uma nova adubagem de um quadro                                    " << endl
              << "                                       [4] - Registrar novos quadros de plantas                                          " << endl
              << "                                       [5] - Excluir um quadro de plantas                                                " << endl
              << "                                       [0] - Retornar para Menu principal                                                " << endl
              << endl
              << L"Escolha uma opção: ";

        funcPrincipal::lerNumero(ind);

        switch(ind)
        {
            case 1:
                funcQuadro::mostrarQuadro(plantas);
            break;

            case 2:
                funcQuadro::editarQuadro(plantas);
            break;

            case 3:
                funcQuadro::registrarAdubagem(plantas);
            break;

            case 4:
                funcQuadro::registrarQuadro(plantas);
            break;

            case 5:
                funcQuadro::excluirQuadro(plantas);
            break;

            case 0:
                system("cls");
            break;

            default:
                funcPrincipal::opcaoInvalida();
            break;
        }
    }
    while(ind != 0);
}


void menuClientes(vector<Cliente>& clientes)
{
    int ind;

    system("cls");

    do
    {
        wcout << "__________________________________________________________Menu__________________________________________________________" << endl
              << endl
              << "                                          [1] - Mostrar lista de clientes                                                     " << endl
              << "                                          [2] - Editar dados de algum cliente                                                 " << endl
              << "                                          [3] - Registrar novo cliente                                                        " << endl
              << "                                          [4] - Excluir um cliente                                                            " << endl
              << "                                          [0] - Retornar para Menu principal                                                  " << endl
              << endl
              << L"Escolha uma opção: ";

        funcPrincipal::lerNumero(ind);

        switch(ind)
        {
            case 1:
                funcCliente::mostrarClientesContatos(clientes);
            break;

            case 2:
                funcCliente::editarRegistroCliente(clientes);
            break;

            case 3:
                funcCliente::registrarCliente(clientes);
            break;

            case 4:
                funcCliente::excluirCliente(clientes);
            break;

            case 0:
                system("cls");
            break;

            default:
                funcPrincipal::opcaoInvalida();
            break;
        }
    }
    while(ind != 0);
}


void menuVendas(vector<Cliente>& clientes)
{
    int ind;

    system("cls");

    do
    {
        wcout << "__________________________________________________________Menu__________________________________________________________" << endl
              << endl
              << "                                       [1] - Mostrar registros de vendas                                                  " << endl
              << "                                       [2] - Editar algum registro de vendas                                             " << endl
              << "                                       [3] - Registrar uma nova venda                                                    " << endl
              << "                                       [4] - Excluir um registro de vendas                                               " << endl
              << "                                       [0] - Retornar para Menu principal                                                " << endl
              << endl
              << L"Escolha uma opção: ";

        funcPrincipal::lerNumero(ind);

        switch(ind)
        {
            case 1:
                funcVenda::mostrarVendas(clientes);
            break;

            case 2:
                funcVenda::editarRegistroVenda(clientes);
            break;

            case 3:
                funcVenda::registrarVenda(clientes);
            break;

            case 4:
                funcVenda::excluirVenda(clientes);
            break;

            case 0:
                system("cls");
            break;

            default:
                funcPrincipal::opcaoInvalida();
            break;
        }
    }
    while(ind != 0);
}


void menuCanteiros(vector<Viveiro>& viveiros)
{
    int ind;

    system("cls");

    do
    {
        wcout << "__________________________________________________________Menu__________________________________________________________" << endl
              << endl
              << "                                       [1] - Ver lista de viveiros                                                        " << endl
              << "                                       [2] - Mostrar registros de canteiros                                               " << endl
              << "                                       [3] - Editar viveiros ou canteiros                                                " << endl
              << "                                       [4] - Registrar um novo canteiro                                                   " << endl
              << "                                       [5] - Registrar adubagem a um canteiro                                             " << endl
              << "                                       [6] - Excluir um canteiro                                                          " << endl
              << "                                       [7] - Excluir um viveiro                                                           " << endl
              << "                                       [0] - Retornar para Menu principal                                                 " << endl
              << endl
              << L"Escolha uma opção: ";

        funcPrincipal::lerNumero(ind);

        switch(ind)
        {
            case 1:
                funcCanteiro::mostrarViveiros(viveiros);
            break;

            case 2:
                funcCanteiro::mostrarCanteiros(viveiros);
            break;

            case 3:
                funcCanteiro::editarCanteiro(viveiros);
            break;

            case 4:
                funcCanteiro::registrarCanteiro(viveiros);
            break;

            case 5:
                funcCanteiro::registrarAdubagem(viveiros);
            break;

            case 6:
                funcCanteiro::excluirCanteiro(viveiros);
            break;

            case 7:
                funcCanteiro::excluirViveiro(viveiros);
            break;

            case 0:
                system("cls");
            break;

            default:
                funcPrincipal::opcaoInvalida();
            break;
        }
    }
    while(ind != 0);
}


int main()
{
    vector<Planta> plantas;
    vector<Viveiro> viveiros;
    vector<Cliente> clientes;

    int ind;

    setlocale(LC_ALL, "");

    funcArquivo::carregarQuadro(plantas);
    funcArquivo::carregarViveiros(viveiros);
    funcArquivo::carregarListaClientes(clientes);
    funcArquivo::carregarVendas(clientes);

    do
    {
        system("cls");

        wcout << "====================================================== Green Life ======================================================" << endl
              << "__________________________________________________________Menu__________________________________________________________" << endl
              << endl
              << "                                       [1] - Registros de quadros                                                        " << endl
              << "                                       [2] - Registro de clientes                                                        " << endl
              << "                                       [3] - Registro de vendas                                                          " << endl
              << "                                       [4] - Registro de canteiros                                                       " << endl
              << "                                       [0] - Sair...                                                                     " << endl
              << L"Escolha uma opção: ";

        funcPrincipal::lerNumero(ind);

        switch(ind)
        {
            case 1:
                menuQuadros(plantas);
            break;

            case 2:
                menuClientes(clientes);
            break;

            case 3:
                menuVendas(clientes);
            break;

            case 4:
                menuCanteiros(viveiros);
            break;

            case 0:
                cout << endl
                     << "Saindo..." << endl;
            break;

            default:
                funcPrincipal::opcaoInvalida();
            break;
        }
    }
    while(ind != 0);

    system("pause");
    return 0;
}
