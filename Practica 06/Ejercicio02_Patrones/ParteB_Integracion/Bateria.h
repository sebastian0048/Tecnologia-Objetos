#pragma once

#include "Observador.h"
#include <vector>

class Bateria {
private:
    int porcentaje;
    std::vector<Observador*> observadores;

    void notificarObservadores();

public:
    Bateria();
    void suscribirObservador(Observador* observador);
    void desuscribirObservador(Observador* observador);
    void setPorcentaje(int nuevoPorcentaje);
    int getPorcentaje() const;
};
