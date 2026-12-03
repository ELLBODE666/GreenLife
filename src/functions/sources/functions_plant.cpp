#include "../headers/functions_plant.hpp"
#include "../headers/functions_main.hpp"
#include "../headers/functions_load.hpp"

using namespace std;
using namespace funcPrincipal;
using namespace funcArquivo;

namespace funcQuadro
{
    static bool existemQuadros(vector<Planta>& plantas)
    {
        if(!plantas.empty())
        {
            return true;
        }

        system("cls");

        cout << "Nenhum quadro de plantas registrado. Deseja registrar um novo quadro?" << endl;

        if(confirmar())
        {
            registrarQuadro(plantas);
        }

        return false;
    }


    void registrarQuadro(vector<Planta>& plantas)
    {
        Planta novoQuadro;

        system("cls");

        cout << barraSublinhada();
        wcout << L"Dê um nome para identificação do novo quadro: ";
        getline(cin >> ws, novoQuadro.nome);

        cout << endl
             << barraSublinhada()
             << "Insira o nome do tipo de planta do quadro a ser registrado: ";
        getline(cin >> ws, novoQuadro.tipo);

        cout << endl
             << barraSublinhada()
             << "Insira a data de plantio" << endl
             << endl;
        lerData(novoQuadro.data);

        cout << endl
             << barraSublinhada()
             << "Insira a quantidade de plantas neste quadro: ";
        lerNumero(novoQuadro.quantidade);

        cout << endl
             << barraSublinhada();
        wcout << L"Selecione a foto do quadro na janela que será aberta..." << endl;

        novoQuadro.imagem = selecionarECopiarImagem();

        if(novoQuadro.imagem.empty())
        {
            wcout << L"Nenhuma foto selecionada. O quadro será registrado sem foto." << endl;
        }

        plantas.push_back(novoQuadro);
        Planta::ordenarPorData(plantas);
        salvarQuadro(plantas);

        system("cls");

        cout << barraSublinhada()
             << "Quadro " << novoQuadro.nome << " registrado com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void editarQuadro(vector<Planta>& plantas)
    {
        int ind1, ind2, ind3;
        Adubo novaAdubagem;

        if(!existemQuadros(plantas))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione um dos quadros registrados para editar seus dados:" << endl
             << barraSublinhada();

        Planta::mostrarListaQuadros(plantas);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind1);

        if(!validarIndice(ind1, plantas.size()))
        {
            return;
        }

        Planta& quadro = plantas[ind1];

        system("cls");

        cout << barraSublinhada()
             << "Editando os dados do quadro '" << quadro.nome << "'" << endl
             << "Selecione um dado para ser alterado:" << endl
             << barraSublinhada()
             << "[1] - Nome: " << quadro.nome << endl
             << "[2] - Tipo de planta: " << quadro.tipo << endl
             << "[3] - Data de plantio: " << quadro.data << endl
             << "[4] - Quantidade plantada: " << quadro.quantidade << endl
             << "[5] - Adubagens feitas: " << quadro.adubagens.size() << endl
             << "[6] - Foto do quadro: " << (quadro.imagem.empty() ? "Sem foto" : "Foto registrada") << endl
             << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind2);

        system("cls");

        switch(ind2)
        {
            case 1:
                cout << "Editando o nome de " << quadro.nome << endl
                     << endl
                     << "Digite um novo nome: ";
                getline(cin >> ws, quadro.nome);

                system("cls");

                cout << "Nome alterado para " << quadro.nome << " com sucesso!" << endl
                     << endl;
            break;

            case 2:
                cout << "Editando o tipo de " << quadro.nome << endl
                     << endl
                     << "Digite um novo tipo: ";
                getline(cin >> ws, quadro.tipo);

                system("cls");

                cout << "Tipo alterado para " << quadro.tipo << " com sucesso!" << endl
                     << endl;
            break;

            case 3:
                cout << "Editando a data de plantio de " << quadro.nome << endl
                     << endl
                     << "Insira uma nova data de plantio" << endl
                     << endl;

                if(!editarDataPlantio(quadro.data, quadro.adubagens))
                {
                    return;
                }

                system("cls");

                cout << "Data de plantio alterada para " << quadro.data << " com sucesso!" << endl
                     << endl;
            break;

            case 4:
                cout << "Editando a quantidade plantada de " << quadro.nome << endl
                     << endl
                     << "Digite uma nova quantidade: ";
                lerNumero(quadro.quantidade);

                system("cls");

                cout << "Quantidade alterada para " << quadro.quantidade << " com sucesso!" << endl
                     << endl;
            break;

            case 5:
                if(quadro.adubagens.empty())
                {
                    cout << "Nenhuma adubagem registrada no quadro " << quadro.nome << "." << endl
                         << "Deseja registrar uma nova adubagem?" << endl;

                    if(!confirmar())
                    {
                        return;
                    }

                    system("cls");

                    cout << barraSublinhada()
                         << "Registrando uma adubagem no quadro " << quadro.nome << endl
                         << endl;
                    lerAdubagem(novaAdubagem, quadro.data);
                    quadro.adubagens.push_back(novaAdubagem);

                    system("cls");

                    cout << "Adubagem registrada com sucesso!" << endl
                         << endl;
                }
                else
                {
                    cout << barraSublinhada()
                         << "Selecione uma das adubagens feitas em " << quadro.nome; wcout << L" para edição" << endl;
                    cout << barraSublinhada();

                    mostrarListaAdubagens(quadro.adubagens);

                    cout << "[0] - Cancelar" << endl
                         << barraSublinhada();
                    wcout << L"Selecione uma opção: ";
                    lerNumero(ind3);

                    if(!validarIndice(ind3, quadro.adubagens.size()))
                    {
                        return;
                    }

                    system("cls");

                    cout << "Deseja editar ou excluir essa adubagem?" << endl
                         << "[1] - Editar" << endl
                         << "[2] - Excluir" << endl
                         << endl;
                    wcout << L"Selecione uma opção: ";
                    lerNumero(ind2);

                    system("cls");

                    if(ind2 == 1)
                    {
                        cout << "Editando a adubagem " << ind3+1 << " do quadro " << quadro.nome << endl
                             << endl;
                        lerAdubagem(quadro.adubagens[ind3], quadro.data);

                        system("cls");

                        cout << "Adubagem editada com sucesso!" << endl
                             << endl;
                    }
                    else if(ind2 == 2)
                    {
                        quadro.adubagens.erase(quadro.adubagens.begin() + ind3);

                        wcout << L"Adubagem excluída com sucesso!" << endl
                              << endl;
                    }
                    else
                    {
                        opcaoInvalida();
                        return;
                    }
                }
            break;

            case 6:
            {
                cout << "Alterando a foto do quadro " << quadro.nome << endl
                     << endl;
                wcout << L"Selecione a nova foto na janela que será aberta..." << endl;

                string novaImagem = selecionarECopiarImagem();

                system("cls");

                if(novaImagem.empty())
                {
                    wcout << L"Nenhuma foto selecionada. A foto atual foi mantida." << endl
                          << endl;
                }
                else
                {
                    apagarImagem(quadro.imagem);
                    quadro.imagem = novaImagem;

                    wcout << L"Foto atualizada com sucesso!" << endl
                          << endl;
                }
            break;
            }

            case 0:
                retornando();
            return;

            default:
                opcaoInvalida();
            return;
        }

