
  #include <iostream>
  using namespace std;

  class Figura {
  public:
      virtual string nombre() const { return "Figura"; }
      void describir() const { cout << nombre() << endl; }
  };

  class Rectangulo : public Figura {
  public:
      string nombre() const override { return "Rectangulo"; }
  };

  void porValor(Figura f) {          // por VALOR
      f.describir();
  }

  void porPuntero(Figura* f) {       // por PUNTERO
      f->describir();
  }

  void porReferencia(Figura& f) {    // por REFERENCIA
      f.describir();
  }

  int main() {
      Rectangulo r;
      porValor(r);       // línea 1
      porPuntero(&r);    // línea 2
      porReferencia(r);  // línea 3
      return 0;
  }

/*
a) Escribe la salida de cada línea SIN ejecutar.
   Línea 1: Figura  Línea 2: Rectangulo  Línea 3: Rectangulo

b) ¿En cuál(es) líneas ocurre slicing? ¿Por qué?
Ocurre en la línea 1 porque el objeto se envía por valor
solo se copia la parte de Figura y se pierde la parte de Rectangulo

c) ¿Cuál es la diferencia entre línea 2 y línea 3? ¿Cuándo preferirías usar referencia sobre puntero?
La línea 2 utiliza un puntero y la línea 3 utiliza una referencia.

Se prefiere una referencia cuando el objeto debe existir 
y no puede ser nullptr


d) Modifica la llamada de línea 1 para que NO produzca
   slicing. Escribe la nueva firma de porValor().
   
void porValor(const Figura& f) {
	f.describir();
}

Al recibir una referencia, ya no se copia el objeto y no ocurre slicing.
*/
