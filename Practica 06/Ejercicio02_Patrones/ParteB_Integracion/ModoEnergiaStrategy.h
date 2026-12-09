#pragma once

#include <string>

class ModoEnergiaStrategy {
public:
    virtual ~ModoEnergiaStrategy() = default;
    virtual std::string nombreModo() const = 0;
    virtual std::string detalleConfiguracion() const = 0;
    virtual int consumoPorSegundo() const = 0;
    virtual void aplicarConfiguracion(const std::string& usuario) const = 0;
};

class AltoRendimiento : public ModoEnergiaStrategy {
public:
    std::string nombreModo() const override;
    std::string detalleConfiguracion() const override;
    int consumoPorSegundo() const override;
    void aplicarConfiguracion(const std::string& usuario) const override;
};

class RendimientoEquilibrado : public ModoEnergiaStrategy {
public:
    std::string nombreModo() const override;
    std::string detalleConfiguracion() const override;
    int consumoPorSegundo() const override;
    void aplicarConfiguracion(const std::string& usuario) const override;
};

class FuncionesBasicas : public ModoEnergiaStrategy {
public:
    std::string nombreModo() const override;
    std::string detalleConfiguracion() const override;
    int consumoPorSegundo() const override;
    void aplicarConfiguracion(const std::string& usuario) const override;
};
