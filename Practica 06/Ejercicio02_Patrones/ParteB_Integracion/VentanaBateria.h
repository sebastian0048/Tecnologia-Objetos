#pragma once

#include "Bateria.h"
#include "Observador.h"
#include "PanelControl.h"
#include "Usuario.h"
#include <QMainWindow>

class QLabel;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QSlider;
class QTimer;

class VentanaBateria : public QMainWindow {
    Q_OBJECT

private:
    class ObservadorVista : public Observador {
    private:
        VentanaBateria& ventana;

    public:
        explicit ObservadorVista(VentanaBateria& ventana);
        void actualizar(int porcentajeBateria) override;
    };

    Bateria bateria;
    Usuario usuario;
    RegistroEnergia registro;
    PanelControl panel;
    ObservadorVista observadorVista;

    QProgressBar* barraBateria;
    QLabel* etiquetaPorcentaje;
    QLabel* etiquetaAlerta;
    QLabel* etiquetaModoActual;
    QLabel* etiquetaConsumo;
    QSlider* deslizadorNivel;
    QLabel* etiquetaNivelSeleccionado;
    QPushButton* botonSimulacion;
    QPlainTextEdit* registroEventos;
    QTimer* temporizadorDescarga;

    void construirInterfaz();
    void aplicarNivelConComando(int nivel);
    void aplicarModoManualConComando(ModoEnergiaStrategy* estrategia);
    void activarModoAutomaticoConComando();
    void alternarSimulacion();
    void procesarTickDescarga();
    void actualizarEstado();
    void actualizarEstiloBarra(int porcentaje);
    void registrarEvento(const QString& mensaje);

public:
    explicit VentanaBateria(QWidget* parent = nullptr);
};
