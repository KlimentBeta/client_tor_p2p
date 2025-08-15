
#include <iostream>
#include <vector>
#include <iomanip>
#include <exception>
#include "Contact.h"
#include <boost/asio.hpp>
#include <vector>
#include <fstream>
#include "../Utils/Utils.h"

using namespace boost::asio;
using namespace boost::asio::ip;


// Конструктор с указанием только .onion адреса
Contact::Contact(const std::string& address)
    : onion_address(address), socket(nullptr), isConnected(false) {}

// Метод для получения .onion адреса
std::string Contact::get_onion_address() const {
    return onion_address;
}

void Contact::setIsConnected(bool isc){
    isConnected = isc;
}

bool Contact::getIsConnected() {
    return isConnected;
}

bool Contact::connectToNode(boost::asio::io_context& ioc) {
    try {
        const std::string socks_host = "127.0.0.1";
        const uint16_t socks_port = 9050;
        const uint16_t onion_port = 80;

        // Реинициализация сокета при необходимости
        if (!socket || !socket->is_open()) {
            socket = std::make_unique<boost::asio::ip::tcp::socket>(ioc);
        } else {
            boost::system::error_code ec;
            socket->close(ec); // Закрываем предыдущее соединение
        }

        // Подключаемся к Tor SOCKS5 прокси
        socket->connect(boost::asio::ip::tcp::endpoint(
            boost::asio::ip::make_address(socks_host), 
            socks_port
        ));

        // SOCKS5 Handshake
        {
            const std::vector<uint8_t> handshake = {0x05, 0x01, 0x00};
            boost::asio::write(*socket, boost::asio::buffer(handshake));

            std::array<uint8_t, 2> response;
            boost::asio::read(*socket, boost::asio::buffer(response));
            
            if (response[0] != 0x05 || response[1] != 0x00) {
                throw std::runtime_error("SOCKS5 authentication failed");
            }
        }
        std::cout << "handshake success\n";
        // CONNECT Request
        {
            std::vector<uint8_t> request;
            request.reserve(7 + onion_address.size());
            
            request.insert(request.end(), {0x05, 0x01, 0x00, 0x03});
            request.push_back(static_cast<uint8_t>(onion_address.size()));
            request.insert(request.end(), onion_address.begin(), onion_address.end());
            request.push_back(static_cast<uint8_t>((onion_port >> 8) & 0xFF));
            request.push_back(static_cast<uint8_t>(onion_port & 0xFF));
            
            std::cout << "Отправка CONNECT запроса к узлу: " << onion_address << ":" << onion_port << "\n";
            Utils::print_hex(request, "CONNECT Request");
            boost::asio::write(*socket, boost::asio::buffer(request));

            std::cout << "CONNECT запрос успешно отправлен.\n";

            // Динамическое чтение ответа
            std::vector<uint8_t> response(4);
            size_t read_bytes = boost::asio::read(
                *socket,
                boost::asio::buffer(response),
                boost::asio::transfer_exactly(4)
            );

            std::cout << "Прочитано " << read_bytes << " байт из ответа.\n";

            if (read_bytes != 4 || response[0] != 0x05 || response[1] != 0x00) {
                std::cerr << "Ошибка при чтении ответа: ";
                if (read_bytes != 4) {
                    std::cerr << "Недостаточно байт в ответе." << std::endl;
                } else if (response[0] != 0x05) {
                    std::cerr << "Неверная версия протокола SOCKS (" << static_cast<int>(response[0]) << ")." << std::endl;
                } else if (response[1] != 0x00) {
                    std::cerr << "Сервер вернул ошибку: " << static_cast<int>(response[1]) << "." << std::endl;
                }
                throw std::runtime_error("CONNECT failed");
            }

            std::cout << "Получен успешный ответ от сервера." << std::endl;

            // Чтение оставшейся части ответа
            const uint8_t addr_type = response[3];
            size_t remaining_bytes = 0;
            
            switch (addr_type) {
                case 0x01: remaining_bytes = 4 + 2; break; // IPv4
                case 0x03: remaining_bytes = 1 + 2; break; // Domain
                case 0x04: remaining_bytes = 16 + 2; break; // IPv6
                default: throw std::runtime_error("Unsupported address type");
            }

            response.resize(4 + remaining_bytes);
            read_bytes += boost::asio::read(
                *socket,
                boost::asio::buffer(response.data() + 4, remaining_bytes),
                boost::asio::transfer_exactly(remaining_bytes)
            );
        }
        std::cout << "CONNECT success\n";

        // Настройка параметров соединения
        socket->set_option(boost::asio::ip::tcp::no_delay(true));
        socket->set_option(boost::asio::socket_base::keep_alive(true));
        
        // Запускаем асинхронное чтение для поддержания соединения
        async_read_loop();
        std::cout << "async_read_loop complete\n";

        setIsConnected(true);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Connection error: " << e.what() << std::endl;
        if (socket && socket->is_open()) {
            socket->close();
        }
        return false;
    }
}

