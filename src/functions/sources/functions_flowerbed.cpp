#include "../headers/functions_flowerbed.hpp"
#include "../headers/functions_main.hpp"
#include "../headers/functions_load.hpp"

using namespace std;
using namespace funcMain;
using namespace funcFile;

namespace funcFlowerbed
{

    void mostrarViveiros(vector<Viveiro>& viveiros, bool& registNursery, int& numeroDeViveiros,
                         void(registrarViveiro)(vector<Viveiro>&, bool&, int&))
    {
        int op1;

        if(!registNursery)
        {
            system("cls");

            cout << clainUnderlineBar()
                 << "Nenhum registro de viveiros encontrado." << endl
                 << "Deseja registrar um novo viveiro?      [1] - Sim" << endl;
            wcout << L"                                       [2] - Não" << endl
                  << endl
                  << L"Selecione uma opção: ";

            cin >> op1;

            if(op1 == 1)
            {
                registrarViveiro(viveiros, registNursery, numeroDeViveiros);
            }
            else if(op1 == 2)
            {
                cout << endl
                     << "Retornando..." << endl
                     << endl;
                pressEnter();
                system("cls");
                return;
            }
            else
            {
                wcout << endl
                      << L"Opção inválida!" << endl
                      << "Retornando..." << endl
                      << endl;
                pressEnter();
                system("cls");
                return;
            }
        }
        else
        {
            system("cls");
            cout << clainUnderlineBar();

            Viveiro::mostrarListaViveiros(viveiros);

            cout << clainUnderlineBar();
            pressEnter();
            system("cls");
        }
    }


    void mostrarCanteiros(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed,
                          void(registrarViveiro)(vector<Viveiro>&, bool&, int&),
                          void(registrarCanteiro)(vector<Viveiro>&, bool&, bool&))
    {
        int op1;
        system("cls");

        if(!registNursery)
        {
            cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                 << "Deseja registrar um novo viveiro para registrar um canteiro?      [1] - Sim" << endl;
            wcout << L"                                                                  [2] - Não" << endl            
                 << endl
                 << L"Selecione uma opção: ";
            cin >> op1;

            if(op1 == 1)
            {
                registrarViveiro(viveiros, registNursery, numeroDeViveiros);
                registrarCanteiro(viveiros, registNursery, registFlowerbed);
            }
            else if(op1 == 2)
            {
                system("cls");
                cout << endl
                     << "Retornando..." << endl
                     << endl;
            }
            else
            {
                wcout << endl
                      << L"Opção inválida!" << endl
                      << "Retornando..." << endl
                      << endl;
            }          
        }
        else if(!registFlowerbed)
        {
            cout << "Nenhum registro de canteiros encontrado." << endl
                 << "Deseja registrar um novo canteiro?     [1] - Sim" << endl;
            wcout << L"                                       [2] - Não" << endl
                  << L"Escolha uma opção: ";
            cin >> op1;
     
            if(op1 == 1)
            {
                registrarCanteiro(viveiros, registNursery, registFlowerbed);
            }
            else if(op1 == 2)
            {
                cout << endl
                     << "Retornando..." << endl
                     << endl;
            }
            else
            {
                wcout << endl
                      << L"Opção inválida!" << endl
                      << "Retornando..." << endl
                      << endl;
            }         
        }
        else
        {
            for(int i = 0; i < viveiros.size(); i++)           
            {
                cout << clainUnderlineBar()
                     << viveiros[i].nome << endl
                     << endl
                     ;

                if(!viveiros[i].canteiros.size())
                {
                    cout << "      Viveiro sem registros de canteiros." << endl;

                }
                else
                {
                    for(int j = 0; j < viveiros[i].canteiros.size(); j++)
                    {
                        cout << j+1 << " -   " << viveiros[i].canteiros[j].nome << endl
                             << "      Tipo de muda: " << viveiros[i].canteiros[j].tipo << endl
                             << "      Quantidade de mudas: " << viveiros[i].canteiros[j].qntd << endl
                             << "      Data de plantio: " << viveiros[i].canteiros[j].data << endl;

                        for(int k = 0; k < viveiros[i].canteiros[j].adubagens.size(); k++)
                        {
                            cout << "      Adubagem " << k+1 << " - " << viveiros[i].canteiros[j].adubagens[k].tipoDeAdubo << " -> " <<  viveiros[i].canteiros[j].adubagens[k].dataDeAdubagem << endl;

                        }

                        cout << endl;
                    }
                }

                cout << clainUnderlineBar();
                wcout << L"Página "; cout << i+1 << " de " << viveiros.size() << endl; 
                pressEnter();
                system("cls");
            }

            cout << clainUnderlineBar();
        }

        system("cls");
    }


