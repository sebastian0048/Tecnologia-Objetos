#include "PanelControl.h"

using namespace std;

PanelControl::~PanelControl() {
    delete comando;
}

void PanelControl::setComando(Comando* nuevoComando) {
    if (comando != nuevoComando) {
        delete comando;
        comando = nuevoComando;
    }
}

void PanelControl::presionarBotonCambiar() {
    if (comando != nullptr) {
        comando->ejecutar();
    }
}
