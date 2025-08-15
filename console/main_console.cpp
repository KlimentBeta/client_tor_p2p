
#include "../core/Node/Node.h"
#include <../core/contact/Contact.h>
#include <../core/Tor_work/Torw.cpp>
#include <../core/Utils/Utils.h>


#include <boost/asio.hpp>
#include <thread>
#include <locale>
#include <iostream>

int main() {
    setlocale(LC_ALL, "Russian");
    // ThreadPool thread_pool;

    Node node;
    
    std::string server_port= node.getPort();
    std::thread serverThread(&Node::start_server, &node, node.getPort());
    serverThread.detach();

    Torw tor_instance;
    std::thread torThread(&Torw::start_tor, &tor_instance, std::ref(server_port));
    torThread.detach();



















    // std::string thread_name_1 = "server_on_port_" + node.getPort();
    // thread_pool.add_task(thread_name_1, [&node, server_port]() { node.start_server(server_port); });

    // std::string thread_name_2 = "tor";

    // thread_pool.add_task(
    // thread_name_2,
    // std::bind(&Torw::check_tor_before_start, server_port));
    // Torw::check_tor_before_start(server_port);

    // const std::string privateKeyFilename = "private_key_encrypted.txt";
    // const std::string publicKeyFilename = "public_key.txt";
    // const std::string pinHashFilename = "pin_hash.txt";

    std::string hexPublicMasterKey;
    std::string hexPrivateMasterKey;

    // try {
    //         sleep(1.8);
    //         Utils::login(privateKeyFilename, publicKeyFilename, pinHashFilename, hexPublicMasterKey, hexPrivateMasterKey);
    //     } 
    // catch (const std::exception& e) {
    // std::cerr << "Ошибка: " << e.what() << std::endl;
    // }
    

    auto [hexPublicSessionKey, hexPrivateSessionKey] = Utils::generateSessionKeys();
    std::string reputationID = CryptoUtils::generateIDFromPublicKey(hexPrivateMasterKey);
    // std::cout << "Node Reputation ID (from private key): " << reputationID << std::endl;
    std::string sessionID = CryptoUtils::generateIDFromPublicKey(hexPublicSessionKey);
    // std::cout << "Node Session ID (from hex public key): " << sessionID << std::endl;
    // std::cout << "Node Session (hex private key): " << hexPrivateSessionKey << std::endl;
    node.setReputationID(reputationID);
    node.setSessionID(sessionID);
    

    std::string onion_address = tor_instance.get_onion_address();
    if (!onion_address.empty()) {
        std::cout << "Ваш .onion адрес: " << onion_address << std::endl;
        node.setOnion(onion_address);
    } else {
        std::cerr << "Не удалось сгенерировать .onion адрес!" << std::endl;
    }

    
    
    std::vector<Contact> contacts;
    std::string file_contacts = "contacts.txt";
    contacts = Contact::loadContactsFromFile(file_contacts);
    sleep(1);

    while (true) {
        std::cout << "1. Добавить контакт\n2. Отправить сообщение\n3. Выйти\nВыберите действие: ";
        int choice;
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Введите .onion адрес контакта: ";
            std::string onion_address;
            std::cin >> onion_address;
            contacts.emplace_back(onion_address);
            Contact::saveContactsToFile(contacts, file_contacts);
            std::cout << "Контакт добавлен.\n";
        } else if (choice == 2) {
            if (contacts.empty()) {
                std::cout << "Нет доступных контактов.\n";
                continue;
            }

            // Выводим пронумерованный список контактов
            std::cout << "Список контактов:\n";
            for (size_t i = 0; i < contacts.size(); ++i) {
                std::cout << i + 1 << ". " << contacts[i].get_onion_address() << "\n";
            }

            std::cout << "Выберите контакт (номер): ";
            int index;
            std::cin >> index;

            if (index < 1 || index > static_cast<int>(contacts.size())) {
                std::cout << "Неверный номер контакта.\n";
                continue;
            }

            boost::asio::io_context ioc;
            Contact& selected_contact = contacts[index - 1];

            bool isConnected = selected_contact.getIsConnected();
            if (isConnected){
                 // Отправляем сообщение
            std::cout << "Введите сообщение: ";
            std::string message;
            std::cin.ignore(); // Очищаем буфер
            std::getline(std::cin, message);

            selected_contact.send_message(message);
                continue;
            }

            if (!selected_contact.connectToNode(ioc)) {
                std::cout << "Не удалось подключиться к контакту.\n";
                continue;
            }


            // Отправляем сообщение
            std::cout << "Введите сообщение: ";
            std::string message;
            std::cin.ignore(); // Очищаем буфер
            std::getline(std::cin, message);

            selected_contact.send_message(message);
            // selected_contact.disconnect()
        } else if (choice == 3) {
            break;
        } else {
            std::cout << "Неверный выбор.\n";
        }
    }

    return 0;
}