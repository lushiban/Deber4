#include <iostream>
#include <string>

class Animal {
protected:
    std::string nombre;

public:
    Animal(std::string nombre) : nombre{nombre} {
    }

    virtual std::string sonido() const = 0;
    virtual std::string especie() const = 0;

    virtual void describir() const {
        std::cout << "[" << especie() << "] "
                  << nombre << " dice: "
                  << sonido() << std::endl;
    }

    virtual ~Animal() = default;
};

class Leon : public Animal {
public:
    Leon(std::string nombre) : Animal{nombre} {
    }

    std::string sonido() const override {
        return "Roar";
    }

    std::string especie() const override {
        return "Felino";
    }
};

class Aguila : public Animal {
public:
    Aguila(std::string nombre) : Animal{nombre} {
    }

    std::string sonido() const override {
        return "Squak";
    }

    std::string especie() const override {
        return "Ave";
    }
};

class Serpiente : public Animal {
public:
    Serpiente(std::string nombre) : Animal{nombre} {
    }

    std::string sonido() const override {
        return "Ssss";
    }

    std::string especie() const override {
        return "Reptil";
    }
};

class Zoologico {
private:
    Animal** animales;
    int capacidad;
    int cantidad;

public:
    Zoologico(int capacidad)
        : animales{new Animal*[capacidad]},
          capacidad{capacidad}, cantidad{0} {
    }

    ~Zoologico() {
        for (int i{0}; i < cantidad; i++) {
            delete animales[i];
            animales[i] = nullptr;
        }

        delete[] animales;
        animales = nullptr;
    }

    void agregar(Animal* animal) {
        if (cantidad < capacidad) {
            animales[cantidad] = animal;
            cantidad++;
        }
    }

    void listar() const {
        for (int i{0}; i < cantidad; i++) {
            animales[i]->describir();
        }
    }

    int contarEspecie(std::string especieBuscada) const {
        int contador{0};

        for (int i{0}; i < cantidad; i++) {
            if (animales[i]->especie() == especieBuscada) {
                contador++;
            }
        }

        return contador;
    }
};

int main() {
    Zoologico zoologico{5};

    zoologico.agregar(new Leon{"Simba"});
    zoologico.agregar(new Aguila{"Zeus"});
    zoologico.agregar(new Leon{"Nala"});
    zoologico.agregar(new Serpiente{"Kaa"});
    zoologico.listar();

    std::cout << "Felinos: "
              << zoologico.contarEspecie("Felino")
              << std::endl;

    return 0;
}
