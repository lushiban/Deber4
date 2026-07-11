#include <iostream>

class A {
private:
    int* datos;

public:
    A() : datos{new int[5]} {
        std::cout << "A construido" << std::endl;
    }

    virtual ~A() {
        delete[] datos;
        datos = nullptr;
        std::cout << "~A destruido" << std::endl;
    }
};

class B : public A {
private:
    double* valores;

public:
    B() : A{}, valores{new double[3]} {
        std::cout << "B construido" << std::endl;
    }

    ~B() override {
        delete[] valores;
        valores = nullptr;
        std::cout << "~B destruido" << std::endl;
    }
};

class C : public B {
private:
    char* buffer;

public:
    C() : B{}, buffer{new char[10]} {
        std::cout << "C construido" << std::endl;
    }

    ~C() override {
        delete[] buffer;
        buffer = nullptr;
        std::cout << "~C destruido" << std::endl;
    }
};

int main() {
    A* objeto{new C{}};

    std::cout << "---" << std::endl;

    delete objeto;
    objeto = nullptr;

    return 0;
}

/*
a) 

A construido
B construido
C construido
---
~C destruido
~B destruido
~A destruido


b)

objeto, que es A*, apunta al objeto completo C

Objeto C:
A guarda un puntero a un arreglo int[5]
B guarda un puntero a un arreglo double[3]
C guarda un puntero a un arreglo char[10]

Existe el objeto C y los tres arreglos dinamicos


c)

En el caso en el que  ~A fuera virtual, al borrar por A* normalmente, solo
se llamaria ~A(), entonces los arreglos de B y C quedarian sin liberar. Ademas,
borrar un objeto derivado de esta forma tiende produce comportamiento indefinido


d)

Se construye en el orden:
A, B C
Se destruye en el orden:
C, B A.
Si se cumple LIFO porque el ultimo nivel que se construye es el primero que se
destruye y luego se van destruyendo las clases base

*/
