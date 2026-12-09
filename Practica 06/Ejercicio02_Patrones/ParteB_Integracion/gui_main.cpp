#include "VentanaBateria.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    VentanaBateria ventana;
    ventana.show();
    return app.exec();
}
