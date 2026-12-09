#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Interfaz Observador
class Observador {
public:
    virtual ~Observador() = default;
    virtual void actualizar(int porcentajeBateria) = 0;
};

// Sujeto Observable (Subject)
class Bateria {
private:
    int porcentaje = 100;
    vector<Observador*> observadores;

    void notificarObservadores() {
        for (Observador* observador : observadores) {
            observador->actualizar(porcentaje);
        }
    }

public:
    void suscribirObservador(Observador* observador) {
        if (observador == nullptr) {
            return;
        }
        auto it = find(observadores.begin(), observadores.end(), observador);
        if (it == observadores.end()) {
            observadores.push_back(observador);
        }
    }

    void desuscribirObservador(Observador* observador) {
        observadores.erase(
            remove(observadores.begin(), observadores.end(), observador),
            observadores.end()
        );
    }

    void setPorcentaje(int nuevoPorcentaje) {
        if (nuevoPorcentaje < 0) nuevoPorcentaje = 0;
        if (nuevoPorcentaje > 100) nuevoPorcentaje = 100;

        porcentaje = nuevoPorcentaje;
        cout << "Bateria actualizada a " << porcentaje << "%\n";
        notificarObservadores();
    }

    int getPorcentaje() const {
        return porcentaje;
    }
};

// Observador concreto 1: Usuario
class Usuario : public Observador {
private:
    string nombre;

public:
    explicit Usuario(const string& nombre) : nombre(nombre) {}

    void actualizar(int porcentajeBateria) override {
        cout << "  Usuario " << nombre << ": bateria al " << porcentajeBateria << "%. ";
        if (porcentajeBateria >= 50) {
            cout << "Nivel optimo para alto rendimiento.\n";
        } else if (porcentajeBateria >= 20) {
            cout << "Conviene usar rendimiento equilibrado.\n";
        } else {
            cout << "Bateria critica, activar ahorro extremo.\n";
        }
    }
};

// Observador concreto 2: Registro de auditoria
class RegistroEnergia : public Observador {
public:
    void actualizar(int porcentajeBateria) override {
        if (porcentajeBateria < 20) {
            cout << "  RegistroEnergia: alerta de nivel critico en " << porcentajeBateria << "%.\n";
        } else {
            cout << "  RegistroEnergia: lectura registrada en " << porcentajeBateria << "%.\n";
        }
    }
};

// Observador concreto 3: Indicador LED
class IndicadorLed : public Observador {
public:
    void actualizar(int porcentajeBateria) override {
        string color = "rojo parpadeante";
        if (porcentajeBateria >= 50) {
            color = "verde";
        } else if (porcentajeBateria >= 20) {
            color = "amarillo";
        }
        cout << "  IndicadorLed: color " << color << ".\n";
    }
};

int main() {
    Bateria bateria;
    Usuario usuario("Johan (Admin)");
    RegistroEnergia registro;
    IndicadorLed led;

    bateria.suscribirObservador(&usuario);
    bateria.suscribirObservador(&registro);
    bateria.suscribirObservador(&led);

    bateria.setPorcentaje(80);
    cout << '\n';

    bateria.setPorcentaje(35);
    cout << '\n';

    bateria.setPorcentaje(15);
    cout << '\n';

    cout << "Se desuscribe IndicadorLed.\n\n";
    bateria.desuscribirObservador(&led);

    bateria.setPorcentaje(65);
    return 0;
}
