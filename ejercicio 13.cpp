#include <iostream>
#include <string>

class Logger {
public:
    virtual void log(std::string mensaje) {
        std::cout << "[LOG] " << mensaje << std::endl;
    }

    virtual ~Logger() = default;
};

class LoggerFecha : public Logger {
public:
    void log(std::string mensaje) override {
        Logger::log(mensaje);
        std::cout << "[FECHA] 2024-01-01" << std::endl;
    }
};

class LoggerCompleto : public LoggerFecha {
public:
    void log(std::string mensaje) override {
        LoggerFecha::log(mensaje);
        std::cout << "[NIVEL] INFO" << std::endl;
    }
};

int main() {
    Logger logger{};
    LoggerFecha loggerFecha{};
    LoggerCompleto loggerCompleto{};

    std::cout << "--- Logger base:" << std::endl;
    logger.log("Sistema iniciado");

    std::cout << std::endl;
    std::cout << "--- LoggerFecha:" << std::endl;
    loggerFecha.log("Sistema iniciado");

    std::cout << std::endl;
    std::cout << "--- LoggerCompleto:" << std::endl;
    loggerCompleto.log("Sistema iniciado");

    return 0;
}
