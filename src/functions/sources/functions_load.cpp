#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <ctime>

#include <fstream>

#include "../headers/functions_load.hpp"
using namespace std;

namespace funcArquivo
{
    void verificarPastaData()
    {
        fs::create_directories(fs::current_path().parent_path() / "data");
    }


    fs::path verificarPastaImagens()
    {
        return fs::current_path().parent_path() / "data" / "images";
    }


    string selecionarECopiarImagem()
    {
        wchar_t caminho[MAX_PATH] = L"";

        OPENFILENAMEW ofn;
        ZeroMemory(&ofn, sizeof(ofn));

        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner   = GetForegroundWindow();
        ofn.lpstrFilter = L"Imagens\0*.jpg;*.jpeg;*.png;*.bmp;*.gif\0Todos os arquivos\0*.*\0";
        ofn.lpstrFile   = caminho;
        ofn.nMaxFile    = MAX_PATH;
        ofn.lpstrTitle  = L"Selecione a foto do quadro";
        ofn.Flags       = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

        if(!GetOpenFileNameW(&ofn))
        {
            return "";
        }

        fs::path origem(caminho);
        fs::path pasta = verificarPastaImagens();
        error_code erro;

        fs::create_directories(pasta, erro);

        char marca[32];
        time_t agora = time(nullptr);
        strftime(marca, sizeof(marca), "%Y%m%d_%H%M%S", localtime(&agora));

        string extensao = origem.extension().string();
        string nome = string("quadro_") + marca + extensao;

        for(int contador = 1; fs::exists(pasta / nome, erro); contador++)
        {
            nome = string("quadro_") + marca + "_" + to_string(contador) + extensao;
        }

        fs::copy_file(origem, pasta / nome, erro);

        if(erro)
        {
            return "";
        }

        return nome;
    }


    bool abrirImagem(const string& nomeArquivo)
    {
        error_code erro;
        fs::path caminho = verificarPastaImagens() / nomeArquivo;

        if(nomeArquivo.empty() || !fs::exists(caminho, erro))
        {
            return false;
        }

        HINSTANCE resultado = ShellExecuteW(nullptr, L"open", caminho.wstring().c_str(),
                                            nullptr, nullptr, SW_SHOWNORMAL);
        return reinterpret_cast<INT_PTR>(resultado) > 32;
    }


    void apagarImagem(const string& nomeArquivo)
    {
        error_code erro;

        if(!nomeArquivo.empty())
        {
            fs::remove(verificarPastaImagens() / nomeArquivo, erro);
        }
    }


    void salvarQuadro(const vector<Planta>& plantas)
    {
        verificarPastaData();

        ofstream arquivoSaida("../data/plants_data.txt");

        if(arquivoSaida.is_open())
        {
            arquivoSaida << !plantas.empty() << endl
                         << plantas.size() << endl
                         << endl;

            for(const auto& planta : plantas)
            {
                arquivoSaida << planta.nome << endl
                             << planta.tipo << endl
                             << planta.data << endl
                             << planta.quantidade << endl
                             << planta.adubagens.size() << endl;

                for(const auto& adubagem : planta.adubagens)
                {
                    arquivoSaida << adubagem.tipoDeAdubo << endl
                                 << adubagem.dataDeAdubagem << endl;
                }

                arquivoSaida << planta.imagem << endl;
            }

            arquivoSaida.close();
        }
        else cout << "Erro ao abrir arquivos de salvamento!" << endl << endl;
    }


    void carregarQuadro(vector<Planta>& plantas)
    {
        verificarPastaData();

        ifstream arquivoEntrada("../data/plants_data.txt");

        if(arquivoEntrada.is_open())
        {
            string linhaVazia;
            int numeroDeQuadros;
            int numeroDeAdubagens;

            getline(arquivoEntrada, linhaVazia);
            arquivoEntrada >> numeroDeQuadros;
            arquivoEntrada.ignore();
            getline(arquivoEntrada, linhaVazia);

            for(int i = 0; i < numeroDeQuadros; i++)
            {
                Planta novoQuadro;

                getline(arquivoEntrada, novoQuadro.nome);
                getline(arquivoEntrada, novoQuadro.tipo);
                getline(arquivoEntrada, novoQuadro.data);
                arquivoEntrada >> novoQuadro.quantidade;
                arquivoEntrada >> numeroDeAdubagens;
                arquivoEntrada.ignore();

                novoQuadro.adubagens.resize(numeroDeAdubagens);

                for(auto& adubagem : novoQuadro.adubagens)
                {
                    getline(arquivoEntrada, adubagem.tipoDeAdubo);
                    getline(arquivoEntrada, adubagem.dataDeAdubagem);
                }

                getline(arquivoEntrada, novoQuadro.imagem);
                plantas.push_back(novoQuadro);
            }

            Planta::ordenarPorData(plantas);
            arquivoEntrada.close();
        }
        else
        {
            wcout << L"Não há registros de quadros. Criando um novo arquivo de registros" << endl
                  << endl;
        }
    }


