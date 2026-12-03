#include "../headers/functions_flowerbed.hpp"
#include "../headers/functions_main.hpp"
#include "../headers/functions_load.hpp"

using namespace std;
using namespace funcPrincipal;
using namespace funcArquivo;

namespace funcCanteiro
{
    static bool existemCanteiros(const vector<Viveiro>& viveiros)
    {
        if(viveiros.empty())
        {
            avisarSemRegistro("viveiros ou canteiros");
            return false;
        }
        else if(!Viveiro::checarCanteiros(viveiros))
        {
            avisarSemRegistro("canteiros");
            return false;
        }

        return true;
    }


    static bool escolherCanteiro(vector<Viveiro>& viveiros, int& ind1, int& ind2, const wstring& acao)
    {
        cout << barraSublinhada();
        wcout << L"Selecione um viveiro para " << acao << endl;
        cout << barraSublinhada();

        Viveiro::mostrarListaViveiros(viveiros);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind1);

        if(!validarIndice(ind1, viveiros.size()))
        {
            return false;
        }
        else if(viveiros[ind1].canteiros.empty())
        {
            system("cls");

            wcout << L"O viveiro selecionado não tem registro de canteiros." << endl;
            retornando();
            return false;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione um canteiro de " << viveiros[ind1].nome; wcout << L" para " << acao << endl;
        cout << barraSublinhada();

        Canteiro::mostrarListaCanteiros(viveiros[ind1].canteiros);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind2);

        if(!validarIndice(ind2, viveiros[ind1].canteiros.size()))
        {
            return false;
        }

        system("cls");

