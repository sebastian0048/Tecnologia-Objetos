#include "Usuario.h"
#include <iostream>

using namespace std;

Usuario::Usuario(const string& nombre)
    : nombre(nombre),
      estrategiaActual(new AltoRendimiento()),
      modoManual(false) {}

Usuario::~Usuario() {
    delete estrategiaActual;
}

void Usuario::setEstrategia(ModoEnergiaStrategy* nuevaEstrategia) {
    if (nuevaEstrategia == nullptr) {
        return;
    }
    if (estrategiaActual != nuevaEstrategia) {
        delete estrategiaActual;
        estrategiaActual = nuevaEstrategia;
    }
    modoManual = true;
    cout << "  Usuario " << nombre << ": cambio manual de estrategia aplicado.\n";
    estrategiaActual->aplicarConfiguracion(nombre);
}

void Usuario::activarModoAutomatico(int porcentajeBateria) {
    modoManual = false;
    cout << "  Usuario " << nombre << ": modo automatico reactivado.\n";
    actualizar(porcentajeBateria);
}

void Usuario::actualizar(int porcentajeBateria) {
    cout << "  Usuario " << nombre << ": notificado con bateria al "
         << porcentajeBateria << "%.\n";

    if (!modoManual) {
        delete estrategiaActual;
        if (porcentajeBateria >= 50) {
            estrategiaActual = new AltoRendimiento();
        } else if (porcentajeBateria >= 20) {
            estrategiaActual = new RendimientoEquilibrado();
        } else {
            estrategiaActual = new FuncionesBasicas();
        }
    }

    estrategiaActual->aplicarConfiguracion(nombre);
}

string Usuario::getNombre() const {
    return nombre;
}

string Usuario::getNombreModoActual() const {
    return estrategiaActual ? estrategiaActual->nombreModo() : "Sin modo";
}

string Usuario::getDetalleModoActual() const {
    return estrategiaActual ? estrategiaActual->detalleConfiguracion() : "";
}

int Usuario::getConsumoPorSegundo() const {
    return estrategiaActual ? estrategiaActual->consumoPorSegundo() : 1;
}

bool Usuario::esModoManual() const {
    return modoManual;
}

void RegistroEnergia::actualizar(int porcentajeBateria) {
    if (porcentajeBateria < 20) {
        ultimoMensaje = "Alerta de nivel critico en " + to_string(porcentajeBateria) + "%.";
    } else {
        ultimoMensaje = "Lectura registrada en " + to_string(porcentajeBateria) + "%.";
    }
    cout << "  RegistroEnergia: " << ultimoMensaje << '\n';
}

string RegistroEnergia::getUltimoMensaje() const {
    return ultimoMensaje;
}
