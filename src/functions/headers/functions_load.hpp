#ifndef FUNCTIONS_LOAD_HPP
#define FUNCTIONS_LOAD_HPP

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <ctime>

#include <fstream>
#include <filesystem>

#include "../../classes_objects/headers/Planta.hpp"
#include "../../classes_objects/headers/Cliente.hpp"


namespace fs = std::filesystem;

namespace funcFile
{
    void verificarPastaData();

    fs::path verificarPastaImagens();

    std::string selecionarECopiarImagem();

    bool abrirImagem(const std::string&);

    void apagarImagem(const std::string&);

    void salvarQuadro(std::vector<Planta>&, bool&, int&);

    void carregarQuadro(std::vector<Planta>&, bool&, int&);

    void salvarListaClientes(std::vector<Cliente>&, bool&, int&);

    void salvarVendas(std::vector<Cliente>&, bool&, bool&);

    void carregarListaClientes(std::vector<Cliente>&, bool&, int&);

    void carregarVendas(std::vector<Cliente>&, bool&, bool&);
}

#endif