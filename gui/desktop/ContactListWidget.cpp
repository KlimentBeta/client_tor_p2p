#include "ContactListWidget.h"
#include "AddContactDialog.h"
#include "../../core/Utils/Utils.h"

#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QDebug>

ContactListWidget::ContactListWidget(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    contactsList = new QListWidget(this);
    contactsList->setStyleSheet(R"(
        QListWidget {
            background: #303030; /* Фон списка */
            color: #B0B0B0;      /* Цвет текста */
            border: none;
            outline: none;       /* Убираем фокусное выделение */
        }
        QListWidget::item {
            height: 60px;        /* Высота элемента */
            border-bottom: 1px solid #505050; /* Граница между элементами */
            padding: 10px;       /* Внутренние отступы */
        }
        QListWidget::item:hover {
            background: #404040; /* Цвет при наведении */
        }
        QListWidget::item:selected {
            background: qlineargradient(
                x1:0, y1:0, x2:1, y2:0,
                stop:0 #4A0000, /* Темно-бордовый */
                stop:1 #330000   /* Очень темно-бордовый */
            );
            color: #FFFFFF;     /* Белый текст для контраста */
            font-weight: bold;  /* Жирный шрифт */
            border-radius: 8px; /* Скругленные углы */
            box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.5); /* Тень */
        }
    )");

    // Отключаем автоматическое выделение первого элемента
    contactsList->setCurrentItem(nullptr);

    layout->addWidget(contactsList);

    addButton = new QPushButton("+", contactsList);
    addButton->setFixedSize(60, 60);
    addButton->setStyleSheet(R"(
        QPushButton {
            background-color: #505050;
            color: #FFFFFF;
            font-size: 20px;
            border-radius: 10px;
            border: none;
        }
        QPushButton:hover {
            background-color: #606060;
        }
    )");

    connect(addButton, &QPushButton::clicked, this, &ContactListWidget::onAddContact);
    connect(contactsList, &QListWidget::itemClicked, this, &ContactListWidget::contactClicked);

    QFile file("./contacts.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (!line.isEmpty()) {
                contactsList->addItem(line);
            }
        }
        file.close();
    } else {
        qDebug() << "Не удалось открыть файл contacts.txt:" << file.errorString();
    }
}

void ContactListWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    updateButtonPosition();
}

void ContactListWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    updateButtonPosition(); // Обновляем позицию кнопки при изменении размера списка
}

void ContactListWidget::addContact(const QString &onion) {
    contactsList->addItem(onion);
    QFile file("./contacts.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << onion << "\n";
        file.close();
    } else {
        qDebug() << "Не удалось открыть файл contacts.txt для записи:" << file.errorString();
    }
    updateButtonPosition();
}

void ContactListWidget::onAddContact() {
    AddContactDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString onion = dialog.getOnion();
        onion = onion.trimmed();
        onion.remove(QRegularExpression("[\\n\\t\\r]"));
        if (!onion.isEmpty() && Utils::isOnionUrl(onion.toStdString())) {
            addContact(onion);
        } else {
            qDebug() << "Невалидный онион-адрес:" << onion;
        }
    }
}

void ContactListWidget::updateButtonPosition() {
    if (addButton && contactsList) {
        addButton->move(contactsList->width() - 80, contactsList->height() - 80);
    }
}