#pragma once

#include "Comando.h"

class PanelControl {
private:
    Comando* comando = nullptr;

public:
    PanelControl() = default;
    ~PanelControl();
    PanelControl(const PanelControl&) = delete;
    PanelControl& operator=(const PanelControl&) = delete;
    void setComando(Comando* nuevoComando);
    void presionarBotonCambiar();
};
