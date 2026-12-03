#include "../headers/functions_sell.hpp"
#include "../headers/functions_main.hpp"
#include "../headers/functions_load.hpp"
#include "../headers/functions_client.hpp"

using namespace std;
using namespace funcPrincipal;
using namespace funcCliente;
using namespace funcArquivo;

namespace funcVenda
{
    static bool existemVendas(vector<Cliente>& clientes)
    {
        system("cls");

        if(clientes.empty())
        {
            if(perguntarNovoCliente(clientes))
            {
                registrarVenda(clientes);
            }

            return false;
        }
        else if(!Cliente::verificarVendas(clientes))
        {
            cout << "Nenhum registro de vendas encontrado. Deseja registrar uma nova venda?" << endl;

            if(confirmar())
            {
                registrarVenda(clientes);
            }

            return false;
        }

        return true;
    }


    static bool escolherVenda(vector<Cliente>& clientes, int& ind1, int& ind2, const wstring& acao)
    {
        cout << barraSublinhada();
        wcout << L"Selecione um cliente para " << acao << endl;
        cout << barraSublinhada();

        Cliente::mostrarListaClientes(clientes);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind1);

        if(!validarIndice(ind1, clientes.size()))
        {
            return false;
        }
        else if(clientes[ind1].vendas.empty())
        {
            system("cls");

            wcout << L"O cliente selecionado não tem registro de vendas." << endl;
            retornando();
            return false;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione uma das vendas de " << clientes[ind1].nome; wcout << L" para " << acao << endl;
        cout << barraSublinhada();

        Venda::mostrarListaVendas(clientes[ind1].vendas);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind2);

        if(!validarIndice(ind2, clientes[ind1].vendas.size()))
        {
            return false;
        }

        system("cls");

