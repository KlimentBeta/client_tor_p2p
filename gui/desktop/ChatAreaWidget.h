#ifndef CHATAREAWIDGET_H
#define CHATAREAWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout> // Добавляем необходимый заголовок
#include <memory>

#include "../../core/contact/Contact.h"

class ChatAreaWidget : public QWidget {
    Q_OBJECT

public:
    ChatAreaWidget(QWidget *parent = nullptr);
    void setOnionAddress(const QString &address);

    void setContact(std::shared_ptr<Contact> contact);

private slots:
    void sendMessage();

private:
    std::shared_ptr<Contact> currentContact; // Указатель на текущий контакт

    QLabel *onionLabel;
    QLineEdit *messageInput;
    QPushButton *sendButton;
    QHBoxLayout *inputLayout;
};

#endif // CHATAREAWIDGET_H