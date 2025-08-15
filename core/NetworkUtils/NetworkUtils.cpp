#include "NetworkUtils.h"
#include <boost/asio.hpp>
#include <iostream>
#include <string>

NetworkUtils::NetworkUtils() {}

NetworkUtils::~NetworkUtils() {}

bool NetworkUtils::isTorRunning(int control_port) {
    try {
        boost::asio::io_context io_context;
        boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::address::from_string("127.0.0.1"), control_port);
        boost::asio::ip::tcp::socket socket(io_context);

        socket.connect(endpoint);
        socket.close();

        return true; // Если подключение успешно, Tor работает
    } catch (const std::exception& e) {
        // Если возникла ошибкa => возвращаем false
        return false;
    }
}

std::string NetworkUtils::get_available_port() {
    boost::asio::io_context io_context;

    // Начинаем проверку с порта 8080
    for (uint16_t port = 8080; port <= 65535; ++port) {
        try {
            // Создаём acceptor для проверки порта
            boost::asio::ip::tcp::acceptor acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port));

            // Порт свободен, выводим сообщение и возвращаем его
            std::cout << "Port " << port << " is available and can be used." << std::endl;
            return std::to_string(port);
        } catch (const std::exception& e) {
            // Если порт занят, продолжаем проверку следующего порта
            continue;
        }
    }

    // Если не нашли свободный порт, выбрасываем исключение
    throw std::runtime_error("No available ports in the range 8080-65535.");
}