    void salvarViveiros(const vector<Viveiro>& viveiros)
    {
        verificarPastaData();

        ofstream arquivoSaida("../data/nursery_data.txt");

        if(arquivoSaida.is_open())
        {
            arquivoSaida << !viveiros.empty() << endl
                         << Viveiro::checarCanteiros(viveiros) << endl
                         << viveiros.size() << endl
                         << endl;

            for(const auto& viveiro : viveiros)
            {
                arquivoSaida << viveiro.nome << endl
                             << viveiro.canteiros.size() << endl;

                for(const auto& canteiro : viveiro.canteiros)
                {
                    arquivoSaida << canteiro.nome << endl
                                 << canteiro.tipo << endl
                                 << canteiro.data << endl
                                 << canteiro.qntd << endl
                                 << canteiro.adubagens.size() << endl;

                    for(const auto& adubagem : canteiro.adubagens)
                    {
                        arquivoSaida << adubagem.tipoDeAdubo << endl
                                     << adubagem.dataDeAdubagem << endl;
                    }
                }
            }

            arquivoSaida.close();
        }
        else cout << "Erro ao abrir arquivos de salvamento!" << endl << endl;
    }


    void carregarViveiros(vector<Viveiro>& viveiros)
    {
        verificarPastaData();

        ifstream arquivoEntrada("../data/nursery_data.txt");

        if(arquivoEntrada.is_open())
        {
            string linhaVazia;
            int numeroDeViveiros;
            int numeroDeCanteiros;
            int numeroDeAdubagens;

            getline(arquivoEntrada, linhaVazia);
            getline(arquivoEntrada, linhaVazia);
            arquivoEntrada >> numeroDeViveiros;
            arquivoEntrada.ignore();
            getline(arquivoEntrada, linhaVazia);

            for(int i = 0; i < numeroDeViveiros; i++)
            {
                Viveiro novoViveiro;

                getline(arquivoEntrada, novoViveiro.nome);
                arquivoEntrada >> numeroDeCanteiros;
                arquivoEntrada.ignore();

                for(int j = 0; j < numeroDeCanteiros; j++)
                {
                    Canteiro novoCanteiro;

                    getline(arquivoEntrada, novoCanteiro.nome);
                    getline(arquivoEntrada, novoCanteiro.tipo);
                    getline(arquivoEntrada, novoCanteiro.data);
                    arquivoEntrada >> novoCanteiro.qntd;
                    arquivoEntrada >> numeroDeAdubagens;
                    arquivoEntrada.ignore();

                    novoCanteiro.adubagens.resize(numeroDeAdubagens);

                    for(auto& adubagem : novoCanteiro.adubagens)
                    {
                        getline(arquivoEntrada, adubagem.tipoDeAdubo);
                        getline(arquivoEntrada, adubagem.dataDeAdubagem);
                    }

                    novoViveiro.canteiros.push_back(novoCanteiro);
                }

                Canteiro::ordenarPorData(novoViveiro.canteiros);
                viveiros.push_back(novoViveiro);
            }

            arquivoEntrada.close();
        }
        else
        {
            wcout << L"Não há registros de viveiros. Criando um novo arquivo de registros" << endl
                  << endl;
        }
    }


    void salvarListaClientes(const vector<Cliente>& clientes)
    {
        verificarPastaData();

        ofstream arquivoSaida("../data/clients_data.txt");

        if(arquivoSaida.is_open())
        {
            arquivoSaida << !clientes.empty() << endl
                         << clientes.size() << endl
                         << endl;

            for(int i = 0; i < clientes.size(); i++)
            {
                arquivoSaida << clientes[i].nome << endl
                             << clientes[i].contato << endl
                             << clientes[i].divida << endl
                             << clientes[i].vendas.size() << endl;

                if(i < clientes.size() - 1)
                {
                    arquivoSaida << endl;
                }
            }

            arquivoSaida.close();
        }
        else cout << "Erro ao abrir arquivos de salvamento!" << endl;
    }


