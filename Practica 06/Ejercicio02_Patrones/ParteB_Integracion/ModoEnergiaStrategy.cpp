#include "ModoEnergiaStrategy.h"
#include <iostream>

using namespace std;

string AltoRendimiento::nombreModo() const {
    return "Alto Rendimiento";
}

string AltoRendimiento::detalleConfiguracion() const {
    return "CPU al 100%, brillo maximo y 5G activo.";
}

int AltoRendimiento::consumoPorSegundo() const {
    return 3;
}

void AltoRendimiento::aplicarConfiguracion(const string& usuario) const {
    cout << "    Modo " << nombreModo() << " para " << usuario
         << ": " << detalleConfiguracion()
         << " Consumo: " << consumoPorSegundo() << "%/s.\n";
}

string RendimientoEquilibrado::nombreModo() const {
    return "Rendimiento Equilibrado";
}

string RendimientoEquilibrado::detalleConfiguracion() const {
    return "CPU optimizada, brillo medio y segundo plano limitado.";
}

int RendimientoEquilibrado::consumoPorSegundo() const {
    return 2;
}

void RendimientoEquilibrado::aplicarConfiguracion(const string& usuario) const {
    cout << "    Modo " << nombreModo() << " para " << usuario
         << ": " << detalleConfiguracion()
         << " Consumo: " << consumoPorSegundo() << "%/s.\n";
}

string FuncionesBasicas::nombreModo() const {
    return "Funciones Basicas";
}

string FuncionesBasicas::detalleConfiguracion() const {
    return "Ahorro extremo, solo llamadas, SMS y pantalla oscura.";
}

int FuncionesBasicas::consumoPorSegundo() const {
    return 1;
}

void FuncionesBasicas::aplicarConfiguracion(const string& usuario) const {
    cout << "    Modo " << nombreModo() << " para " << usuario
         << ": " << detalleConfiguracion()
         << " Consumo: " << consumoPorSegundo() << "%/s.\n";
}