        return true;
    }


    static void lerVenda(Venda& venda)
    {
        int ind;
        int tiposDePlantas;

        venda.plantasVendidas.clear();
        venda.valorGeral = 0;
        venda.desconto = 0;

        cout << barraSublinhada()
             << "Insira a quantidade de tipos de plantas vendidas: ";
        lerNumero(tiposDePlantas);

        while(tiposDePlantas > 10 || tiposDePlantas <= 0)
        {
            cout << endl
                 << "Valor incorreto! (Min: 1, Max: 10)" << endl
                 << "Insira a quantidade de tipos de plantas vendidas: ";
            lerNumero(tiposDePlantas);
        }

        venda.plantasVendidas.resize(tiposDePlantas);

        system("cls");

        for(int i = 0; i < tiposDePlantas; i++)
        {
            PlantaVendida& planta = venda.plantasVendidas[i];

            cout << barraSublinhada();
            wcout << L"Registrando planta número " << i+1 << endl
                  << endl
                  << L"Digite o nome do tipo da planta: ";
            getline(cin >> ws, planta.nome);

            do
            {
                cout << endl
                     << "Selecione o tipo de pote ou saco usado na planta:" << endl
                     << "[1] - Pote" << endl
                     << "[2] - Saco" << endl;
                wcout << L"[3] - Torrão" << endl
                      << endl
                      << L"Selecione uma opção: ";
                lerNumero(ind);

                if(ind == 1)
                {
                    cout << endl
                         << barraSublinhada()
                         << "Insira o tamanho do pote usado: ";
                    getline(cin >> ws, planta.poteUsado);
                    planta.poteUsado = "Pote " + planta.poteUsado;
                }
                else if(ind == 2)
                {
                    planta.poteUsado = "Saco";
                }
                else if(ind == 3)
                {
                    planta.poteUsado = "Torrao";
                }
                else
                {
                    wcout << endl
                          << L"Opção inválida!" << endl;
                }
            }
            while(ind < 1 || ind > 3);

            cout << endl
                 << barraSublinhada()
                 << "Insira a quantidade de plantas vendidas: ";
            lerNumero(planta.quantidade);

            cout << endl
                 << barraSublinhada();
            wcout << L"Insira o valor por cada planta" << endl
                  << L"Use um '.'(ponto) ao invés de ','(Vírgula): R$";
            lerNumero(planta.valor);
            cout << endl;

            venda.valorGeral += planta.valor * planta.quantidade;
        }

        do
        {
            cout << barraSublinhada()
                 << "Valor geral da venda: R$" << venda.valorGeral << endl
                 << "Deseja aplicar algum desconto?" << endl
                 << "[1] - Sim" << endl;
            wcout << L"[2] - Não" << endl
                  << endl
                  << L"Selecione uma opção: ";
            lerNumero(ind);

            if(ind != 1 && ind != 2)
            {
                system("cls");

                wcout << L"Opção inválida!" << endl;
            }
        }
        while(ind != 1 && ind != 2);

        if(ind == 1)
        {
            cout << endl;
            venda.aplicarDesconto();

            cout << endl
                 << "Desconto de R$" << venda.desconto << " aplicado com sucesso!" << endl
                 << "Novo valor geral: R$" << venda.valorGeral << endl;
        }

        cout << endl
             << barraSublinhada()
             << "Insira o valor pago na venda: R$";
        lerNumero(venda.valorPago);

        venda.saldoDevedor = venda.valorGeral - venda.valorPago;

        cout << endl
             << barraSublinhada();
        wcout << L"Digite alguma observação nessa venda (Desconto dado, quadro retirado, etc...): " << endl
              << "  ";
        getline(cin >> ws, venda.observacao);
    }


    void mostrarVendas(vector<Cliente>& clientes)
    {
        int ind1, ind2;

        if(!existemVendas(clientes) || !escolherVenda(clientes, ind1, ind2, L"visualização"))
        {
            return;
        }

        const Cliente& cliente = clientes[ind1];
        const Venda& venda = cliente.vendas[ind2];

        cout << barraSublinhada()
             << "Cliente: " << cliente.nome << endl
             << "Data da venda: " << venda.data << endl
             << "Plantas vendidas: ";
        venda.mostrarPlantas();
        cout << endl
             << endl
             << barraSublinhada();

        for(int i = 0; i < venda.plantasVendidas.size(); i++)
        {
            cout << "[" << i+1 << "] - " << venda.plantasVendidas[i].nome << endl
                 << "Pote usado: " << venda.plantasVendidas[i].poteUsado << endl
                 << "Quantidade vendida: " << venda.plantasVendidas[i].quantidade << endl
                 << "Valor por unidade: R$" << venda.plantasVendidas[i].valor << endl
                 << endl;
        }

        cout << barraSublinhada()
             << "Valor total da venda: R$" << venda.valorGeral << endl
             << "Valor pago: R$" << venda.valorPago << endl
             << "Saldo devedor desta venda: R$" << venda.saldoDevedor << endl;
        wcout << L"Dívida total do cliente: R$" << cliente.divida << endl
              << L"Observação: "; cout << venda.observacao << endl
              << barraSublinhada();
        pressionarEnter();

        system("cls");
    }


    void editarRegistroVenda(vector<Cliente>& clientes)
    {
        int ind1, ind2, ind3;

        if(!existemVendas(clientes) || !escolherVenda(clientes, ind1, ind2, L"edição"))
        {
            return;
        }

        Cliente& cliente = clientes[ind1];
        Venda& venda = cliente.vendas[ind2];

        cout << barraSublinhada()
             << "Editando venda -> Data: " << venda.data << endl
             << "Feita para " << cliente.nome << endl
             << barraSublinhada()
             << "[1] - Data da venda: " << venda.data << endl
             << "[2] - Plantas vendidas: ";
        venda.mostrarPlantas();
        cout << endl
             << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind3);

        system("cls");

        switch(ind3)
        {
            case 1:
                cout << "Editando a data '" << venda.data << "' da venda feita para " << cliente.nome << endl
                     << endl
                     << "Insira uma nova data" << endl
                     << endl;
                lerData(venda.data);

                system("cls");

                cout << barraSublinhada();
                wcout << L"Edição concluída com sucesso!" << endl
                      << endl;
            break;

            case 2:
                cliente.divida -= venda.saldoDevedor;
                lerVenda(venda);
                cliente.divida += venda.saldoDevedor;

                system("cls");

                wcout << L"Edição da venda de "; cout << cliente.nome << " feita com sucesso!" << endl
                      << endl;
            break;

            case 0:
                retornando();
            return;

            default:
                opcaoInvalida();
            return;
        }

        Venda::ordenarPorData(cliente.vendas);
        salvarListaClientes(clientes);
        salvarVendas(clientes);
        pressionarEnter();

        system("cls");
    }


    void registrarVenda(vector<Cliente>& clientes)
    {
        int ind;
        Venda novaVenda;

        system("cls");

        if(clientes.empty())
        {
            registrarCliente(clientes);

            if(clientes.empty())
            {
                return;
            }
        }

        cout << barraSublinhada()
             << "Selecione um cliente para registrar a venda:" << endl
             << barraSublinhada();

        Cliente::mostrarListaClientes(clientes);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind);

        if(!validarIndice(ind, clientes.size()))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Registrando venda para " << clientes[ind].nome << endl
             << endl
             << "Insira a data da venda" << endl
             << endl;
        lerData(novaVenda.data);
        cout << endl;

        lerVenda(novaVenda);

        clientes[ind].divida += novaVenda.saldoDevedor;
        clientes[ind].vendas.push_back(novaVenda);
        Venda::ordenarPorData(clientes[ind].vendas);

        salvarListaClientes(clientes);
        salvarVendas(clientes);

        system("cls");

        cout << "Venda para o cliente " << clientes[ind].nome << " registrada com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void excluirVenda(vector<Cliente>& clientes)
    {
        int ind1, ind2;

        if(!existemVendas(clientes) || !escolherVenda(clientes, ind1, ind2, L"exclusão"))
        {
            return;
        }

        Cliente& cliente = clientes[ind1];
        Venda& venda = cliente.vendas[ind2];

        cout << barraSublinhada()
             << "Tem certeza que deseja excluir os registros da venda de: ";
        venda.mostrarPlantas();
        cout << endl
             << "Feitas para o cliente " << cliente.nome << " no dia " << venda.data << "?" << endl;

        if(!confirmar())
        {
            return;
        }

        system("cls");

        cout << "Venda feita para o cliente " << cliente.nome << " no dia " << venda.data << endl;
        wcout << L"Excluída com sucesso!" << endl
              << endl;

        if(venda.saldoDevedor > 0)
        {
            cliente.divida -= venda.saldoDevedor;
        }

        cliente.vendas.erase(cliente.vendas.begin() + ind2);

        salvarListaClientes(clientes);
        salvarVendas(clientes);
        pressionarEnter();

        system("cls");
    }
}
