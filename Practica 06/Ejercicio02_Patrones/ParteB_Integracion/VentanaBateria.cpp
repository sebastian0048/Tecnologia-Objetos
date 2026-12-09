#include "VentanaBateria.h"
#include "Comando.h"
#include "ModoEnergiaStrategy.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSlider>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

using namespace std;

VentanaBateria::ObservadorVista::ObservadorVista(VentanaBateria& ventana)
    : ventana(ventana) {}

void VentanaBateria::ObservadorVista::actualizar(int porcentajeBateria) {
    ventana.actualizarEstado();
    QString linea = QString("%1% · %2 (%3%/s)")
                        .arg(porcentajeBateria)
                        .arg(QString::fromStdString(ventana.usuario.getNombreModoActual()))
                        .arg(ventana.usuario.getConsumoPorSegundo());
    if (porcentajeBateria < 20) {
        linea += " · Crítica";
    }
    ventana.registrarEvento(linea);
}

VentanaBateria::VentanaBateria(QWidget* parent)
    : QMainWindow(parent),
      usuario("Mateo"),
      observadorVista(*this),
      barraBateria(nullptr),
      etiquetaPorcentaje(nullptr),
      etiquetaAlerta(nullptr),
      etiquetaModoActual(nullptr),
      etiquetaConsumo(nullptr),
      deslizadorNivel(nullptr),
      etiquetaNivelSeleccionado(nullptr),
      botonSimulacion(nullptr),
      registroEventos(nullptr),
      temporizadorDescarga(new QTimer(this)) {
    bateria.suscribirObservador(&usuario);
    bateria.suscribirObservador(&registro);
    bateria.suscribirObservador(&observadorVista);

    temporizadorDescarga->setInterval(1000);
    connect(temporizadorDescarga, &QTimer::timeout, this, &VentanaBateria::procesarTickDescarga);

    setWindowTitle("Gestión de Batería");
    setMinimumSize(640, 420);
    construirInterfaz();
    actualizarEstado();
}

void VentanaBateria::construirInterfaz() {
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(14);

    // Panel superior: bateria y estrategia activa
    auto* tarjetaEstado = new QFrame(central);
    tarjetaEstado->setFrameShape(QFrame::StyledPanel);
    auto* layoutEstado = new QHBoxLayout(tarjetaEstado);
    layoutEstado->setContentsMargins(14, 12, 14, 12);
    layoutEstado->setSpacing(18);

    auto* colBateria = new QVBoxLayout();
    auto* filaPct = new QHBoxLayout();
    etiquetaPorcentaje = new QLabel("100%", tarjetaEstado);
    etiquetaPorcentaje->setStyleSheet("font-size: 28px; font-weight: 700;");
    etiquetaAlerta = new QLabel("Batería baja", tarjetaEstado);
    etiquetaAlerta->setStyleSheet("font-size: 12px; font-weight: 600; color: #DC2626;");
    etiquetaAlerta->setVisible(false);
    filaPct->addWidget(etiquetaPorcentaje);
    filaPct->addWidget(etiquetaAlerta);
    filaPct->addStretch();

    barraBateria = new QProgressBar(tarjetaEstado);
    barraBateria->setRange(0, 100);
    barraBateria->setValue(100);
    barraBateria->setTextVisible(false);
    barraBateria->setFixedHeight(14);

    colBateria->addLayout(filaPct);
    colBateria->addWidget(barraBateria);
    layoutEstado->addLayout(colBateria, 1);

    auto* colModo = new QVBoxLayout();
    etiquetaModoActual = new QLabel(tarjetaEstado);
    etiquetaModoActual->setStyleSheet("font-size: 16px; font-weight: 700;");
    etiquetaConsumo = new QLabel(tarjetaEstado);
    etiquetaConsumo->setStyleSheet("font-size: 12px; color: #64748B;");
    colModo->addWidget(etiquetaModoActual);
    colModo->addWidget(etiquetaConsumo);
    colModo->addStretch();
    layoutEstado->addLayout(colModo, 1);

    layout->addWidget(tarjetaEstado);

    // Simulacion y ajuste de nivel
    auto* filaControl = new QHBoxLayout();
    filaControl->setSpacing(8);
    botonSimulacion = new QPushButton("Iniciar", central);
    auto* botonRecargar = new QPushButton("100%", central);
    deslizadorNivel = new QSlider(Qt::Horizontal, central);
    deslizadorNivel->setRange(0, 100);
    deslizadorNivel->setValue(80);
    etiquetaNivelSeleccionado = new QLabel("80%", central);
    etiquetaNivelSeleccionado->setMinimumWidth(36);
    auto* botonAplicar = new QPushButton("Aplicar", central);

    filaControl->addWidget(botonSimulacion);
    filaControl->addWidget(botonRecargar);
    filaControl->addWidget(deslizadorNivel, 1);
    filaControl->addWidget(etiquetaNivelSeleccionado);
    filaControl->addWidget(botonAplicar);
    layout->addLayout(filaControl);

    // Modos de energia
    auto* filaModos = new QHBoxLayout();
    filaModos->setSpacing(8);
    auto* btnAlto = new QPushButton("Alto · 3%", central);
    auto* btnEquilibrado = new QPushButton("Equilibrado · 2%", central);
    auto* btnBasicas = new QPushButton("Básicas · 1%", central);
    auto* btnAuto = new QPushButton("Auto", central);
    filaModos->addWidget(btnAlto);
    filaModos->addWidget(btnEquilibrado);
    filaModos->addWidget(btnBasicas);
    filaModos->addWidget(btnAuto);
    layout->addLayout(filaModos);

    // Registro compacto
    registroEventos = new QPlainTextEdit(central);
    registroEventos->setReadOnly(true);
    registroEventos->setStyleSheet("font-family: monospace; font-size: 12px;");
    layout->addWidget(registroEventos, 1);

    setCentralWidget(central);

    connect(botonSimulacion, &QPushButton::clicked, this, &VentanaBateria::alternarSimulacion);
    connect(botonRecargar, &QPushButton::clicked, this, [this]() {
        deslizadorNivel->setValue(100);
        aplicarNivelConComando(100);
    });
    connect(deslizadorNivel, &QSlider::valueChanged, this, [this](int valor) {
        etiquetaNivelSeleccionado->setText(QString("%1%").arg(valor));
    });
    connect(botonAplicar, &QPushButton::clicked, this, [this]() {
        aplicarNivelConComando(deslizadorNivel->value());
    });
    connect(btnAlto, &QPushButton::clicked, this, [this]() {
        aplicarModoManualConComando(new AltoRendimiento());
    });
    connect(btnEquilibrado, &QPushButton::clicked, this, [this]() {
        aplicarModoManualConComando(new RendimientoEquilibrado());
    });
    connect(btnBasicas, &QPushButton::clicked, this, [this]() {
        aplicarModoManualConComando(new FuncionesBasicas());
    });
    connect(btnAuto, &QPushButton::clicked, this, &VentanaBateria::activarModoAutomaticoConComando);
}