    void editarCanteiro(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed)
     {
          system("cls");
          int op1, op2, op3;     

          if(!registNursery)
          {
               cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                    << "Retornando..." << endl
                    << endl;         
               pressEnter();
               system("cls");
               return;
          }
          else if(!registFlowerbed)
          {
               cout << "Nenhum registro de canteiros encontrado." << endl
                    << "Retornando..." << endl
                    << endl;     
               pressEnter();
               system("cls");
               return;
          }
          
          cout << "Deseja editar um viveiro ou canteiro?" << endl;
          
          cout << clainUnderlineBar();
          wcout << L"Selecione um viveiro para edição de canteiros" << endl;
          cout << clainUnderlineBar(); 

          Viveiro::mostrarListaViveiros(viveiros);   

          cout << "[0] - Cancelar" << endl
               << clainUnderlineBar();
          wcout << L"Selecione uma opção: ";
          cin >> op1;

          if(op1 < 0 || op1 > viveiros.size())
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;                     
               pressEnter();
               system("cls");
               return;
          }
          else if(op1 == 0)
          {
               cout << endl
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(viveiros[op1-1].canteiros.size() == 0)
          {
               system("cls");
               wcout << endl
                    << L"O viveiro selecionado não tem registro de canteiros." << endl
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }
          
          op1--;
          system("cls"); 

          cout << clainUnderlineBar()
               << "Selecione um canteiro de " << viveiros[op1].nome;  wcout << L" Para edição" << endl;
          cout << clainUnderlineBar();
          
          Canteiro::mostrarListaCanteiros(viveiros[op1].canteiros); 

          cout << "0 - Cancelar" << endl
               << clainUnderlineBar();
          wcout << L"Selecione uma opção: ";
          cin >> op2; 

          if(op2 < 0 || op2 > viveiros[op1].canteiros.size())
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(op2 == 0)
          {
               cout << endl
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }
          
          op2--;
          system("cls");

          cout << clainUnderlineBar()
               << "Selecione um dado para ser alterado" << endl
               << clainUnderlineBar()
               << "[1] - Todos os dados" << endl
               << "[2] - Nome: " << viveiros[op1].canteiros[op2].nome << endl
               << "[3] - Tipo: " << viveiros[op1].canteiros[op2].tipo << endl
               << "[4] - Data: " << viveiros[op1].canteiros[op2].data << endl
               << "[5] - Quantidade: " << viveiros[op1].canteiros[op2].qntd << endl;  

          if(viveiros[op1].canteiros[op2].qntAdubadas > 0)
          {
               cout << "[6] - Adubagens feitas: " << viveiros[op1].canteiros[op2].qntAdubadas << endl;
          }
          
          cout << "[0] - Cancelar" << endl
               << clainUnderlineBar();
          wcout << L"Selecione uma opção: ";
          cin >> op3;        

          switch(op3)
          {
              case 1:
              {
                    Data novaData;

                    cout << clainUnderlineBar() 
                         << "Digite um novo nome para o  canteiro: ";
                       getline(cin >> ws, viveiros[op1].canteiros[op2].nome);        
                    cout << endl
                         << clainUnderlineBar()
                         << "Digite o tipo de muda plantada no " << viveiros[op1].canteiros[op2].nome << ": ";
                    getline(cin >> ws, viveiros[op1].canteiros[op2].tipo);        
                    cout << endl
                         << clainUnderlineBar()
                         << "Digite a data de plantio do canteiro deste canteiro " << endl
                         << "dia: ";
                    cin >> novaData.dia;    
                    wcout << endl
                          << L"Mês: ";
                    cin >> novaData.mes;       
                    cout << endl
                         << "Ano: ";
                    cin >> novaData.ano;  

                    dataConversor(viveiros[op1].canteiros[op2].data, novaData);

                    cout << endl
                         << clainUnderlineBar()
                         << "Digite a quantidade de mudas plantadas neste canteiro: ";
                    cin >> viveiros[op1].canteiros[op2].qntd;

                    system("cls");

                    cout << viveiros[op1].canteiros[op2].nome << " alterado com sucesso!" << endl
                         << endl;

                    pressEnter();            
               break;
               }
          
              case 2:
              {
                    system("cls");
                    string temp = viveiros[op1].canteiros[op2].nome;     

                    cout << "Editando o nome de " << viveiros[op1].canteiros[op2].nome << endl
                         << endl
                         << "Digite um novo nome: ";
                    getline(cin >> ws, viveiros[op1].canteiros[op2].nome);

                    system("cls");
                    cout << "Nome de " << temp << " alterado para " << viveiros[op1].canteiros[op2].nome << endl
                         << "com sucesso!" << endl
                         << endl;

                    pressEnter();
                    system("cls");
               break;
               }
          
              case 3:
              {
                    system("cls");
                    string temp = viveiros[op1].canteiros[op2].tipo;   

                    cout << "Editando o tipo de muda de " << viveiros[op1].canteiros[op2].nome << endl
                         << endl
                         << "Digite um novo tipo: ";
                    getline(cin >> ws, viveiros[op1].canteiros[op2].tipo);

                    system("cls");
                    cout << "Tipo " << temp << " alterado para " << viveiros[op1].canteiros[op2].tipo << endl
                         << "com sucesso!" << endl
                         << endl;

                    pressEnter();
                    system("cls");
               break;
               }
          
              case 4:
               {
                    Data novadata;
                    system("cls");  

                    cout << "Editando a data de plantio de " << viveiros[op1].canteiros[op2].nome << endl
                         << endl
                         << "Digite uma nova data" << endl
                         << "Dia: ";
                    cin >> novadata.dia;
                    wcout << endl
                          << L"Mês: ";
                    cin >> novadata.mes;
                    cout << endl
                         << "Ano: ";
                    cin >> novadata.ano;  

                    dataConversor(viveiros[op1].canteiros[op2].data, novadata);
                    system("cls");   

                    cout << "Data de plantio de " << viveiros[op1].canteiros[op2].nome << " alterado para " << viveiros[op1].canteiros[op2].data << endl
                         << "Com sucesso!" << endl
                         << endl;

                    pressEnter();
                    system("cls");
               break;
               }
          
               case 5:
                    system("cls");

                    cout << "Editando a quantidade de mudas plantadas de " << viveiros[op1].canteiros[op2].nome << endl
                         << endl
                         << "Digite uma quantidade: ";
                    cin >> viveiros[op1].canteiros[op2].qntd;

                    system("cls");
                    cout << "Quantidade de mudas de " << viveiros[op1].canteiros[op2].nome << " alterado para " << viveiros[op1].canteiros[op2].qntd << endl
                         << "com sucesso!" << endl
                         << endl;

                    pressEnter();
                    system("cls");
               break;

              case 6:         
                    system("cls");

                    if(viveiros[op1].canteiros[op2].qntAdubadas <= 0)
                    {
                        wcout << L"Opção inválida!" << endl
                              << "Retornando..." << endl
                              << endl;
                        pressEnter();
                        system("cls");
                        break;
                    }

                    Data novadata;
          
                    cout << clainUnderlineBar()
                        << "Selecione uma das adubagens feitas em " << viveiros[op1].canteiros[op2].nome; wcout << L" para edição" << endl;
                    cout << clainUnderlineBar();    
          
                    for(int i = 0; i < viveiros[op1].canteiros[op2].adubagens.size(); i++)
                    {
                         cout << "[" << i+1 << "] - " << viveiros[op1].canteiros[op2].adubagens[i].tipoDeAdubo << " - " <<  viveiros[op1].canteiros[op2].adubagens[i].dataDeAdubagem << endl;
                    }
               
                    cout << "[0] - Cancelar" << endl
                         <<  clainUnderlineBar();                             
                    wcout << L"Selecione uma opção: ";
                    cin >> op3; 
                    if(op3 < 0 || op3 > viveiros[op1].canteiros[op2].adubagens.size())
                    {
                         wcout << endl
                               << L"Opção inválida!" << endl
                               << "Retornando..." << endl;
                         pressEnter();
                         system("cls");
                         break;
                    }
                    else if(op3 == 0)
                    {
                         cout << "Retornando..." << endl
                              << endl;
                         pressEnter();
                         system("cls");
                         break;
                    }
               
                    system("cls");
                    op3--;  
               
                    cout << "Editando a adubagem feita no dia " << viveiros[op1].canteiros[op2].adubagens[op3].dataDeAdubagem << " em " << viveiros[op1].canteiros[op2].nome << endl
                         << "Digite o tipo de adubo usado: ";
                    getline(cin >> ws, viveiros[op1].canteiros[op2].adubagens[op3].tipoDeAdubo);
                    cout << endl
                         << "Digite a data de adubagem " << endl
                         << "Dia: ";
                    cin >> novadata.dia;
                    wcout << L"Mês: ";
                    cin >> novadata.mes;
                    cout << "Ano: ";
                    cin >> novadata.ano;   
               
                    dataConversor(viveiros[op1].canteiros[op2].adubagens[op3].dataDeAdubagem, novadata);
                    system("cls");  
               
                    cout << "Adubagem feita no dia " << viveiros[op1].canteiros[op2].adubagens[op3].dataDeAdubagem << " em " << viveiros[op1].canteiros[op2].nome << endl
                         << "alterada com sucesso!" << endl
                         << endl;
               
                    pressEnter();
                    system("cls");      
               break;   

               default:
                    system("cls");

                    wcout << L"Opção inválida!" << endl
                          << "Retornando..." << endl
                          << endl;

                    pressEnter();
                    system("cls");
               break;
             
          }
     }


