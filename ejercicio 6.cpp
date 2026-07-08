#include <iostream>

class Instrumento {
public:
    virtual void tocar() = 0;
    virtual ~Instrumento() = default;
};

class Guitarra : public Instrumento {
public:
    void tocar() override {
        std::cout << "Tane las cuerdas";
    }
};

class Piano : public Instrumento {
public:
    void tocar() override {
        std::cout << "Presiona las teclas";
    }
};

class Bateria : public Instrumento {
public:
    void tocar() override {
        std::cout << "Golpea los parches";
    }
};

void concierto(Instrumento* instrumento);
void concierto(Instrumento& instrumento);

int main() {
    Instrumento* instrumentos[3]{
        new Guitarra{},
        new Piano{},
        new Bateria{}
    };

    for (int i{0}; i < 3; i++) {
        concierto(instrumentos[i]);
    }

    for (int i{0}; i < 3; i++) {
        delete instrumentos[i];
        instrumentos[i] = nullptr;
    }

    Guitarra guitarra{};
    Piano piano{};
    Bateria bateria{};

    concierto(guitarra);
    concierto(piano);
    concierto(bateria);

    return 0;
}

void concierto(Instrumento* instrumento) {
    std::cout << "[puntero]    ";
    instrumento->tocar();
    std::cout << std::endl;
}

void concierto(Instrumento& instrumento) {
    std::cout << "[referencia] ";
    instrumento.tocar();
    std::cout << std::endl;
}
