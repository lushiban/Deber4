#include <iostream>
#include <string>
class Notificacion {
  public:
      string mensaje;
      Notificacion(string m) : mensaje(m) {}
      void enviar() {
          cout << "Enviando: " << mensaje << endl;
      }
  };

  class NotificacionEmail : public Notificacion {
  public:
      string email;
      NotificacionEmail(string m, string e)
          : Notificacion(m), email(e) {}
      void enviar() {
          cout << "Email a " << email << ": " << mensaje << endl;
      }
  };

  class NotificacionSMS : public Notificacion {
  public:
      string telefono;
      NotificacionSMS(string m, string t)
          : Notificacion(m), telefono(t) {}
      void enviar() {
          cout << "SMS a " << telefono << ": " << mensaje << endl;
      }
  };

  void enviarTodas(Notificacion** lista, int n) {
      for (int i = 0; i < n; i++)
          lista[i]->enviar();
  }


int main() {
    return 0;
}

/*
a)
No funciona en polimorfismo porque enviar() no es virtual y como la lista
contiene punteros Notificacion*, siempre se llama Notificacion::enviar().


Con un objeto de cada tipo se imprime:
Enviando: [mensaje de Notificacion]
Enviando: [mensaje de NotificacionEmail]
Enviando: [mensaje de NotificacionSMS]

No se muestra el correo ni el telefono.


b)
Se debe agregar la palabra virtual en la clase Notificacion:

virtual void enviar() {
    std::cout << "Enviando: " << mensaje << std::endl;
}


c)
No se necesita modificar enviarTodas(), solo se crea NotificacionPush y
se sobrescribe enviar(), porque la funcion trabaja con Notificacion*



d)
Al hacer delete mediante Notificacion* puede no ejecutarse el destructor
de la funcion NotificacionEmail. Esto puede causar memoria sin liberar si la clase
hija tiene recursos propios. El destructor de Notificacion debe ser virtual.


e)

No ocurre "slicing" porque no se copia el objeto,porque solo se guarda la direccion
del objeto e dentro de un puntero Notificacion*.
*/
