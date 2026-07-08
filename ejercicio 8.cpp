#include <iostream>

int main() {
    return 0;
}

/*
Fragmento A:

No compila, el error es de compilacion porque Animal es una clase
abstracta y no se puede crear un objeto Animal directamente

Correccion A:
Crear una clase hija que tenga hablar() 

class Perro : public Animal {
public:
	void hablar() override {
    	std::cout << "Guau";
    }
};

Perro perro{};
perro.hablar();


Fragmento B:

No compila
El error es de compilacion porque habla() no tiene la misma
firma que hablar() y por eso no puede usar override.

Correccion B:

void hablar() override {
    std::cout << "Guau";
}


Fragmento C:

Compila pero al hacer delete por un puntero Animal* el comportamiento
se vuelve incorrecto porque el destructor de Animal no es virtual,el destructor
de Perro puede no ejecutarse y el arreglo datos queda sin liberar.

Correccion C:

virtual ~Animal() {
}


Fragmento D:

No compila, el error es en el momento de compilacion porque Circulo 
sigue siendo una clase abstracta al no tener area().

Correccion D:

double area() override {
    return 3.1416 * radio * radio;
}
*/
