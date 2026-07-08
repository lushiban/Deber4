#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

class Figura {
public:
    virtual double area() const = 0;
    virtual double perimetro() const = 0;
    virtual void imprimir() const = 0;
    virtual ~Figura() = default;
};

class Circulo : public Figura {
private:
    double radio;

public:
    Circulo(double radio) : radio{radio} {
    }

    double area() const override {
        return 3.1416 * radio * radio;
    }

    double perimetro() const override {
        return 2 * 3.1416 * radio;
    }

    void imprimir() const override {
        std::cout << "Circulo    : area = " << area()
                  << "  perimetro = " << perimetro() << std::endl;
    }
};

class Cuadrado : public Figura {
private:
    double lado;

public:
    Cuadrado(double lado) : lado{lado} {
    }

    double area() const override {
        return lado * lado;
    }

    double perimetro() const override {
        return 4 * lado;
    }

    void imprimir() const override {
        std::cout << "Cuadrado   : area=" << area()
                  << "  perimetro=" << perimetro() << std::endl;
    }
};

class TrianguloR : public Figura {
private:
    double cateto1;
    double cateto2;

public:
    TrianguloR(double cateto1, double cateto2)
        : cateto1{cateto1}, cateto2{cateto2} {
    }

    double area() const override {
        return cateto1 * cateto2 / 2;
    }

    double perimetro() const override {
        double hipotenusa{std::sqrt(cateto1 * cateto1 + cateto2 * cateto2)};
        return cateto1 + cateto2 + hipotenusa;
    }

    void imprimir() const override {
        std::cout << "TrianguloR : area=" << area()
                  << "  perimetro=" << perimetro() << std::endl;
    }
};

int main() {
    Figura* figuras[5]{
        new Circulo{5},
        new Cuadrado{5},
        new TrianguloR{3, 4},
        new Circulo{2},
        new Cuadrado{3}
    };

    std::cout << std::fixed << std::setprecision(2);

    for (int i{0}; i < 5; i++) {
        figuras[i]->imprimir();
        delete figuras[i];
        figuras[i] = nullptr;
    }

    return 0;
}
