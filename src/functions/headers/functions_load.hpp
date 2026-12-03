#ifndef FUNCTIONS_LOAD_HPP
#define FUNCTIONS_LOAD_HPP

#include <filesystem>

#include "../../classes_objects/headers/Planta.hpp"
#include "../../classes_objects/headers/Viveiro.hpp"
#include "../../classes_objects/headers/Cliente.hpp"

namespace fs = std::filesystem;

namespace funcArquivo
{
    void verificarPastaData();

    fs::path verificarPastaImagens();

    std::string selecionarECopiarImagem();

    bool abrirImagem(const std::string&);

    void apagarImagem(const std::string&);

    void salvarQuadro(const std::vector<Planta>&);

    void carregarQuadro(std::vector<Planta>&);

    void salvarViveiros(const std::vector<Viveiro>&);

    void carregarViveiros(std::vector<Viveiro>&);

    void salvarListaClientes(const std::vector<Cliente>&);

    void salvarVendas(const std::vector<Cliente>&);

    void carregarListaClientes(std::vector<Cliente>&);

    void carregarVendas(std::vector<Cliente>&);
}

#endif
