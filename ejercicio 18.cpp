#include <iostream>
#include <string>

class Cancion {
public:
    std::string titulo;
    std::string artista;

    Cancion(std::string titulo, std::string artista)
        : titulo{titulo}, artista{artista} {
    }
};

class Playlist {
private:
    Cancion** canciones;
    int capacidad;
    int cantidad;

    void expandir() {
        int nuevaCapacidad{capacidad * 2};
        Cancion** nuevasCanciones{new Cancion*[nuevaCapacidad]};

        for (int i{0}; i < cantidad; i++) {
            nuevasCanciones[i] = canciones[i];
        }

        delete[] canciones;
        canciones = nuevasCanciones;
        capacidad = nuevaCapacidad;

        std::cout << "Playlist expandida a "
                  << capacidad << std::endl;
    }

public:
    Playlist(int capacidadInicial)
        : capacidad{capacidadInicial}, cantidad{0} {
        if (capacidad < 1) {
            capacidad = 1;
        }

        canciones = new Cancion*[capacidad];
    }

    ~Playlist() {
        for (int i{0}; i < cantidad; i++) {
            delete canciones[i];
            canciones[i] = nullptr;
        }

        delete[] canciones;
        canciones = nullptr;
    }

    void agregar(std::string titulo, std::string artista) {
        if (cantidad == capacidad) {
            expandir();
        }

        canciones[cantidad] = new Cancion{titulo, artista};
        cantidad++;
    }

    void imprimir() const {
        for (int i{0}; i < cantidad; i++) {
            std::cout << i + 1 << ". "
                      << canciones[i]->titulo << " - "
                      << canciones[i]->artista << std::endl;
        }
    }
};

int main() {
    Playlist playlist{2};
    
    playlist.agregar("Elephant", "Tame Impala");
    playlist.agregar("I like it", "Chloe Silva");
    playlist.agregar("Down Under", "Men at work");
    playlist.agregar("Fake", "Electrify");
    playlist.agregar("Numb", "Linkin Park");

    playlist.imprimir();

    return 0;
}
