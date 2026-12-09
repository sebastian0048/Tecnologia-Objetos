#include "Comando.h"
#include <iostream>

using namespace std;

CambiarNivelBateriaCommand::CambiarNivelBateriaCommand(Bateria& bateria, int nuevoNivel)
    : bateria(bateria), nuevoNivel(nuevoNivel) {}

void CambiarNivelBateriaCommand::ejecutar() {
    cout << "Comando: cambiar nivel de bateria a " << nuevoNivel << "%.\n";
    bateria.setPorcentaje(nuevoNivel);
}

CambiarModoEnergiaCommand::CambiarModoEnergiaCommand(Usuario& usuario,
                                                     ModoEnergiaStrategy* modoForzado)
    : usuario(usuario), modoForzado(modoForzado) {}

CambiarModoEnergiaCommand::~CambiarModoEnergiaCommand() {
    delete modoForzado;
}

void CambiarModoEnergiaCommand::ejecutar() {
    cout << "Comando: cambio manual de modo de energia.\n";
    usuario.setEstrategia(modoForzado);
    modoForzado = nullptr;
}

ActivarModoAutomaticoCommand::ActivarModoAutomaticoCommand(Usuario& usuario, Bateria& bateria)
    : usuario(usuario), bateria(bateria) {}

void ActivarModoAutomaticoCommand::ejecutar() {
    cout << "Comando: reactivar seleccion automatica de estrategia.\n";
    usuario.activarModoAutomatico(bateria.getPorcentaje());
}