    void registrarViveiro(vector<Viveiro>& viveiros, bool& registNursery, int& numeroDeViveiros)
    {
        Viveiro novoViveiro;
        system("cls");

        cout << clainUnderlineBar()
             << "Digite um nome para o novo viveiro: ";
        getline(cin >> ws, novoViveiro.nome);

        viveiros.push_back(novoViveiro);

        system("cls");

        registNursery = true;
        numeroDeViveiros++;

        cout << novoViveiro.nome << " Registrado com sucesso!" << endl
             << endl;
             
        pressEnter();
        system("cls");
    }


    void registrarCanteiro(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed)

    {
        system("cls");

        int op{0};
        bool viveiroRegistrado = false;
        Canteiro novoCanteiro;
        Data novaData;

        if(!registNursery)
        {
            registrarViveiro(viveiros, registNursery, numeroDeViveiros);
            viveiroRegistrado = true;
        }

        if(!viveiroRegistrado)
        {
            cout << clainUnderlineBar()
                 << "Selecione um viveiro para registrar o canteiro: " << endl
                 << endl;
            
            for(int i = 0; i < viveiros.size(); i++)
            {
                cout << "[" << i+1 << "] - " << viveiros[i].nome << endl;
            }

            wcout << "[" << viveiros.size()+1 << "] - Registrar novo viveiro" << endl
                  << "[0] - Cancelar" << endl
                  << endl
                  << L"Selecione uma opção: ";
            cin >> op;

            system("cls");

            if(op == 0)
            {
                cout << "Retornando..." << endl
                     << endl;

                pressEnter();
                system("cls");
                return;
            }
            else if(op < 0 || op > viveiros.size()+1)
            {
                wcout << L"Opção inválida!" << endl
                      << "Retornando..." << endl
                      << endl;

                pressEnter();
                system("cls");
                return;
            }
            else if(op == viveiros.size()+1)
            {
                registrarViveiro(viveiros, registNursery, numeroDeViveiros);
                op--;
            }
            else op--;
        }
        
        cout << clainUnderlineBar() 
             << "Digite um nome para o novo canteiro: ";
        getline(cin >> ws, novoCanteiro.nome);

        cout << endl
             << clainUnderlineBar()
             << "Digite o tipo de muda plantada no " << novoCanteiro.nome << ": ";
        getline(cin >> ws, novoCanteiro.tipo);

        cout << endl
             << clainUnderlineBar()
             << "Digite a data de plantio do canteiro deste canteiro " << endl
             << "dia: ";
        cin >> novaData.dia;

        wcout << endl
              << L"Mês: ";
        cin >> novaData.mes;

        cout << endl
             << "Ano: ";
        cin >> novaData.ano;

        dataConversor(novoCanteiro.data, novaData);

        cout << endl
             << clainUnderlineBar()
             << "Digite a quantidade de mudas plantadas neste canteiro: ";
        cin >> novoCanteiro.qntd;

        viveiros[op].canteiros.push_back(novoCanteiro);
        system("cls");

        cout << novoCanteiro.nome << " foi registrado no " << viveiros[op].nome << " Com sucesso!" << endl
             << endl;

        registFlowerbed = true;
        viveiros[op].numeroDeCanteiros++;
        pressEnter();
        system("cls");
    }


