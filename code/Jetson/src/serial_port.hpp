#pragma once
// Fine couche POSIX autour d'un port série (termios). Aucune logique de protocole.

#include <cstdint>
#include <string>

#include "utils.hpp"

namespace ens {

class SerialPort {
public:
    SerialPort() = default;
    ~SerialPort();
    SerialPort(const SerialPort&) = delete;
    SerialPort& operator=(const SerialPort&) = delete;

    Result open(const std::string& device, int baudrate);
    void close();
    bool isOpen() const { return fd_ >= 0; }

    // Lecture bloquante avec timeout. Retourne le nombre d'octets lus, -1 si erreur.
    int read(uint8_t* buffer, size_t max_len, int timeout_ms);
    Result write(const uint8_t* data, size_t len);

private:
    int fd_ = -1;
};

}  // namespace ens
