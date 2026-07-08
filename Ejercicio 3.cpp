#include <iostream>

class Animal {
public:
    virtual void hacerSonido() {
        std::cout << "Sonido desconocido." << std::endl;
    }
};

class Perro : public Animal {
public:
    void hacerSonido() override {
        std::cout << "Guau!" << std::endl;
    }
};

class Gato : public Animal {
public:
    void hacerSonido() override {
        std::cout << "Miau!" << std::endl;
    }
};

class Vaca : public Animal {
public:
    void hacerSonido() override {
        std::cout << "Muuu!" << std::endl;
    }
};

class Pato : public Animal {
public:
    void hacerSonido() override {
        std::cout << "Cuac!" << std::endl;
    }
};



int main() {
    Perro perro1{};
    Gato gato{};
    Vaca vaca{};
    Perro perro2{};

    Animal* animales[4]{&perro1, &gato, &vaca, &perro2};

    for (int i{0}; i < 4; i++) {
        animales[i]->hacerSonido();
    }

    return 0;
}

/*
Respuestas

1. 

Se tendria que agregar otra condicion para el pato dentro de emitirSonido()

2.

Solo se crea la clase Pato con su metodo hacerSonido()

3.

Porque Pato tambien hereda de Animal, igual que las otras clases

*/