#include <iostream>

class A {
public:
    virtual ~A() = default;
};

class B : public A {
};

class C : public A {
};

class D : public B {
};

int main() {
    A* a1{new B{}};
    A* a2{new C{}};
    A* a3{new D{}};

    B* b1{dynamic_cast<B*>(a1)};
    B* b2{dynamic_cast<B*>(a2)};
    B* b3{dynamic_cast<B*>(a3)};
    D* d1{dynamic_cast<D*>(a3)};
    C* c1{dynamic_cast<C*>(a3)};

    std::cout << (b1 ? "OK" : "null") << std::endl;
    std::cout << (b2 ? "OK" : "null") << std::endl;
    std::cout << (b3 ? "OK" : "null") << std::endl;
    std::cout << (d1 ? "OK" : "null") << std::endl;
    std::cout << (c1 ? "OK" : "null") << std::endl;

    delete a1;
    a1 = nullptr;

    delete a2;
    a2 = nullptr;

    delete a3;
    a3 = nullptr;

    return 0;
}

/*
a) 

      A
     / \
    B   C
    |
    D

b) 

Caso 1: OK, porque el objeto real es B
Caso 2: null, porque C no pertenece a la rama de B
Caso 3: OK, porque D tambien es un B
Caso 4: OK, porque el objeto real es D
Caso 5: null, porque D no es un C

Salida:

OK
null
OK
OK
null

c)

El caso 3 funciona porque D hereda de B y B hereda de A; aunque el
puntero sea A*, dynamic_cast revisa el tipo real del objeto, el cual es D
*/