void Contact::async_read_loop() {
    auto buffer = std::make_shared<std::vector<uint8_t>>(1024);
    
    socket->async_read_some(boost::asio::buffer(*buffer),
        [this, buffer](boost::system::error_code ec, size_t length) {
            if (!ec) {
                // Обработка полученных данных
                async_read_loop(); // Продолжаем чтение
            } else if (ec != boost::asio::error::operation_aborted) {
                std::cerr << "Connection lost: " << ec.message() << std::endl;
                socket->close();
            }
        });
}






// Метод для отправки сообщения
void Contact::send_message(const std::string& message) {
    if (!socket) {
        std::cerr << "Ошибка: не установлено соединение с узлом!" << std::endl;
        return;
    }

    try {
        // Отправляем сообщение через установленное соединение
        asio::write(*socket, asio::buffer(message + "\n"));
        std::cout << "Сообщение отправлено: " << message << std::endl;

        // Получаем ответ от узла
        char buffer[1024] = {0};
        size_t bytes_read = socket->read_some(asio::buffer(buffer, sizeof(buffer)));
        std::cout << "Ответ от узла (" << bytes_read << " байт): " << std::string(buffer, bytes_read) << std::endl;
    } catch (std::exception& e) {
        std::cerr << "Ошибка при отправке или получении сообщения: " << e.what() << std::endl;
    }
}

// Метод для закрытия соединения
void Contact::disconnect() {
    if (socket) {
        try {
            socket->shutdown(tcp::socket::shutdown_both);
            socket->close();
            std::cout << "Соединение с " << onion_address << " закрыто." << std::endl;
        } catch (std::exception& e) {
            std::cerr << "Ошибка при закрытии соединения: " << e.what() << std::endl;
        }
        socket.reset(); // Очищаем указатель на сокет
    }
}

// Функция для сохранения контактов в файл
void Contact::saveContactsToFile(const std::vector<Contact>& contacts, const std::string& filename) {
    std::ofstream file(filename); // Открываем файл для записи
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл для записи.\n";
        return;
    }

    for (const auto& contact : contacts) {
        file << contact.onion_address << std::endl; // Записываем каждый контакт в новую строку
    }

    file.close(); // Закрываем файл
    std::cout << "Контакты успешно сохранены в файл " << filename << ".\n";
}

// Функция для загрузки контактов из файла
std::vector<Contact> Contact::loadContactsFromFile(const std::string& filename) {
    std::vector<Contact> contacts;
    std::ifstream file(filename); // Открываем файл для чтения
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл для чтения Контактов.\n";
        return contacts; // Возвращаем пустой вектор, если файл не открыт
    }

    std::string line;
    while (getline(file, line)) { // Читаем файл построчно
        if (!line.empty()) {
            contacts.emplace_back(line); // Добавляем контакт в вектор
        }
    }

    file.close(); // Закрываем файл
    std::cout << "Контакты успешно загружены из файла " << filename << ".\n";
    return contacts;
}