void VentanaBateria::alternarSimulacion() {
    if (temporizadorDescarga->isActive()) {
        temporizadorDescarga->stop();
        botonSimulacion->setText("Iniciar");
        return;
    }
    if (bateria.getPorcentaje() <= 0) {
        return;
    }
    temporizadorDescarga->start();
    botonSimulacion->setText("Pausar");
}

void VentanaBateria::procesarTickDescarga() {
    int actual = bateria.getPorcentaje();
    if (actual <= 0) {
        temporizadorDescarga->stop();
        botonSimulacion->setText("Iniciar");
        return;
    }
    int siguiente = actual - usuario.getConsumoPorSegundo();
    if (siguiente < 0) {
        siguiente = 0;
    }
    bateria.setPorcentaje(siguiente);
    if (bateria.getPorcentaje() <= 0) {
        temporizadorDescarga->stop();
        botonSimulacion->setText("Iniciar");
    }
}

void VentanaBateria::aplicarNivelConComando(int nivel) {
    panel.setComando(new CambiarNivelBateriaCommand(bateria, nivel));
    panel.presionarBotonCambiar();
}

void VentanaBateria::aplicarModoManualConComando(ModoEnergiaStrategy* estrategia) {
    panel.setComando(new CambiarModoEnergiaCommand(usuario, estrategia));
    panel.presionarBotonCambiar();
    actualizarEstado();
    registrarEvento(
        QString("Manual · %1 (%2%/s)")
            .arg(QString::fromStdString(usuario.getNombreModoActual()))
            .arg(usuario.getConsumoPorSegundo())
    );
}

void VentanaBateria::activarModoAutomaticoConComando() {
    panel.setComando(new ActivarModoAutomaticoCommand(usuario, bateria));
    panel.presionarBotonCambiar();
    actualizarEstado();
    registrarEvento(
        QString("Automático · %1 (%2%/s)")
            .arg(QString::fromStdString(usuario.getNombreModoActual()))
            .arg(usuario.getConsumoPorSegundo())
    );
}

void VentanaBateria::actualizarEstado() {
    int porcentaje = bateria.getPorcentaje();
    etiquetaPorcentaje->setText(QString("%1%").arg(porcentaje));
    etiquetaAlerta->setVisible(porcentaje < 20);
    barraBateria->setValue(porcentaje);
    actualizarEstiloBarra(porcentaje);

    etiquetaModoActual->setText(QString::fromStdString(usuario.getNombreModoActual()));
    QString control = usuario.esModoManual() ? "Manual" : "Automático";
    etiquetaConsumo->setText(
        QString("%1%/s · %2").arg(usuario.getConsumoPorSegundo()).arg(control)
    );
}

void VentanaBateria::actualizarEstiloBarra(int porcentaje) {
    QString color = "#16A34A";
    if (porcentaje < 20) {
        color = "#DC2626";
    } else if (porcentaje < 50) {
        color = "#D97706";
    }
    barraBateria->setStyleSheet(
        QString("QProgressBar { border: 1px solid #CBD5E1; border-radius: 6px; background: #F1F5F9; }"
                "QProgressBar::chunk { background-color: %1; border-radius: 5px; }")
            .arg(color)
    );
}

void VentanaBateria::registrarEvento(const QString& mensaje) {
    registroEventos->appendPlainText(mensaje);
}
