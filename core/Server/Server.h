#ifndef SERVER_H
#define SERVER_H

#include <boost/asio.hpp>
#include <QObject>
#include <QString>
#include <vector>
#include <string>

using boost::asio::ip::tcp;

class Server : public QObject {
    Q_OBJECT

public:
    Server(boost::asio::io_context& ioc, const std::string& local_port);
    void start();

signals:
    void messageReceived(const QString& message); // Сигнал для передачи полученного сообщения

private:
    void handle_connection(tcp::socket socket);
    void handle_connect_request(tcp::socket& socket, const std::vector<uint8_t>& buffer);
    void handle_generic_message(tcp::socket& socket, const std::vector<uint8_t>& buffer);

    tcp::acceptor acceptor_;
};

#endif // SERVER_H