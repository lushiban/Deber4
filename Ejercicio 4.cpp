#include <iostream>
#include <iomanip>
#include <string>

class Empleado {
protected:
    std::string nombre;
    double salario;


public:
    Empleado(std::string nombre, double salario)
        : nombre{nombre}, salario{salario} {
    }
    virtual ~Empleado() = default;



    std::string obtenerNombre() {
        return nombre;
    }

    virtual std::string obtenerTipo() = 0;
    virtual double calcularPago() = 0;

};

class EmpleadoTC : public Empleado {
	
public:
    EmpleadoTC(std::string nombre, double salario)
        : Empleado{nombre, salario} {
    }

    std::string obtenerTipo() override {
        return "TC";
    }

    double calcularPago() override {
        return salario;
    }
};

class EmpleadoFL : public Empleado {
private:
    double horasTrabajadas;
    double tarifaHora;

public:
    EmpleadoFL(std::string nombre, double horasTrabajadas,
               double tarifaHora)
        : Empleado{nombre, 0},
          horasTrabajadas{horasTrabajadas},
          tarifaHora{tarifaHora} {
    }

    std::string obtenerTipo() override {
        return "FL";
    }

    double calcularPago() override {
        return horasTrabajadas * tarifaHora;
    }
};

void mostrarPago(Empleado* empleado);

int main() {
    EmpleadoTC ana{"Ana", 3500.00};
    EmpleadoFL luis{"Luis", 120, 10.00};

    Empleado* empleado1{&ana};
    Empleado* empleado2{&luis};

    mostrarPago(empleado1);
    mostrarPago(empleado2);

    return 0;
}

void mostrarPago(Empleado* empleado) {
    std::cout << empleado->obtenerNombre()
              << " [" << empleado->obtenerTipo() << "]: $"
              << std::fixed << std::setprecision(2)
              << empleado->calcularPago() << std::endl;
}