    void registrarAdubagem(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed)
    {
        system("cls");

        Adubo novaAdubagem;
        Data novaData;
        int op1, op2;

        if(!registNursery)
        {
            cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                 << "Retornando..." << endl
                 << endl;

            pressEnter();
            system("cls");
            return;
        }
        else if(!registFlowerbed)
        {
            cout << "Nenhum registro de canteiros encontrado." << endl
                 << "Retornando..." << endl
                 << endl;

            pressEnter();
            system("cls");
            return;
        }

        cout << clainUnderlineBar();
        wcout << L"Selecione um viveiro para o registro de adubagem" << endl;
        cout << clainUnderlineBar();

        Viveiro::mostrarListaViveiros(viveiros);

        cout << "[0] Cancelar" << endl
             << clainUnderlineBar();
        wcout << L"Selecione uma opção: ";
        cin >> op1;

        if(op1 < 0 || op1 > viveiros.size())
        {
            wcout << endl
                  << L"Opção inválida!" << endl
                  << "Retornando..." << endl
                  << endl;
            pressEnter();
            system("cls");
            return;
        }
        else if(op1 == 0)
        {
            cout << endl
                 << "Retornando..." << endl
                 << endl;
            pressEnter();
            system("cls");
            return;
        }
        else if(viveiros[op1-1].canteiros.size() == 0)
        {
            system("cls");
            wcout << endl
                 << L"O viveiro selecionado não tem registro de canteiros." << endl
                 << "Retornando..." << endl
                 << endl;
            pressEnter();
            system("cls");
            return;
        }

        op1--;
        system("cls");

        cout << clainUnderlineBar()
             << "Selecione um canteiro de " << viveiros[op1].nome;  wcout << L" Para registrar a adubagem" << endl;
        cout << clainUnderlineBar();
        
        Canteiro::mostrarListaCanteiros(viveiros[op1].canteiros);

        cout << "0 - Cancelar" << endl
             << clainUnderlineBar();
        wcout << L"Selecione uma opção: ";
        cin >> op2;

        if(op2 < 0 || op2 > viveiros[op1].canteiros.size())
        {
            wcout << endl
                  << L"Opção inválida!" << endl
                  << "Retornando..." << endl
                  << endl;
            pressEnter();
            system("cls");
            return;
        }
        else if(op2 == 0)
        {
            cout << endl
                 << "Retornando..." << endl
                 << endl;
            pressEnter();
            system("cls");
            return;
        }

        op2--;
        system("cls");

        cout << "registrando adubagem em " << viveiros[op1].canteiros[op2].nome << endl
             << endl
             << "Digite o tipo de adubo usado no canteiro: "; 
        getline(cin >> ws, novaAdubagem.tipoDeAdubo);
        cout << endl
             << "Digite a data de adubagem" << endl
             << "Dia: ";
        cin >> novaData.dia;
        wcout << endl
              << L"Mês: ";
        cin >> novaData.mes;
        cout << endl
             << "Ano: ";
        cin >> novaData.ano;

        dataConversor(novaAdubagem.dataDeAdubagem, novaData);
        viveiros[op1].canteiros[op2].adubagens.push_back(novaAdubagem);
        viveiros[op1].canteiros[op2].qntAdubadas++;
        system("cls");

        cout << "Adubagem registrada em " << viveiros[op1].canteiros[op2].nome << endl
             << "realizada no dia " << viveiros[op1].canteiros[op2].adubagens[viveiros[op1].canteiros[op2].qntAdubadas-1].dataDeAdubagem << " foi registrada com sucesso!" << endl
             << endl;
        pressEnter();
        system("cls");
     }


