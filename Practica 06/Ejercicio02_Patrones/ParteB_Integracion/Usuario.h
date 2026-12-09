#pragma once

#include "ModoEnergiaStrategy.h"
#include "Observador.h"
#include <string>

class Usuario : public Observador {
private:
    std::string nombre;
    ModoEnergiaStrategy* estrategiaActual;
    bool modoManual;

public:
    explicit Usuario(const std::string& nombre);
    ~Usuario() override;
    Usuario(const Usuario&) = delete;
    Usuario& operator=(const Usuario&) = delete;
    void setEstrategia(ModoEnergiaStrategy* nuevaEstrategia);
    void activarModoAutomatico(int porcentajeBateria);
    void actualizar(int porcentajeBateria) override;
    std::string getNombre() const;
    std::string getNombreModoActual() const;
    std::string getDetalleModoActual() const;
    int getConsumoPorSegundo() const;
    bool esModoManual() const;
};

class RegistroEnergia : public Observador {
private:
    std::string ultimoMensaje;

public:
    void actualizar(int porcentajeBateria) override;
    std::string getUltimoMensaje() const;
};
