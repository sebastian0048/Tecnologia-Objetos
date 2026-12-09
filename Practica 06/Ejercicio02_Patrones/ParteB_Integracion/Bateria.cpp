#include "Bateria.h"
#include <algorithm>
#include <iostream>

using namespace std;

Bateria::Bateria() : porcentaje(100) {}

void Bateria::suscribirObservador(Observador* observador) {
    if (observador == nullptr) {
        return;
    }
    auto it = find(observadores.begin(), observadores.end(), observador);
    if (it == observadores.end()) {
        observadores.push_back(observador);
    }
}

void Bateria::desuscribirObservador(Observador* observador) {
    observadores.erase(
        remove(observadores.begin(), observadores.end(), observador),
        observadores.end()
    );
}

void Bateria::setPorcentaje(int nuevoPorcentaje) {
    if (nuevoPorcentaje < 0) {
        nuevoPorcentaje = 0;
    }
    if (nuevoPorcentaje > 100) {
        nuevoPorcentaje = 100;
    }
    porcentaje = nuevoPorcentaje;
    cout << "Bateria actualizada a " << porcentaje << "%\n";
    notificarObservadores();
}

int Bateria::getPorcentaje() const {
    return porcentaje;
}

void Bateria::notificarObservadores() {
    for (Observador* observador : observadores) {
        observador->actualizar(porcentaje);
    }
}