    void carregarListaClientes(vector<Cliente>& clientes)
    {
        verificarPastaData();

        ifstream arquivoEntrada("../data/clients_data.txt");

        if(arquivoEntrada.is_open())
        {
            string linhaVazia;
            int numeroDeClientes;
            int numeroDeVendas;

            getline(arquivoEntrada, linhaVazia);
            arquivoEntrada >> numeroDeClientes;
            arquivoEntrada.ignore();
            getline(arquivoEntrada, linhaVazia);

            clientes.resize(numeroDeClientes);

            for(int i = 0; i < numeroDeClientes; i++)
            {
                getline(arquivoEntrada, clientes[i].nome);
                getline(arquivoEntrada, clientes[i].contato);
                arquivoEntrada >> clientes[i].divida;
                arquivoEntrada >> numeroDeVendas;
                arquivoEntrada.ignore();

                clientes[i].vendas.resize(numeroDeVendas);

                if(i < numeroDeClientes - 1)
                {
                    getline(arquivoEntrada, linhaVazia);
                }
            }

            arquivoEntrada.close();
        }
        else
        {
            wcout << L"Não há registros de clientes, criando novo registro." << endl
                  << endl;
        }
    }


    void salvarVendas(const vector<Cliente>& clientes)
    {
        verificarPastaData();

        if(!clientes.empty())
        {
            ofstream arquivoSaida("../data/vendas_data.txt");

            if(arquivoSaida.is_open())
            {
                arquivoSaida << Cliente::verificarVendas(clientes) << endl
                             << endl;

                for(const auto& cliente : clientes)
                {
                    for(const auto& venda : cliente.vendas)
                    {
                        arquivoSaida << venda.data << endl
                                     << venda.observacao << endl
                                     << venda.valorGeral << endl
                                     << venda.desconto << endl
                                     << venda.valorPago << endl
                                     << venda.saldoDevedor << endl
                                     << venda.plantasVendidas.size() << endl
                                     << endl;

                        for(const auto& planta : venda.plantasVendidas)
                        {
                            arquivoSaida << planta.nome << endl
                                         << planta.poteUsado << endl
                                         << planta.quantidade << endl
                                         << planta.valor << endl
                                         << endl;
                        }
                    }
                }

                arquivoSaida.close();
            }
        }
    }


    void carregarVendas(vector<Cliente>& clientes)
    {
        verificarPastaData();

        ifstream arquivoEntrada("../data/vendas_data.txt");

        if(!clientes.empty())
        {
            if(arquivoEntrada.is_open())
            {
                string linhaVazia;
                int numeroDePlantas;

                getline(arquivoEntrada, linhaVazia);
                getline(arquivoEntrada, linhaVazia);

                for(auto& cliente : clientes)
                {
                    for(auto& venda : cliente.vendas)
                    {
                        getline(arquivoEntrada, venda.data);
                        getline(arquivoEntrada, venda.observacao);
                        arquivoEntrada >> venda.valorGeral;
                        arquivoEntrada >> venda.desconto;
                        arquivoEntrada >> venda.valorPago;
                        arquivoEntrada >> venda.saldoDevedor;
                        arquivoEntrada >> numeroDePlantas;
                        arquivoEntrada.ignore();
                        getline(arquivoEntrada, linhaVazia);

                        venda.plantasVendidas.resize(numeroDePlantas);

                        for(auto& planta : venda.plantasVendidas)
                        {
                            getline(arquivoEntrada, planta.nome);
                            getline(arquivoEntrada, planta.poteUsado);
                            arquivoEntrada >> planta.quantidade;
                            arquivoEntrada >> planta.valor;
                            arquivoEntrada.ignore();
                            getline(arquivoEntrada, linhaVazia);
                        }
                    }

                    Venda::ordenarPorData(cliente.vendas);
                }

                arquivoEntrada.close();
            }
            else
            {
                for(auto& cliente : clientes)
                {
                    cliente.vendas.clear();
                }

                wcout << L"Não há registros de vendas, criando novo registro." << endl
                      << endl;
            }
        }
    }
}
