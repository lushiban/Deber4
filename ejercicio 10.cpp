#include <iostream>
#include <string>

class Empleado {
protected:
    std::string nombre;

public:
    Empleado(std::string nombre) : nombre{nombre} {
    }

    virtual void trabajar() {
        std::cout << nombre << " realiza su trabajo." << std::endl;
    }

    virtual ~Empleado() = default;
};

class Programador : public Empleado {
private:
    std::string lenguaje;

public:
    Programador(std::string nombre, std::string lenguaje)
        : Empleado{nombre}, lenguaje{lenguaje} {
    }

    void trabajar() override {
        escribirCodigo();
    }

    void escribirCodigo() {
        std::cout << nombre << " escribe codigo en "
                  << lenguaje << std::endl;
    }
};

class Disenador : public Empleado {
private:
    std::string herramienta;

public:
    Disenador(std::string nombre, std::string herramienta)
        : Empleado{nombre}, herramienta{herramienta} {
    }

    void trabajar() override {
        crearMockup();
    }

    void crearMockup() {
        std::cout << nombre << " crea mockup en "
                  << herramienta << std::endl;
    }
};

class Gerente : public Empleado {
private:
    std::string departamento;

public:
    Gerente(std::string nombre, std::string departamento)
        : Empleado{nombre}, departamento{departamento} {
    }
};

void asignarTarea(Empleado* empleado);

int main() {
    Empleado* empleados[3]{
        new Programador{"Matias", "C++"},
        new Disenador{"Dario", "Figma"},
        new Gerente{"Fernando", "Ventas"}
    };

    for (int i{0}; i < 3; i++) {
        asignarTarea(empleados[i]);
    }

    for (int i{0}; i < 3; i++) {
        delete empleados[i];
        empleados[i] = nullptr;
    }

    return 0;
}

void asignarTarea(Empleado* empleado) {
    Programador* programador{dynamic_cast<Programador*>(empleado)};

    if (programador != nullptr) {
        programador->escribirCodigo();
        return;
    }

    Disenador* disenador{dynamic_cast<Disenador*>(empleado)};

    if (disenador != nullptr) {
        disenador->crearMockup();
        return;
    }

    std::cout << "Tarea generica." << std::endl;
}
