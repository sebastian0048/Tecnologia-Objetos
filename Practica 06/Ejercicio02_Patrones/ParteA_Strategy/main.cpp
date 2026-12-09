#include <iostream>
#include <string>

using namespace std;

// Interfaz Strategy
class ModoEnergiaStrategy {
public:
    virtual ~ModoEnergiaStrategy() = default;
    virtual void aplicarConfiguracion(const string& usuario) const = 0;
};

// Estrategia 1: 50% para arriba
class AltoRendimiento : public ModoEnergiaStrategy {
public:
    void aplicarConfiguracion(const string& usuario) const override {
        cout << "  [ALTO RENDIMIENTO] (" << usuario
             << "): CPU al 100%, brillo maximo y 5G activo.\n";
    }
};

// Estrategia 2: Entre 20% y 49%
class RendimientoEquilibrado : public ModoEnergiaStrategy {
public:
    void aplicarConfiguracion(const string& usuario) const override {
        cout << "  [RENDIMIENTO EQUILIBRADO] (" << usuario
             << "): CPU optimizada, brillo medio y segundo plano limitado.\n";
    }
};

// Estrategia 3: Debajo de 20%
class FuncionesBasicas : public ModoEnergiaStrategy {
public:
    void aplicarConfiguracion(const string& usuario) const override {
        cout << "  [FUNCIONES BASICAS] (" << usuario
             << "): Ahorro extremo. Solo llamadas, SMS y pantalla oscura.\n";
    }
};

// Contexto que usa e intercambia estrategias en ejecucion
class Usuario {
private:
    string nombre;
    ModoEnergiaStrategy* estrategiaActual;

public:
    Usuario(const string& nombre, ModoEnergiaStrategy* estrategiaInicial)
        : nombre(nombre), estrategiaActual(estrategiaInicial) {}

    void setEstrategia(ModoEnergiaStrategy* nuevaEstrategia) {
        if (nuevaEstrategia != nullptr) {
            estrategiaActual = nuevaEstrategia;
        }
    }

    void aplicarModoActual() const {
        if (estrategiaActual != nullptr) {
            cout << "Usuario " << nombre << " aplica su configuracion de energia:\n";
            estrategiaActual->aplicarConfiguracion(nombre);
        }
    }
};

int main() {
    AltoRendimiento alto;
    RendimientoEquilibrado equilibrado;
    FuncionesBasicas basicas;

    Usuario usuario("Johan (Admin)", &alto);

    usuario.aplicarModoActual();
    cout << '\n';

    usuario.setEstrategia(&equilibrado);
    usuario.aplicarModoActual();
    cout << '\n';

    usuario.setEstrategia(&basicas);
    usuario.aplicarModoActual();
    return 0;
}
