#include "serial_port.hpp"

namespace ens {

SerialPort::~SerialPort() { close(); }

Result SerialPort::open(const std::string& device, int baudrate) {
    // TODO(1 déc) : ::open, termios 8N1 raw, vitesse.
    (void)device;
    (void)baudrate;
    return Result::Error;
}

void SerialPort::close() {
    // TODO(1 déc)
}

int SerialPort::read(uint8_t* buffer, size_t max_len, int timeout_ms) {
    // TODO(1 déc) : poll() + ::read.
    (void)buffer;
    (void)max_len;
    (void)timeout_ms;
    return 0;
}

Result SerialPort::write(const uint8_t* data, size_t len) {
    // TODO(1 déc)
    (void)data;
    (void)len;
    return Result::Error;
}

}  // namespace ens
