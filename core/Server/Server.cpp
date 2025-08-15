#include "Server.h"
#include "../Utils/Utils.h"
#include <iostream>
#include <stdexcept>
#include <boost/asio.hpp>
#include <QString>

using boost::asio::ip::tcp;

Server::Server(boost::asio::io_context& ioc, const std::string& local_port)
    : acceptor_(ioc, tcp::endpoint(tcp::v4(), std::stoi(local_port))) {
    std::cout << "Сервер запущен. Ожидание подключений на локальном порту " << local_port << "..." << std::endl;
}

void Server::start() {
    while (true) {
        tcp::socket socket(acceptor_.get_executor());
        acceptor_.accept(socket);

        std::cout << "\nНовое подключение!" << std::endl;
        handle_connection(std::move(socket));
    }
}

void Server::handle_connection(tcp::socket socket) {
    while (socket.is_open()) {
        try {
            std::vector<uint8_t> buffer(1024);
            size_t bytes_read = boost::asio::read(
                socket,
                boost::asio::buffer(buffer),
                boost::asio::transfer_at_least(1)
            );

            if (bytes_read == 0) {
                std::cout << "Клиент закрыл соединение." << std::endl;
                break;
            }

            buffer.resize(bytes_read);
            Utils::print_hex(buffer, "Полученный пакет");

            if (buffer.size() >= 4 && buffer[0] == 0x05 && buffer[1] == 0x01) {
                handle_connect_request(socket, buffer);
            } else {
                handle_generic_message(socket, buffer);
            }

        } catch (const std::exception& e) {
            std::cerr << "Ошибка при обработке запроса: " << e.what() << std::endl;
            break;
        }
    }

    if (socket.is_open()) {
        socket.shutdown(tcp::socket::shutdown_both);
        socket.close();
        std::cout << "Соединение закрыто." << std::endl;
    }
}

void Server::handle_connect_request(tcp::socket& socket, const std::vector<uint8_t>& buffer) {
    std::cout << "Это CONNECT-запрос." << std::endl;

    uint8_t addr_type = buffer[3];
    std::string address;
    uint16_t port = 0;

    if (addr_type == 0x03) { // Domain name
        size_t domain_length = buffer[4];
        if (buffer.size() < 5 + domain_length + 2) {
            throw std::runtime_error("Недостаточно данных для чтения домена и порта.");
        }

        address = std::string(buffer.begin() + 5, buffer.begin() + 5 + domain_length);
        port = (buffer[5 + domain_length] << 8) | buffer[6 + domain_length];

        std::cout << "Адрес: " << address << std::endl;
        std::cout << "Порт: " << port << std::endl;

    } else {
        throw std::runtime_error("Неподдерживаемый тип адреса: " + std::to_string(static_cast<int>(addr_type)));
    }

    std::vector<uint8_t> response = {0x05, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    boost::asio::write(socket, boost::asio::buffer(response));
    Utils::print_hex(response, "Отправленный ответ");
}

void Server::handle_generic_message(tcp::socket& socket, const std::vector<uint8_t>& buffer) {
    std::string message(buffer.begin(), buffer.end());
    std::cout << "Получено сообщение: " << message << std::endl;

    emit messageReceived(QString::fromStdString(message));

    const std::string response = "Сообщение получено!";
    boost::asio::write(socket, boost::asio::buffer(response));
}