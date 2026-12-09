#pragma once

class Observador {
public:
    virtual ~Observador() = default;
    virtual void actualizar(int porcentajeBateria) = 0;
};
