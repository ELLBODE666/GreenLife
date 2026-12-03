#include "../headers/functions_client.hpp"
#include "../headers/functions_main.hpp"
#include "../headers/functions_load.hpp"

using namespace std;
using namespace funcPrincipal;
using namespace funcArquivo;

namespace funcCliente
{
    static void lerContato(string& contato)
    {
        int novoDDD;
        int novoNumero;

        wcout << L"Digite o número do DDD de contato: ";
        lerNumero(novoDDD);

        while(novoDDD > 99 || novoDDD < 11)
        {
            wcout << endl
                  << L"DDD " << novoDDD << L" inválido!" << endl
                  << L"Digite o número do DDD de contato: ";
            lerNumero(novoDDD);
        }

        wcout << endl
              << L"Número de contato: ";
        lerNumero(novoNumero);

        converterContato(contato, novoDDD, novoNumero);
    }


    bool perguntarNovoCliente(vector<Cliente>& clientes)
    {
        cout << "Nenhum cliente registrado. Deseja registrar um novo cliente?" << endl;

        if(confirmar())
        {
            system("cls");
            registrarCliente(clientes);
            return !clientes.empty();
        }

        return false;
    }


    void mostrarClientesContatos(vector<Cliente>& clientes)
    {
        system("cls");

        if(clientes.empty() && !perguntarNovoCliente(clientes))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada();

        for(int i = 0; i < clientes.size(); i++)
        {
            cout << "[" << i+1 << "] - ";
            clientes[i].mostrarCliente();
            cout << "      Contato: " << clientes[i].contato << endl
                 << endl;
        }

        cout << barraSublinhada();
        pressionarEnter();

        system("cls");
    }


    void registrarCliente(vector<Cliente>& clientes)
    {
        Cliente novoCliente("","");

        system("cls");

        cout << barraSublinhada()
             << "Digite o nome do cliente (Ou digite '0' para cancelar): ";
        getline(cin >> ws, novoCliente.nome);

        if(novoCliente.nome == "0")
        {
            cancelando();
            return;
        }

        cout << endl
             << barraSublinhada();
        lerContato(novoCliente.contato);

        clientes.push_back(novoCliente);
        salvarListaClientes(clientes);

        system("cls");

        cout << barraSublinhada()
             << "Cliente " << novoCliente.nome << " registrado com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void editarRegistroCliente(vector<Cliente>& clientes)
    {
        int ind1, ind2;

        system("cls");

        if(clientes.empty() && !perguntarNovoCliente(clientes))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione um cliente para editar os dados:" << endl
             << barraSublinhada();

        Cliente::mostrarListaClientes(clientes);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind1);

        if(!validarIndice(ind1, clientes.size()))
        {
            return;
        }

        Cliente& cliente = clientes[ind1];

        system("cls");

        cout << barraSublinhada()
             << "Editando dados do cliente " << cliente.nome << endl
             << "Selecione um dado para ser alterado:" << endl
             << barraSublinhada()
             << "[1] - Nome: " << cliente.nome << endl
             << "[2] - Contato: " << cliente.contato << endl
             << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind2);

        system("cls");

        switch(ind2)
        {
            case 1:
                cout << "Editando o nome do cliente " << cliente.nome << endl
                     << endl
                     << "Insira um novo nome: ";
                getline(cin >> ws, cliente.nome);

                system("cls");

                cout << "Nome do cliente " << cliente.nome << " alterado com sucesso!" << endl
                     << endl;
            break;

            case 2:
                cout << "Editando o contato do cliente " << cliente.nome << endl
                     << endl;
                lerContato(cliente.contato);

                system("cls");

                cout << "Contato do cliente " << cliente.nome << " alterado com sucesso!" << endl
                     << endl;
            break;

            case 0:
                retornando();
            return;

            default:
                opcaoInvalida();
            return;
        }

        salvarListaClientes(clientes);
        pressionarEnter();

        system("cls");
    }


    void excluirCliente(vector<Cliente>& clientes)
    {
        int ind1;

        system("cls");

        if(clientes.empty())
        {
            avisarSemRegistro("clientes");
            return;
        }

        cout << barraSublinhada();
        wcout << L"Selecione um cliente para exclusão:" << endl;
        cout << barraSublinhada();

        Cliente::mostrarListaClientes(clientes);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind1);

        if(!validarIndice(ind1, clientes.size()))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada();
        wcout << L"Tem certeza que deseja excluir o cliente "; cout << clientes[ind1].nome << " e todos seus registros de vendas?" << endl;

        if(!confirmar())
        {
            return;
        }

        system("cls");

        cout << "Registros do cliente " << clientes[ind1].nome; wcout << L" excluídos com sucesso!" << endl
             << endl;

        clientes.erase(clientes.begin() + ind1);
        salvarListaClientes(clientes);
        salvarVendas(clientes);

        pressionarEnter();

        system("cls");
    }
}
