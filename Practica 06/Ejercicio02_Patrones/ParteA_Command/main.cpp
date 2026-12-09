#include <iostream>
#include <string>

using namespace std;

// Interfaz Command
class Comando {
public:
    virtual ~Comando() = default;
    virtual void ejecutar() = 0;
};

// Receiver 1: Bateria
class Bateria {
private:
    int porcentaje = 100;

public:
    void setPorcentaje(int nuevoPorcentaje) {
        if (nuevoPorcentaje < 0) nuevoPorcentaje = 0;
        if (nuevoPorcentaje > 100) nuevoPorcentaje = 100;
        porcentaje = nuevoPorcentaje;
        cout << "  Bateria: nivel actualizado a " << porcentaje << "%.\n";
    }

    void recargarCompleta() {
        porcentaje = 100;
        cout << "  Bateria: recarga completa al " << porcentaje << "%.\n";
    }

    int getPorcentaje() const {
        return porcentaje;
    }
};

// Receiver 2: Usuario
class Usuario {
private:
    string nombre;
    string modoEnergia = "Alto Rendimiento";

public:
    explicit Usuario(const string& nombre) : nombre(nombre) {}

    void cambiarModoEnergia(const string& nuevoModo) {
        modoEnergia = nuevoModo;
        cout << "  Usuario " << nombre << ": modo de energia cambiado a " << modoEnergia << ".\n";
    }
};

// Comando concreto 1: Cambiar el porcentaje de carga de la bateria
class CambiarNivelBateriaCommand : public Comando {
private:
    Bateria& bateria;
    int nuevoNivel;

public:
    CambiarNivelBateriaCommand(Bateria& bateria, int nuevoNivel)
        : bateria(bateria), nuevoNivel(nuevoNivel) {}

    void ejecutar() override {
        cout << "Comando: cambiar nivel de bateria a " << nuevoNivel << "%.\n";
        bateria.setPorcentaje(nuevoNivel);
    }
};

// Comando concreto 2: Cambiar forzosamente el modo de energia de un usuario
class CambiarModoEnergiaCommand : public Comando {
private:
    Usuario& usuario;
    string modoForzado;

public:
    CambiarModoEnergiaCommand(Usuario& usuario, const string& modoForzado)
        : usuario(usuario), modoForzado(modoForzado) {}

    void ejecutar() override {
        cout << "Comando: cambiar modo de energia a " << modoForzado << ".\n";
        usuario.cambiarModoEnergia(modoForzado);
    }
};

// Comando concreto 3: Recargar la bateria al 100%
class RecargarBateriaCommand : public Comando {
private:
    Bateria& bateria;

public:
    explicit RecargarBateriaCommand(Bateria& bateria)
        : bateria(bateria) {}

    void ejecutar() override {
        cout << "Comando: recargar bateria al maximo.\n";
        bateria.recargarCompleta();
    }
};

// Invoker: Panel de control que ejecuta el comando sin conocer sus detalles
class PanelControl {
private:
    Comando* comando = nullptr;

public:
    void setComando(Comando* nuevoComando) {
        comando = nuevoComando;
    }

    void presionarBotonCambiar() {
        if (comando != nullptr) {
            comando->ejecutar();
        }
    }
};

int main() {
    Bateria bateria;
    Usuario usuario("Johan (Admin)");
    PanelControl panel;

    CambiarNivelBateriaCommand cmdNivel(bateria, 35);
    CambiarModoEnergiaCommand cmdModo(usuario, "Rendimiento Equilibrado");
    RecargarBateriaCommand cmdRecarga(bateria);

    panel.setComando(&cmdNivel);
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(&cmdModo);
    panel.presionarBotonCambiar();
    cout << '\n';

    panel.setComando(&cmdRecarga);
    panel.presionarBotonCambiar();
    return 0;
}
