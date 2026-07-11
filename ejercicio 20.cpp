#include <iostream>

class Figura {
protected:
    double* coordenadas;

public:
    Figura(int cantidad) : coordenadas{new double[cantidad]} {
    }

    virtual ~Figura() {
        delete[] coordenadas;
        coordenadas = nullptr;
    }
};

class FiguraColor : public Figura {
private:
    int* paleta;

public:
    FiguraColor(int cantidad, int colores)
        : Figura{cantidad}, paleta{new int[colores]} {
    }

    ~FiguraColor() override {
        delete[] paleta;
        paleta = nullptr;
    }
};

class Canvas {
private:
    Figura** figuras;
    int cantidad;

public:
    Canvas() : figuras{new Figura*[10]}, cantidad{0} {
    }

    void agregar(Figura* figura) {
        if (cantidad < 10) {
            figuras[cantidad] = figura;
            cantidad++;
        }
    }

    ~Canvas() {
        for (int i{0}; i < cantidad; i++) {
            delete figuras[i];
            figuras[i] = nullptr;
        }

        delete[] figuras;
        figuras = nullptr;
    }
};

int main() {
    Canvas canvas{};

    canvas.agregar(new FiguraColor{4, 3});
    canvas.agregar(new FiguraColor{6, 5});

    Figura* figura{new FiguraColor{2, 2}};

    delete figura;
    figura = new FiguraColor{8, 4};

    delete figura;
    figura = nullptr;

    return 0;
}

/*
Problema A - donde:

En el destructor de figura

Que ocurre:

COmo el destructor no es virtual, si se elimina una FiguraColor mediante un
puntero Figura*, el destructor de FiguraColor puede no ejecutarse y la
paleta queda sin liberar

Correccion:

virtual ~Figura() {
    delete[] coordenadas;
    coordenadas = nullptr;
}


Problema B - donde:

En el destructor de Canvas

Que ocurre:

Se libera el arreglo de punteros, pero no los objetos FiguraColor que fueron creados con new

Correccion:

Primero se recorre el arreglo y se hace delete de cada figura, despues se hace delete[] del arreglo de punteros


Problema C - donde:

Cuando se asigna un segundo new al mismo puntero figura

Que ocurre:

Se pierde la direccion del primer objeto y ya no se puede liberar, por lo que se produce memory leak

Correccion:

Se debe hacer delete figura antes de asignarle otro objeto nuevo
*/