     void excluirCanteiro(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed)
     {
          system("cls");
          int op1, op2, op3;

          if(!registNursery)
          {
               cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                    << "Retornando..." << endl
                    << endl;         
               pressEnter();
               system("cls");
               return;
          }
          else if(!registFlowerbed)
          {
               cout << "Nenhum registro de canteiros encontrado." << endl
                    << "Retornando..." << endl
                    << endl;  
               pressEnter();
               system("cls");
               return;
          }

          cout << clainUnderlineBar();
          wcout << L"Selecione um viveiro para a exclusão de um canteiro" << endl;
          cout << clainUnderlineBar();

          Viveiro::mostrarListaViveiros(viveiros);

          cout << "[0] - Cancelar" << endl
                << clainUnderlineBar();
          wcout << L"Selecione uma opção: ";
          cin >> op1;

          if(op1 < 0 || op1 > viveiros.size())
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(op1 == 0)
          {
               cout << endl
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(viveiros[op1-1].canteiros.empty())
          {
               cout << endl
                    << "Nenhum registro de canteiros encontrado em " << viveiros[op1-1].nome << endl;
               wcout << L"Cancelando operação..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }

          op1--;
          system("cls");

          cout << clainUnderlineBar()
               << "Selecione um canteiro de " << viveiros[op1].nome; wcout << L" para excluír" << endl;
          cout << clainUnderlineBar();

          Canteiro::mostrarListaCanteiros(viveiros[op1].canteiros);
          cout << "[0] - Cancelar" << endl;

          cout << clainUnderlineBar();
          wcout << L"Escolha uma opção: ";
          cin >> op2;

          if(op2 < 0 || op2 > viveiros[op1].canteiros.size())
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(op2 == 0)
          {
               cout << endl
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }

          op2--;
          system("cls");

          wcout << L"Tem certeza que deseja excluír "; cout << viveiros[op1].canteiros[op2].nome << endl
                << "de " << viveiros[op1].nome << "?" << endl
                << "[1] - Sim" << endl;
          wcout << L"[2] - Não" << endl
                << endl
                << L"Selecione uma opção: ";
          cin >> op3;

          if(op3 == 1)
          {
               string canteiroDelNome = viveiros[op1].canteiros[op2].nome;
               viveiros[op1].canteiros.erase(viveiros[op1].canteiros.begin()+op2);
               registFlowerbed = Viveiro::checarCanteiros(&viveiros);

               system("cls");

               cout << canteiroDelNome; wcout << L" foi excluído com sucesso!" << endl
                    << endl;
               pressEnter();
               system("cls");
          }
          else if(op3 == 2)
          {              
               wcout <<endl
                     << L"Cancelando operação" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
          }
          else
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }
     }


     void excluirViveiro(vector<Viveiro>& viveiros, bool& registNursery, bool& registFlowerbed, int& numeroDeViveiros)
     {
          system("cls");
          int op1, op2;

          if(!registNursery)
          {
               cout << "Nenhum registro de viveiros ou canteiros encontrado." << endl
                    << "Retornando..." << endl
                    << endl;
               
               pressEnter();
               system("cls");
               return;
          }

          system("cls");
          wcout << L"Atenção: excluír um viveiro irá excluír todos os canteiros do mesmo!" << endl
                << endl;
          pressEnter();
          system("cls");

          cout << clainUnderlineBar();
          wcout << L"Selecione um viveiro para a exclusão" << endl;
          cout << clainUnderlineBar();

          Viveiro::mostrarListaViveiros(viveiros);

          cout << clainUnderlineBar()
               << "[0] - Cancelar" << endl
               << endl;
          wcout << L"Selecione uma opção: ";
          cin >> op1;

          if(op1 < 0 || op1 > viveiros.size())
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
               return;
          }
          else if(op1 == 0)
          {
               cout << endl 
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
               return;
          }
          
          op1--;
          system("cls");

          wcout << L"Tem certeza que deseja excluír "; cout << viveiros[op1].nome << "?" << endl
                << "[1] - Sim" << endl;
          wcout << L"[2] - Não" << endl
                << endl
                << "Selecione uma opção: ";
          cin >> op2;

          if(op2 == 1)
          {
               string viveiroDelNome = viveiros[op1].nome;
               viveiros.erase(viveiros.begin()+op1);
               registNursery = !viveiros.empty();
               registFlowerbed = Viveiro::checarCanteiros(&viveiros);
               numeroDeViveiros--;
               system("cls");

               cout << viveiroDelNome; wcout << L" excluído com sucesso!" << endl
                     << endl;
               pressEnter();
               system("cls");             
          }
          else if(op2 == 2)
          {
               cout << endl 
                    << "Retornando..." << endl
                    << endl;
               pressEnter();
               system("cls");
          }
          else
          {
               wcout << endl
                     << L"Opção inválida!" << endl
                     << "Retornando..." << endl
                     << endl;
               pressEnter();
               system("cls");
          }
     }   
}