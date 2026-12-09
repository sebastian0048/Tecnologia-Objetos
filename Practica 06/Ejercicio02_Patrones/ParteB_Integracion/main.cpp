#include "Bateria.h"
#include "Comando.h"
#include "ModoEnergiaStrategy.h"
#include "PanelControl.h"
#include "Usuario.h"
#include <iostream>

using namespace std;

int main() {
    Bateria bateria;
    Usuario usuario("Johan (Admin)");
    RegistroEnergia registro;

    bateria.suscribirObservador(&usuario);
    bateria.suscribirObservador(&registro);

    PanelControl panel;

    panel.setComando(new CambiarNivelBateriaCommand(bateria, 80));
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(new CambiarNivelBateriaCommand(bateria, 35));
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(new CambiarNivelBateriaCommand(bateria, 15));
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(new CambiarModoEnergiaCommand(usuario, new RendimientoEquilibrado()));
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(new ActivarModoAutomaticoCommand(usuario, bateria));
    panel.presionarBotonCambiar();
    cout << '\n';

    cout << "Se desuscribe RegistroEnergia.\n";
    bateria.desuscribirObservador(&registro);
    panel.setComando(new CambiarNivelBateriaCommand(bateria, 70));
    panel.presionarBotonCambiar();

    return 0;
}