        Planta::ordenarPorData(plantas);
        salvarQuadro(plantas);
        pressionarEnter();

        system("cls");
    }


    void registrarAdubagem(vector<Planta>& plantas)
    {
        int ind;
        Adubo novaAdubagem;

        if(!existemQuadros(plantas))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione um dos quadros para registrar uma nova adubagem:" << endl
             << barraSublinhada();

        Planta::mostrarListaQuadros(plantas);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind);

        if(!validarIndice(ind, plantas.size()))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Registrando uma adubagem no quadro " << plantas[ind].nome << endl
             << endl;
        lerAdubagem(novaAdubagem, plantas[ind].data);

        plantas[ind].adubagens.push_back(novaAdubagem);
        salvarQuadro(plantas);

        system("cls");

        cout << "Adubagem registrada no quadro " << plantas[ind].nome << endl
             << "realizada no dia " << novaAdubagem.dataDeAdubagem << " foi registrada com sucesso!" << endl
             << endl;
        pressionarEnter();

        system("cls");
    }


    void mostrarQuadro(vector<Planta>& plantas)
    {
        int ind;

        if(!existemQuadros(plantas))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Selecione um dos quadros registrados para exibir seus dados" << endl
             << barraSublinhada();

        Planta::mostrarListaQuadros(plantas);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind);

        if(!validarIndice(ind, plantas.size()))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada()
             << "Nome do quadro: " << plantas[ind].nome << endl
             << "Tipo de planta: " << plantas[ind].tipo << endl
             << "Data de plantio: " << plantas[ind].data << endl
             << "Quantidade plantada: " << plantas[ind].quantidade << endl
             << "Adubagens feitas: " << plantas[ind].adubagens.size() << endl;

        for(int i = 0; i < plantas[ind].adubagens.size(); i++)
        {
            cout << "Adubagem " << i+1 << " -> Adubo usado: " << plantas[ind].adubagens[i].tipoDeAdubo
                 << ", Data: " << plantas[ind].adubagens[i].dataDeAdubagem << endl;
        }

        if(plantas[ind].imagem.empty())
        {
            wcout << endl
                  << L"Este quadro não possui foto." << endl
                  << endl;
        }
        else if(!abrirImagem(plantas[ind].imagem))
        {
            wcout << endl
                  << L"Não foi possível abrir a foto deste quadro." << endl
                  << endl;
        }

        cout << barraSublinhada();
        pressionarEnter();

        system("cls");
    }


    void excluirQuadro(vector<Planta>& plantas)
    {
        int ind;

        system("cls");

        if(plantas.empty())
        {
            avisarSemRegistro("quadros de plantas");
            return;
        }

        cout << barraSublinhada();
        wcout << L"Selecione um quadro para exclusão:" << endl;
        cout << barraSublinhada();

        Planta::mostrarListaQuadros(plantas);

        cout << "[0] - Cancelar" << endl
             << barraSublinhada();
        wcout << L"Selecione uma opção: ";
        lerNumero(ind);

        if(!validarIndice(ind, plantas.size()))
        {
            return;
        }

        system("cls");

        cout << barraSublinhada();
        wcout << L"Tem certeza que deseja excluir o quadro "; cout << plantas[ind].nome << "?" << endl;

        if(!confirmar())
        {
            return;
        }

        system("cls");

        cout << "Quadro " << plantas[ind].nome; wcout << L" excluído com sucesso!" << endl
             << endl;

        apagarImagem(plantas[ind].imagem);
        plantas.erase(plantas.begin() + ind);
        salvarQuadro(plantas);

        pressionarEnter();

        system("cls");
    }
}
