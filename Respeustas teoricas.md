###### **Preguntas teoría - 1**

**t1.** La diferencia entre polimorfismo estatico y dinamico es que el estatico se usa cuando el método se sabe al momento de compilación a que objeto pertenece, en cambio el dinamico se usa cuando al compilar se tiene la incertidumbre de si el método debe actuar de una u otra forma dependiendo del objeto, y solo se puede saber al momento de ejecución.

**t2.** Porque en C++ no es suficiente el retorno para diferenciar a una función, porque para diferenciar a una funcion con el mismo nombre tiene que cambiar los parámetros que recibe

**t3.** La sobreescritura es una modificación adaptándola a lo que necesite o el comportamiento que requiera de un método heredado de una clase padre a una hija; y la sobrecarga es el uso del mismo nombre de una clase y definir diferentes casos de parámetros que este pueda recibir





###### **Sección 1**



**Ej1:**

**a)** 

Entero: 42

Double: 3.14

Texto: hola

Suma: 7

**b)** Tiene 4 versiones de imprimir(), la diferencia es el tipo de parámetro que recibe cada funcion

**c)** Al momento de compilar, cuando ve que el argumento que esta recibiendo, y luego compara o mira la función que acepta ese tipo

d)



void imprimir(bool b) {

if (b) {

std::cout << "Verdadero" << std::endl;

} else {

std::cout << "Falso" << std::endl;

}

}



En realidad, imprimir("hola") no sería ambiguo, "hola" se convierte como directamente a bool, por lo que llamaría a imprimir(bool) y mostraría Verdadero, y para usar la versión que tiene string se debe escribir imprimir(std::string("hola"))





**Ej2:**

**a)**

Forma::dibujar

Circulo::dibujar

Forma::dibujar

Forma::dibujar



**b)**



Forma::dibujar

Circulo::dibujar

Forma::dibujar

Circulo::dibujar



La única llamada que cambia es la 4 porque el puntero es de tipo Forma\*, pero el objeto real es un Circulo y las llamadas 1, 2 y 3 no cambian.



**c)** Sin virtual las llamadas 3 y 4 utilizan el tipo del puntero, que es Forma\*, por lo que ambas llaman Forma::dibujar(); en cambio con virtual, el programa revisa el tipo real del objeto. La llamada 3 apunta a una Forma y la llamada 4 apunta a un Circulo



**d)** Sin virtual se utiliza binding estático, porque la función se escoge al compilar, con virtual se utiliza binding dinámico en las llamadas que se hacen mediante el puntero, porque la función se escoge durante la ejecución





























