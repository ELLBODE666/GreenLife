#include "../headers/functions_main.hpp"
using namespace std;

namespace funcPrincipal
{
    string barraSublinhada()
    {
        return string(120, '_') + "\n\n";
    }


    void pressionarEnter()
    {
        string linha;
        cout << "Pressione ENTER para continuar..." << endl;
        cin.ignore();
        getline(cin, linha);
    }


    void converterData(string& dataTexto, Data dataEntrada)
    {
        dataTexto = to_string(dataEntrada.dia) + "/" +
                    to_string(dataEntrada.mes) + "/" +
                    to_string(dataEntrada.ano);
    }


    void converterContato(string& contato, int ddd, int numero)
    {
        contato = "[" + to_string(ddd) + "]" +
                        to_string(numero);
    }


    int valorData(const string& dataTexto)
    {
        int primeira = dataTexto.find('/');
        int segunda = dataTexto.find('/', primeira + 1);

        int dia = atoi(dataTexto.substr(0, primeira).c_str());
        int mes = atoi(dataTexto.substr(primeira + 1, segunda - primeira - 1).c_str());
        int ano = atoi(dataTexto.substr(segunda + 1).c_str());

        return ano * 10000 + mes * 100 + dia;
    }


    bool validarData(Data data)
    {
        int diasDoMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        if(data.ano < 2000 || data.ano > 2100 || data.mes < 1 || data.mes > 12)
        {
            return false;
        }

        if((data.ano % 4 == 0 && data.ano % 100 != 0) || data.ano % 400 == 0)
        {
            diasDoMes[1] = 29;
        }

        return data.dia >= 1 && data.dia <= diasDoMes[data.mes - 1];
    }


    void lerNumero(int& numero)
    {
        while(!(cin >> numero))
        {
            if(cin.eof())
            {
                exit(0);
            }

            cin.clear();
            cin.ignore(1000, '\n');

            wcout << L"Valor inválido! Digite apenas números: ";
        }
    }


    void lerNumero(double& numero)
    {
        while(!(cin >> numero))
        {
            if(cin.eof())
            {
                exit(0);
            }

            cin.clear();
            cin.ignore(1000, '\n');

            wcout << L"Valor inválido! Digite apenas números: ";
        }
    }


    void lerData(string& dataTexto)
    {
        Data novaData;

        while(true)
        {
            cout << "Dia: ";
            lerNumero(novaData.dia);
            wcout << endl
                  << L"Mês: ";
            lerNumero(novaData.mes);
            cout << endl
                 << "Ano: ";
            lerNumero(novaData.ano);

            if(validarData(novaData))
            {
                break;
            }

            wcout << endl
                  << L"Data inválida! Digite novamente." << endl
                  << endl;
        }

        converterData(dataTexto, novaData);
    }


    void lerDataAdubagem(string& dataAdubagem, const string& dataPlantio)
    {
        while(true)
        {
            cout << "Digite a data da adubagem" << endl;
            lerData(dataAdubagem);

            if(valorData(dataAdubagem) >= valorData(dataPlantio))
            {
                break;
            }

            wcout << endl
                  << L"A adubagem não pode ser anterior ao plantio ("; cout << dataPlantio; wcout << L")!" << endl
                  << endl;
        }
    }


    void lerAdubagem(Adubo& adubagem, const string& dataPlantio)
    {
        cout << "Digite o tipo de adubo usado: ";
        getline(cin >> ws, adubagem.tipoDeAdubo);

        cout << endl;
        lerDataAdubagem(adubagem.dataDeAdubagem, dataPlantio);
    }


    bool editarDataPlantio(string& dataPlantio, vector<Adubo>& adubagens)
    {
        string novaData;
        bool conflito = false;

        lerData(novaData);

        for(const auto& adubagem : adubagens)
        {
            if(valorData(adubagem.dataDeAdubagem) < valorData(novaData))
            {
                conflito = true;
            }
        }

        if(conflito)
        {
            system("cls");

            cout << barraSublinhada();
            wcout << L"Não é possível plantar em "; cout << novaData; wcout << L", pois existem adubagens anteriores a essa data:" << endl;
            cout << barraSublinhada();

            for(int i = 0; i < adubagens.size(); i++)
            {
                if(valorData(adubagens[i].dataDeAdubagem) < valorData(novaData))
                {
                    cout << "[" << i+1 << "] - " << adubagens[i].tipoDeAdubo << " - " << adubagens[i].dataDeAdubagem << endl;
                }
            }

            cout << barraSublinhada()
                 << "Deseja editar as datas dessas adubagens antes?" << endl;

            if(!confirmar())
            {
                return false;
            }

            for(auto& adubagem : adubagens)
            {
                if(valorData(adubagem.dataDeAdubagem) < valorData(novaData))
                {
                    system("cls");

                    cout << "Editando a adubagem de " << adubagem.tipoDeAdubo << " feita em " << adubagem.dataDeAdubagem << endl
                         << endl;
                    lerDataAdubagem(adubagem.dataDeAdubagem, novaData);
                }
            }
        }

        dataPlantio = novaData;
        return true;
    }


    void mostrarListaAdubagens(const vector<Adubo>& adubagens)
    {
        for(int i = 0; i < adubagens.size(); i++)
        {
            cout << "[" << i+1 << "] - " << adubagens[i].tipoDeAdubo << " - " << adubagens[i].dataDeAdubagem << endl;
        }
    }


    bool validarIndice(int& ind, int tamanho)
    {
        if(ind < 0 || ind > tamanho)
        {
            opcaoInvalida();
            return false;
        }
        else if(ind == 0)
        {
            retornando();
            return false;
        }

        ind--;
        return true;
    }


    bool confirmar()
    {
        int ind;

        cout << "[1] - Sim" << endl;
        wcout << L"[2] - Não" << endl
              << endl
              << L"Selecione uma opção: ";
        lerNumero(ind);

        if(ind == 1)
        {
            return true;
        }
        else if(ind == 2)
        {
            cancelando();
        }
        else
        {
            opcaoInvalida();
        }

        return false;
    }


    void opcaoInvalida()
    {
        system("cls");
        wcout << L"Opção inválida!" << endl;
        retornando();
    }


    void retornando()
    {
        cout << "Retornando..." << endl
             << endl;
        pressionarEnter();
        system("cls");
    }


    void cancelando()
    {
        wcout << endl
              << L"Cancelando operação..." << endl;
        retornando();
    }


    void avisarSemRegistro(const string& tipoDeRegistro)
    {
        cout << "Nenhum registro de " << tipoDeRegistro << " encontrado." << endl;
        retornando();
    }
}
