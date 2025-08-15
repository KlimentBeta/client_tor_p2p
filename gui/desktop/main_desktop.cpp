// #include "../../core/Thread_pool/ThreadPool.h"
#include "../../core/Node/Node.h"
#include "../../core/Tor_work/Torw.h"
#include "../../core/contact/Contact.h"
// #include "../../core/"
#include "./MainWindow.h"

#include <QApplication>

#include <iostream>  
#include <locale>  


int main(int argc, char *argv[]) {

    setlocale(LC_ALL, "Russian");
    // ThreadPool thread_pool;

    Node node;
    // std::string server_port= node.getPort();

   
    // std::string thread_name_1 = "server_on_port_" + node.getPort();
    // thread_pool.add_task(thread_name_1, [&node, server_port]() { node.start_server(server_port); });

    // sleep(3);
    // thread_pool.stop_thread(thread_name_1);



    // QObject::connect(&node, &Node::messageReceived, [](const QString& message) {
    //     std::cout << "Received message: " << message.toStdString() << std::endl;
    // });

    // std::string thread_name_2 =
    //  "tor";
    // Torw tor_instance;

    // thread_pool.add_task(
        // thread_name_2,
        // std::bind(&Torw::start_tor, &tor_instance, std::ref(server_port)) // Привязываем tor_instance и server_port
    // );

    // sleep(3);

    // std::string onion_address = tor_instance.get_onion_address();
    // if (!onion_address.empty()) {
    //     std::cout << "Ваш .onion адрес: " << onion_address << std::endl;
    //     node.setOnion(onion_address);
    // } else {
    //     std::cerr << "Не удалось сгенерировать .onion адрес!" << std::endl;
    // }
    
    // std::vector<Contact> contacts;
    // std::string file_contacts = "./contacts.txt";
    // contacts = Contact::loadContactsFromFile(file_contacts);

    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}