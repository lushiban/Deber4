#include <iostream>
#include <string>

class Vehiculo {
protected:
    std::string marca;

public:
    Vehiculo(std::string marca) : marca{marca} {
    }

    virtual void describir() {
        std::cout << "Vehiculo de marca " << marca << std::endl;
    }

    virtual ~Vehiculo() = default;
};

class Auto : public Vehiculo {
private:
    int puertas;

public:
    Auto(std::string marca, int puertas)
        : Vehiculo{marca}, puertas{puertas} {
    }

    void describir() override {
        std::cout << "Auto " << marca << " de "
                  << puertas << " puertas" << std::endl;
    }

    void abrirMaletero() {
        std::cout << "Maletero abierto" << std::endl;
    }
};

class Camion : public Vehiculo {
private:
    double toneladas;

public:
    Camion(std::string marca, double toneladas)
        : Vehiculo{marca}, toneladas{toneladas} {
    }

    void describir() override {
        std::cout << "Camion " << marca << " de "
                  << toneladas << " toneladas" << std::endl;
    }

    void cargarMercancia() {
        std::cout << "Mercancia cargada" << std::endl;
    }
};

int main() {
    Auto* auto1{new Auto{"Chevrolet", 4}};

    auto1->describir();
    auto1->abrirMaletero();

    Vehiculo* vehiculo{auto1};
    vehiculo->describir();

    /*
	vehiculo->abrirMaletero();
    No compila porque Vehiculo no tiene el metodo abrirMaletero()
    A traves del puntero base solo se accede a los metodos de Vehiculo
	*/
    delete vehiculo;
    vehiculo = nullptr;
    auto1 = nullptr;

    Vehiculo* vehiculos[2]{
        new Auto{"Mazda", 4},
        new Camion{"Hino", 12.5}
    };

    for (int i{0}; i < 2; i++) {
        vehiculos[i]->describir();
    }

    for (int i{0}; i < 2; i++) {
        delete vehiculos[i];
        vehiculos[i] = nullptr;
    }

    return 0;
}

/*
En el arreglo, la primera llamada llega a Auto::describir() y la segunda
llega a Camion::describir(), porque describir() es virtual.
*/
