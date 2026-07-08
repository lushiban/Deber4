#include <iostream>
#include <iomanip>
#include <string>

class Mascota {
protected:
    std::string nombre;
    double precio;

public:
    Mascota(std::string nombre, double precio)
        : nombre{nombre}, precio{precio} {
    }

    virtual std::string tipo() const = 0;
    virtual std::string sonido() const = 0;

    virtual void describir() const {
        std::cout << "[" << tipo() << "] " << nombre
                  << " - $" << precio << " - "
                  << sonido() << std::endl;
    }

    virtual ~Mascota() = default;
};

class Perro : public Mascota {
private:
    std::string raza;

public:
    Perro(std::string nombre, double precio, std::string raza)
        : Mascota{nombre, precio}, raza{raza} {
    }

    std::string tipo() const override {
        return "Perro";
    }

    std::string sonido() const override {
        return "Guau!";
    }

    void describir() const override {
        std::cout << "[Perro] " << nombre << " (" << raza
                  << ") - $" << precio << " - "
                  << sonido() << std::endl;
    }
};

class Gato : public Mascota {
private:
    std::string colorOjos;

public:
    Gato(std::string nombre, double precio, std::string colorOjos)
        : Mascota{nombre, precio}, colorOjos{colorOjos} {
    }

    std::string tipo() const override {
        return "Gato";
    }

    std::string sonido() const override {
        return "Miau!";
    }

    void describir() const override {
        std::cout << "[Gato] " << nombre << " (ojos " << colorOjos
                  << ") - $" << precio << " - "
                  << sonido() << std::endl;
    }
};

class Conejo : public Mascota {
private:
    double pesoKg;

public:
    Conejo(std::string nombre, double precio, double pesoKg)
        : Mascota{nombre, precio}, pesoKg{pesoKg} {
    }

    std::string tipo() const override {
        return "Conejo";
    }

    std::string sonido() const override {
        return "Sniff!";
    }

    void describir() const override {
        std::cout << "[Conejo] " << nombre << " (" << pesoKg
                  << " kg) - $" << precio << " - "
                  << sonido() << std::endl;
    }
};

void mostrarMenu();
void agregarMascota(Mascota** mascotas, int& cantidad, int capacidad);
void listarMascotas(Mascota** mascotas, int cantidad);
void buscarPorTipo(Mascota** mascotas, int cantidad);
bool coincideTipo(Mascota* mascota, const std::string& tipoBuscado);

int main() {
    const int capacidad{10};
    Mascota** mascotas{new Mascota*[capacidad]};
    int cantidad{0};
    int opcion{0};

    std::cout << std::fixed << std::setprecision(2);

    do {
        mostrarMenu();
        std::cin >> opcion;

        switch (opcion) {
        case 1:
            agregarMascota(mascotas, cantidad, capacidad);
            break;
        case 2:
            listarMascotas(mascotas, cantidad);
            break;
        case 3:
            buscarPorTipo(mascotas, cantidad);
            break;
        case 4:
            break;
        default:
            std::cout << "Opcion no valida." << std::endl;
        }
    } while (opcion != 4);

    for (int i{0}; i < cantidad; i++) {
        delete mascotas[i];
        mascotas[i] = nullptr;
    }

    delete[] mascotas;
    mascotas = nullptr;

    std::cout << "Hasta luego. Memoria liberada." << std::endl;

    return 0;
}

void mostrarMenu() {
    std::cout << std::endl;
    std::cout << "=== TIENDA DE MASCOTAS ===" << std::endl;
    std::cout << "1. Agregar  2. Listar  3. Buscar  4. Salir" << std::endl;
    std::cout << "> ";
}

void agregarMascota(Mascota** mascotas, int& cantidad, int capacidad) {
    if (cantidad >= capacidad) {
        std::cout << "No hay espacio para mas mascotas." << std::endl;
        return;
    }

    std::string tipo;
    std::string nombre;
    double precio{0};

    std::cout << "Tipo (perro/gato/conejo): ";
    std::cin >> tipo;

    std::cout << "Nombre: ";
    std::cin >> nombre;

    std::cout << "Precio: ";
    std::cin >> precio;

    if (tipo == "perro") {
        std::string raza;
        std::cout << "Raza: ";
        std::cin >> raza;
        mascotas[cantidad] = new Perro{nombre, precio, raza};
        cantidad++;
    } else if (tipo == "gato") {
        std::string colorOjos;
        std::cout << "Color de ojos: ";
        std::cin >> colorOjos;
        mascotas[cantidad] = new Gato{nombre, precio, colorOjos};
        cantidad++;
    } else if (tipo == "conejo") {
        double pesoKg{0};
        std::cout << "Peso en kg: ";
        std::cin >> pesoKg;
        mascotas[cantidad] = new Conejo{nombre, precio, pesoKg};
        cantidad++;
    } else {
        std::cout << "Tipo no valido." << std::endl;
    }
}

void listarMascotas(Mascota** mascotas, int cantidad) {
    if (cantidad == 0) {
        std::cout << "No hay mascotas registradas." << std::endl;
        return;
    }

    for (int i{0}; i < cantidad; i++) {
        mascotas[i]->describir();
    }
}

void buscarPorTipo(Mascota** mascotas, int cantidad) {
    std::string tipoBuscado;
    bool encontrado{false};

    std::cout << "Buscar tipo: ";
    std::cin >> tipoBuscado;

    for (int i{0}; i < cantidad; i++) {
        if (coincideTipo(mascotas[i], tipoBuscado)) {
            mascotas[i]->describir();
            encontrado = true;
        }
    }

    if (!encontrado) {
        std::cout << "No hay mascotas de ese tipo." << std::endl;
    }
}

bool coincideTipo(Mascota* mascota, const std::string& tipoBuscado) {
    if (tipoBuscado == "perro") {
        return dynamic_cast<Perro*>(mascota) != nullptr;
    }

    if (tipoBuscado == "gato") {
        return dynamic_cast<Gato*>(mascota) != nullptr;
    }

    if (tipoBuscado == "conejo") {
        return dynamic_cast<Conejo*>(mascota) != nullptr;
    }

    return false;
}
