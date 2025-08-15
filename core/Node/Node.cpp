
#include "Node.h"
#include "../Utils/Utils.h"
#include "../NetworkUtils/NetworkUtils.h"
#include "../Server/Server.cpp"

#include <stdexcept> // Для std::runtime_error
#include <iostream>
#include <curl/curl.h>
#include <boost/asio.hpp>
#include <sstream>
#include <string>
#include <thread> 
#include <cstdint>

namespace asio = boost::asio;
using tcp = asio::ip::tcp;
using boost::asio::ip::tcp;

Node::Node() {
    ReputationID = ""; 
    SessionID = "";
    
    onion_addr = "";
    local_port = NetworkUtils::get_available_port();
}

void Node::setReputationID(const std::string& repID) {
    ReputationID = repID;
}

void Node::setSessionID(const std::string& sesID) {
    SessionID = sesID;
}

void Node::setOnion(const std::string& onion) {
    onion_addr = onion;
}

std::string Node::getReputationID() const {
    return ReputationID;
}

std::string Node::getSessionID() const {
    return SessionID;
}

std::string Node::getOnion() const {
    return onion_addr;
}


std::string Node::getPort() {
    return Node::local_port;
}

// uint16_t Node::getIntPort(){
// try {
//             uint16_t port = static_cast<uint16_t>(std::stoul(this->local_port)); // Преобразуем строку в unsigned long, затем в uint16_t
//             if (port > 0 && port <= 65535) { // Проверяем, что порт находится в допустимом диапазоне
//                 return port;
//             } else {
//                 throw std::invalid_argument("Port is out of range (0-65535).");
//             }
//         } catch (const std::invalid_argument& e) {
//             std::cerr << "Error: Invalid port value. " << e.what() << std::endl;
//             throw; // Перебрасываем исключение дальше
//         } catch (const std::out_of_range& e) {
//             std::cerr << "Error: Port value out of range. " << e.what() << std::endl;
//             throw; // Перебрасываем исключение дальше
//         }
// }

void Node::start_server(const std::string& local_port) {
        try {
            boost::asio::io_context ioc;
            Server server(ioc, local_port);
            server.start();
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
    }
