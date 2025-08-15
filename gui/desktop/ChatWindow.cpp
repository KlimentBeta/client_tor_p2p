#include "ChatWindow.h"
#include <QVBoxLayout>
#include <QDebug>
#include <iostream>

ChatWindow::ChatWindow(QWidget *parent) : QWidget(parent) {
    setStyleSheet(R"(
        QWidget {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #424242,
                stop:1 #212121
            );
        }
    )");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setStyleSheet("QSplitter::handle { background: #B0B0B0; width: 2px; }");

    contactListWidget = new ContactListWidget(splitter);
    chatAreaWidget = new ChatAreaWidget(splitter);

    splitter->addWidget(contactListWidget);
    splitter->addWidget(chatAreaWidget);

    layout->addWidget(splitter);

    // Устанавливаем начальные размеры сплиттера 50/50
    int totalWidth = width();
    splitter->setSizes(QList<int>() << totalWidth / 2 << totalWidth / 2);

    connect(splitter, &QSplitter::splitterMoved, this, &ChatWindow::restrictSplitter);
    connect(contactListWidget, &ContactListWidget::contactClicked, this, &ChatWindow::onContactClicked);

    // Принудительно обновляем позицию кнопки после создания
    contactListWidget->updateButtonPosition();
}

void ChatWindow::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    int totalWidth = width();
    splitter->setSizes(QList<int>() << totalWidth / 2 << totalWidth / 2);
    contactListWidget->updateButtonPosition(); // Дополнительное обновление при отображении
}

void ChatWindow::restrictSplitter(int pos, int index) {
    QSplitter *splitter = qobject_cast<QSplitter*>(sender());
    if (!splitter) {
        qWarning("Failed to cast sender to QSplitter");
        return;
    }

    int totalWidth = splitter->width();
    int minWidth = totalWidth * 0.25;
    int maxWidth = totalWidth * 0.75;
    
    QList<int> sizes = splitter->sizes();
    int leftWidth = sizes[0];

    if (leftWidth < minWidth) {
        splitter->setSizes(QList<int>() << minWidth << (totalWidth - minWidth));
    } else if (leftWidth > maxWidth) {
        splitter->setSizes(QList<int>() << maxWidth << (totalWidth - maxWidth));
    }
}

void ChatWindow::onContactClicked(QListWidgetItem *item) {
    QString onionAddress = item->text();
    std::cout << "Selected Onion Address: " << onionAddress.toStdString() << std::endl;
    
    boost::asio::io_context ioc;
    auto selected_contact = std::make_shared<Contact>(onionAddress.toStdString());

    chatAreaWidget->setContact(selected_contact);

    bool isConnected = selected_contact->getIsConnected();

    if (!isConnected) {
        if (!selected_contact->connectToNode(ioc)) { 
            std::cout << "Не удалось подключиться к контакту.\n";
        }
    } 
    

    chatAreaWidget->setOnionAddress(onionAddress);
}