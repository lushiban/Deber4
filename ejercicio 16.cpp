#include <iostream>
#include <iomanip>
#include <string>

class Sensor {
	private:
	    double* lecturas;
	    int n;
	
	protected:
	    void asignarLectura(int indice, double valor) {
	        if (indice >= 0 && indice < n) {
	            lecturas[indice] = valor;
	        }
	    }
	
	    double obtenerLectura(int indice) const {
	        if (indice >= 0 && indice < n) {
	            return lecturas[indice];
	        }
	
	        return 0;
	    }
	
	    int obtenerCantidad() const {
	        return n;
	    }
	
	public:
	    Sensor(int n) : lecturas{new double[n]}, n{n} {
	        for (int i{0}; i < n; i++) {
	            lecturas[i] = 0;
	        }
	    }
	
	    virtual ~Sensor() {
	        delete[] lecturas;
	        lecturas = nullptr;
	        std::cout << "~Sensor: liberando lecturas" << std::endl;
	    }
	
	    virtual void imprimir() const = 0;
	    virtual std::string tipo() const = 0;
};

class SensorTemperatura : public Sensor {
	private:
	    std::string* etiquetas;
	
	public:
	    SensorTemperatura(int n)
	        : Sensor{n}, etiquetas{new std::string[n]} {
	        for (int i{0}; i < n; i++) {
	            etiquetas[i] = "";
	        }
	    }
	
	    ~SensorTemperatura() override {
	        delete[] etiquetas;
	        etiquetas = nullptr;
	        std::cout << "~SensorTemperatura: liberando etiquetas" << std::endl;
	    }
	
	    void setLectura(int indice, double valor) {
	        asignarLectura(indice, valor);
	    }
	
	    void setEtiqueta(int indice, std::string etiqueta) {
	        if (indice >= 0 && indice < obtenerCantidad()) {
	            etiquetas[indice] = etiqueta;
	        }
	    }
	
	    std::string tipo() const override {
	        return "Temperatura";
	    }
	
	    void imprimir() const override {
	        std::cout << std::fixed << std::setprecision(2);
	
	        for (int i{0}; i < obtenerCantidad(); i++) {
	            std::cout << etiquetas[i] << ": "
	                      << obtenerLectura(i) << std::endl;
	        }
	    }
};

int main() {
    SensorTemperatura sensorTemperatura{3};

    sensorTemperatura.setLectura(0, 22.5);
    sensorTemperatura.setEtiqueta(0, "Sala");

    sensorTemperatura.setLectura(1, 18.0);
    sensorTemperatura.setEtiqueta(1, "Cocina");

    sensorTemperatura.setLectura(2, 25.3);
    sensorTemperatura.setEtiqueta(2, "Patio");

    Sensor* sensor{&sensorTemperatura};

    sensor->imprimir();
    std::cout << "Tipo: " << sensor->tipo() << std::endl;

    return 0;
}
