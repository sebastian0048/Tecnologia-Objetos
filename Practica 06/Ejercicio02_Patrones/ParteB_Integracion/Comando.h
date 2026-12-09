#pragma once

#include "Bateria.h"
#include "ModoEnergiaStrategy.h"
#include "Usuario.h"

class Comando {
public:
    virtual ~Comando() = default;
    virtual void ejecutar() = 0;
};

class CambiarNivelBateriaCommand : public Comando {
private:
    Bateria& bateria;
    int nuevoNivel;

public:
    CambiarNivelBateriaCommand(Bateria& bateria, int nuevoNivel);
    void ejecutar() override;
};

class CambiarModoEnergiaCommand : public Comando {
private:
    Usuario& usuario;
    ModoEnergiaStrategy* modoForzado;

public:
    CambiarModoEnergiaCommand(Usuario& usuario, ModoEnergiaStrategy* modoForzado);
    ~CambiarModoEnergiaCommand() override;
    CambiarModoEnergiaCommand(const CambiarModoEnergiaCommand&) = delete;
    CambiarModoEnergiaCommand& operator=(const CambiarModoEnergiaCommand&) = delete;
    void ejecutar() override;
};

class ActivarModoAutomaticoCommand : public Comando {
private:
    Usuario& usuario;
    Bateria& bateria;

public:
    ActivarModoAutomaticoCommand(Usuario& usuario, Bateria& bateria);
    void ejecutar() override;
};
