#include "ChatAreaWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <iostream>

// #include "../../core/contact/Contact.h"

ChatAreaWidget::ChatAreaWidget(QWidget *parent) : QWidget(parent), currentContact(nullptr) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(10);

    onionLabel = new QLabel("Выберите контакт", this);
    onionLabel->setStyleSheet(R"(
        QLabel {
            font-size: 16px;
            color: #FFFFFF;
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #303030, stop:1 #404040);
            border-radius: 8px;
            padding: 8px;
            border: 1px solid #808080;
        }
    )");
    onionLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(onionLabel);

    layout->addStretch();

    inputLayout = new QHBoxLayout();
    messageInput = new QLineEdit(this);
    messageInput->setStyleSheet(R"(
        QLineEdit {
            background: #353535;
            color: #FFFFFF;
            border: 1px solid #606060;
            border-radius: 8px;
            padding: 8px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border: 1px solid #FFFFFF;
            background: #404040;
        }
    )");
    messageInput->setPlaceholderText("Введите сообщение...");
    messageInput->setFixedHeight(40);
    messageInput->hide();

    sendButton = new QPushButton("Отправить", this);
    sendButton->setStyleSheet(R"(
        QPushButton {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #800000, stop:1 #A00000);
            color: #FFFFFF;
            font-size: 14px;
            border-radius: 8px;
            padding: 8px 16px;
            border: 1px solid #606060;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #A00000, stop:1 #C00000);
        }
        QPushButton:pressed {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #600000, stop:1 #800000);
            border: 1px solid #FFFFFF;
        }
    )");
    sendButton->setFixedSize(100, 40);
    sendButton->hide();

    inputLayout->addWidget(messageInput);
    inputLayout->addWidget(sendButton);
    layout->addLayout(inputLayout);

    connect(sendButton, &QPushButton::clicked, this, &ChatAreaWidget::sendMessage);
    connect(messageInput, &QLineEdit::returnPressed, this, &ChatAreaWidget::sendMessage);
}

void ChatAreaWidget::setOnionAddress(const QString &address) {
    onionLabel->setText(address);
    messageInput->show();
    sendButton->show();
}

void ChatAreaWidget::setContact(std::shared_ptr<Contact> contact) {
        currentContact = contact;
}

void ChatAreaWidget::sendMessage() {
    QString message = messageInput->text().trimmed();
    if (!message.isEmpty()) {
        std::cout << "Message sent: " << message.toStdString() << std::endl;
        messageInput->clear();
        currentContact->send_message(message.toStdString());
    }
}