        return true;
    }


    static bool lerCanteiro(Canteiro& canteiro)
    {
        cout << barraSublinhada()
             << "Digite um nome para o canteiro: ";
        getline(cin >> ws, canteiro.nome);

        cout << endl
             << barraSublinhada()
             << "Digite o tipo de muda plantada no " << canteiro.nome << ": ";
        getline(cin >> ws, canteiro.tipo);

        cout << endl
             << barraSublinhada()
             << "Digite a data de plantio deste canteiro" << endl;

        if(!editarDataPlantio(canteiro.data, canteiro.adubagens))
        {
            return false;
        }

        cout << endl
             << barraSublinhada()
             << "Digite a quantidade de mudas plantadas neste canteiro: ";
        lerNumero(canteiro.qntd);

        return true;
    }


    void mostrarViveiros(vector<Viveiro>& viveiros)
    {
        system("cls");

        if(viveiros.empty())
        {
            cout << barraSublinhada()
                 << "Nenhum registro de viveiros encontrado." << endl
                 << "Deseja registrar um novo viveiro?" << endl;

            if(confirmar())
            {
                registrarViveiro(viveiros);
            }

            return;
        }

        cout << barraSublinhada();

        Viveiro::mostrarListaViveiros(viveiros);

        cout << barraSublinhada();
        pressionarEnter();

        system("cls");
    }


    void mostrarCanteiros(vector<Viveiro>& viveiros)
    {
        system("cls");

        if(viveiros.empty())
        {
            cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                 << "Deseja registrar um novo viveiro para registrar um canteiro?" << endl;

            if(confirmar())
            {
                registrarViveiro(viveiros);
                registrarCanteiro(viveiros);
            }

            return;
        }
        else if(!Viveiro::checarCanteiros(viveiros))
        {
            cout << "Nenhum registro de canteiros encontrado." << endl
                 << "Deseja registrar um novo canteiro?" << endl;

            if(confirmar())
            {
                registrarCanteiro(viveiros);
            }

            return;
        }

        for(int i = 0; i < viveiros.size(); i++)
        {
            cout << barraSublinhada()
                 << viveiros[i].nome << endl
                 << endl;

            if(viveiros[i].canteiros.empty())
            {
                cout << "      Viveiro sem registros de canteiros." << endl;
            }

            for(int j = 0; j < viveiros[i].canteiros.size(); j++)
            {
                const Canteiro& canteiro = viveiros[i].canteiros[j];

                cout << "[" << j+1 << "] - " << canteiro.nome << endl
                     << "      Tipo de muda: " << canteiro.tipo << endl
                     << "      Quantidade de mudas: " << canteiro.qntd << endl
                     << "      Data de plantio: " << canteiro.data << endl;

                for(int k = 0; k < canteiro.adubagens.size(); k++)
                {
                    cout << "      Adubagem " << k+1 << " - " << canteiro.adubagens[k].tipoDeAdubo << " -> " << canteiro.adubagens[k].dataDeAdubagem << endl;
                }

                cout << endl;
            }

            cout << barraSublinhada();
            wcout << L"Página "; cout << i+1 << " de " << viveiros.size() << endl;
            pressionarEnter();

            system("cls");
        }
    }


    void editarCanteiro(vector<Viveiro>& viveiros)
    {
        int ind1, ind2, ind3;

        system("cls");

        if(!existemCanteiros(viveiros) || !escolherCanteiro(viveiros, ind1, ind2, L"edição"))
        {
            return;
        }

        Canteiro& canteiro = viveiros[ind1].canteiros[ind2];

        cout << barraSublinhada()
             << "Selecione um dado para ser alterado" << endl
             << barraSublinhada()
             << "[1] - Todos os dados" << endl
             << "[2] - Nome: " << canteiro.nome << endl
             << "[3] - Tipo: " << canteiro.tipo << endl
             << "[4] - Data: " << canteiro.data << endl
             << "[5] - Quantidade: " << canteiro.qntd << endl;

        if(!canteiro.adubagens.empty())
        {
            cout << "[6] - Adubagens feitas: " << canteiro.adubagens.size() << endl;
        }

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind3);

        system("cls");

        switch(ind3)
        {
            case 1:
            {
                Canteiro copia = canteiro;

                if(!lerCanteiro(copia))
                {
                    return;
                }

                canteiro = copia;

                system("cls");

                cout << canteiro.nome << " alterado com sucesso!" << endl
                     << endl;
            break;
            }

            case 2:
                cout << "Editando o nome de " << canteiro.nome << endl
                     << endl
                     << "Digite um novo nome: ";
                getline(cin >> ws, canteiro.nome);

                system("cls");

                cout << "Nome alterado para " << canteiro.nome << endl
                     << "com sucesso!" << endl
                     << endl;
            break;

            case 3:
                cout << "Editando o tipo de muda de " << canteiro.nome << endl
                     << endl
                     << "Digite um novo tipo: ";
                getline(cin >> ws, canteiro.tipo);

                system("cls");

                cout << "Tipo alterado para " << canteiro.tipo << endl
                     << "com sucesso!" << endl
                     << endl;
            break;

            case 4:
                cout << "Editando a data de plantio de " << canteiro.nome << endl
                     << endl
                     << "Digite uma nova data" << endl;

                if(!editarDataPlantio(canteiro.data, canteiro.adubagens))
                {
                    return;
                }

                system("cls");

                cout << "Data de plantio de " << canteiro.nome << " alterada para " << canteiro.data << endl
                     << "com sucesso!" << endl
                     << endl;
            break;

            case 5:
                cout << "Editando a quantidade de mudas plantadas de " << canteiro.nome << endl
                     << endl
                     << "Digite uma quantidade: ";
                lerNumero(canteiro.qntd);

                system("cls");

                cout << "Quantidade de mudas de " << canteiro.nome << " alterada para " << canteiro.qntd << endl
                     << "com sucesso!" << endl
                     << endl;
            break;

            case 6:
                if(canteiro.adubagens.empty())
                {
                    opcaoInvalida();
                    return;
                }

                cout << barraSublinhada()
                     << "Selecione uma das adubagens feitas em " << canteiro.nome; wcout << L" para edição" << endl;
                cout << barraSublinhada();

                mostrarListaAdubagens(canteiro.adubagens);

                cout << "[0] - Cancelar" << endl
                     << barraSublinhada();
                wcout << L"Selecione uma opção: ";
                lerNumero(ind3);

                if(!validarIndice(ind3, canteiro.adubagens.size()))
                {
                    return;
                }

                system("cls");

                cout << "Editando a adubagem feita no dia " << canteiro.adubagens[ind3].dataDeAdubagem << " em " << canteiro.nome << endl
                     << endl;
                lerAdubagem(canteiro.adubagens[ind3], canteiro.data);

                system("cls");

                cout << "Adubagem feita no dia " << canteiro.adubagens[ind3].dataDeAdubagem << " em " << canteiro.nome << endl
                     << "alterada com sucesso!" << endl
                     << endl;
            break;

            case 0:
                retornando();
            return;

            default:
                opcaoInvalida();
            return;
        }

        Canteiro::ordenarPorData(viveiros[ind1].canteiros);
        salvarViveiros(viveiros);
        pressionarEnter();

        system("cls");
    }


    void registrarViveiro(vector<Viveiro>& viveiros)
    {
        Viveiro novoViveiro;

        system("cls");

        cout << barraSublinhada()
             << "Digite um nome para o novo viveiro: ";
        getline(cin >> ws, novoViveiro.nome);

        viveiros.push_back(novoViveiro);
        salvarViveiros(viveiros);

        system("cls");

        cout << novoViveiro.nome << " registrado com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void registrarCanteiro(vector<Viveiro>& viveiros)
    {
        int ind = 0;
        Canteiro novoCanteiro;

        system("cls");

        if(viveiros.empty())
        {
            registrarViveiro(viveiros);
        }
        else
        {
            cout << barraSublinhada()
                 << "Selecione um viveiro para registrar o canteiro:" << endl
                 << barraSublinhada();

            for(int i = 0; i < viveiros.size(); i++)
            {
                cout << "[" << i+1 << "] - " << viveiros[i].nome << endl;
            }

            cout << "[" << viveiros.size()+1 << "] - Registrar novo viveiro" << endl
                 << "[0] - Cancelar" << endl
                 << barraSublinhada();
            wcout << L"Selecione uma opção: ";
            lerNumero(ind);

            if(!validarIndice(ind, viveiros.size()+1))
            {
                return;
            }
            else if(ind == viveiros.size())
            {
                registrarViveiro(viveiros);
            }

            system("cls");
        }

        lerCanteiro(novoCanteiro);

        viveiros[ind].canteiros.push_back(novoCanteiro);
        Canteiro::ordenarPorData(viveiros[ind].canteiros);
        salvarViveiros(viveiros);

        system("cls");

        cout << novoCanteiro.nome << " foi registrado no " << viveiros[ind].nome << " com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void registrarAdubagem(vector<Viveiro>& viveiros)
    {
        int ind1, ind2;
        Adubo novaAdubagem;

        system("cls");

        if(!existemCanteiros(viveiros) || !escolherCanteiro(viveiros, ind1, ind2, L"registro de adubagem"))
        {
            return;
        }

        Canteiro& canteiro = viveiros[ind1].canteiros[ind2];

        cout << "Registrando adubagem em " << canteiro.nome << endl
             << endl;
        lerAdubagem(novaAdubagem, canteiro.data);

        canteiro.adubagens.push_back(novaAdubagem);
        salvarViveiros(viveiros);

        system("cls");

        cout << "Adubagem registrada em " << canteiro.nome << endl
             << "realizada no dia " << novaAdubagem.dataDeAdubagem << " foi registrada com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void excluirCanteiro(vector<Viveiro>& viveiros)
    {
        int ind1, ind2;

        system("cls");

        if(!existemCanteiros(viveiros) || !escolherCanteiro(viveiros, ind1, ind2, L"exclusão"))
        {
            return;
        }

        cout << barraSublinhada();
        wcout << L"Tem certeza que deseja excluir "; cout << viveiros[ind1].canteiros[ind2].nome << endl
              << "de " << viveiros[ind1].nome << "?" << endl;

        if(!confirmar())
        {
            return;
        }

        system("cls");

        cout << viveiros[ind1].canteiros[ind2].nome; wcout << L" foi excluído com sucesso!" << endl
             << endl;

        viveiros[ind1].canteiros.erase(viveiros[ind1].canteiros.begin() + ind2);
        salvarViveiros(viveiros);

        pressionarEnter();

        system("cls");
    }


    void excluirViveiro(vector<Viveiro>& viveiros)
    {
        int ind;

        system("cls");

        if(viveiros.empty())
        {
            avisarSemRegistro("viveiros ou canteiros");
            return;
        }

        wcout << L"Atenção: excluir um viveiro irá excluir todos os canteiros do mesmo!" << endl
              << endl;
        pressionarEnter();

        system("cls");

        cout << barraSublinhada();
        wcout << L"Selecione um viveiro para a exclusão" << endl;
        cout << barraSublinhada();

        Viveiro::mostrarListaViveiros(viveiros);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind);

        if(!validarIndice(ind, viveiros.size()))
        {
            return;
        }

        system("cls");

        wcout << L"Tem certeza que deseja excluir "; cout << viveiros[ind].nome << "?" << endl;

        if(!confirmar())
        {
            return;
        }

        system("cls");

        cout << viveiros[ind].nome; wcout << L" excluído com sucesso!" << endl
             << endl;

        viveiros.erase(viveiros.begin() + ind);
        salvarViveiros(viveiros);

        pressionarEnter();

        system("cls");
    }
}
