#include <iostream>
#include <iomanip>
#include <string>

class MedioPago {
public:
    virtual void procesar(double monto) = 0;
    virtual bool verificarPago() const = 0;
    virtual void imprimirComprobante() const = 0;
    virtual ~MedioPago() = default;
};

class TarjetaCredito : public MedioPago {
private:
    std::string ultimosDigitos;
    double monto;
    bool aprobado;

public:
    TarjetaCredito(std::string ultimosDigitos)
        : ultimosDigitos{ultimosDigitos}, monto{0}, aprobado{false} {
    }

    void procesar(double monto) override {
        this->monto = monto;
        aprobado = monto > 0;
        std::cout << "[Tarjeta] Procesando $" << monto << "... ";
    }

    bool verificarPago() const override {
        return aprobado;
    }

    void imprimirComprobante() const override {
        std::cout << "Comprobante: TC-----" << ultimosDigitos
                  << " $" << monto << std::endl;
    }
};

class TransferenciaBancaria : public MedioPago {
private:
    std::string codigo;
    double monto;
    bool aprobado;

public:
    TransferenciaBancaria(std::string codigo)
        : codigo{codigo}, monto{0}, aprobado{false} {
    }

    void procesar(double monto) override {
        this->monto = monto;
        aprobado = monto > 0;
        std::cout << "[Transferencia] Procesando $" << monto << "... ";
    }

    bool verificarPago() const override {
        return aprobado;
    }

    void imprimirComprobante() const override {
        std::cout << "Comprobante: TR-" << codigo
                  << " $" << monto << std::endl;
    }
};

class PagoEfectivo : public MedioPago {
private:
    std::string codigo;
    double monto;
    bool aprobado;

public:
    PagoEfectivo(std::string codigo)
        : codigo{codigo}, monto{0}, aprobado{false} {
    }

    void procesar(double monto) override {
        this->monto = monto;
        aprobado = monto > 0;
        std::cout << "[Efectivo] Procesando $" << monto << "... ";
    }

    bool verificarPago() const override {
        return aprobado;
    }

    void imprimirComprobante() const override {
        std::cout << "Comprobante: EF-" << codigo
                  << " $" << monto << std::endl;
    }
};

int main() {
    MedioPago* medios[3]{
        new TarjetaCredito{"1234"},
        new TransferenciaBancaria{"001"},
        new PagoEfectivo{"001"}
    };

    double montos[3]{150, 500, 20};

    std::cout << std::fixed << std::setprecision(2);

    for (int i{0}; i < 3; i++) {
        medios[i]->procesar(montos[i]);

        if (medios[i]->verificarPago()) {
            std::cout << "Aprobado." << std::endl;
        } else {
            std::cout << "Rechazado." << std::endl;
        }

        medios[i]->imprimirComprobante();
    }

    for (int i{0}; i < 3; i++) {
        delete medios[i];
        medios[i] = nullptr;
    }

    return 0;
}

/*
d)

La ventaja es que la interfaz permite agregar otro medio de pago creando una nueva clase
que herede de MedioPago, Y ya no se deben modificar las clases anteriores ni
el ciclo que procesa los pagos.
*/
