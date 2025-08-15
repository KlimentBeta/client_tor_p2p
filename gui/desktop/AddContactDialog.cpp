#include "AddContactDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QStyle>

AddContactDialog::AddContactDialog(QWidget *parent) : QDialog(parent) {
    // Убираем стандартные элементы окна
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);

    // Устанавливаем размер окна
    setFixedSize(600, 300); // Увеличиваем размер для удобства

    // Устанавливаем стили для окна
    setStyleSheet(R"(
        QDialog {
            background: #212121; /* Темный фон */
            border: 2px solid #B22222; /* Красная рамка */
            border-radius: 15px; /* Закругленные углы */
        }
    )");

    // Создаем layout и добавляем элементы
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20); // Отступы внутри окна
    layout->setSpacing(20); // Расстояние между элементами

    // Поле ввода для ониона
    onionInput = new QLineEdit(this);
    onionInput->setPlaceholderText("Введите онион");
    onionInput->setStyleSheet(R"(
        QLineEdit {
            background: #303030; /* Серый фон */
            color: #FFFFFF; /* Белый текст */
            border: 1px solid #B22222; /* Красная рамка */
            border-radius: 10px;
            padding: 15px;
            font-size: 18px;
            font-weight: bold;
        }
        QLineEdit:focus {
            border: 2px solid #FF4500; /* Оранжевая рамка при фокусе */
        }
    )");
    layout->addWidget(onionInput);

    // Кнопки "Добавить" и "Назад"
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    addButton = new QPushButton("Добавить", this);
    backButton = new QPushButton("Назад", this);

    // Стилизация кнопок
    QString buttonStyle = R"(
        QPushButton {
            background: #B22222; /* Красный фон */
            color: #FFFFFF; /* Белый текст */
            border: none;
            border-radius: 10px;
            padding: 20px 40px; /* Большие кнопки */
            font-size: 18px;
            font-weight: bold;
            margin: 10px;
        }
        QPushButton:hover {
            background: #FF4500; /* Оранжевый при наведении */
        }
        QPushButton:pressed {
            background: #8B0000; /* Темно-красный при нажатии */
        }
    )";
    addButton->setStyleSheet(buttonStyle);
    backButton->setStyleSheet(buttonStyle);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(backButton);
    layout->addLayout(buttonLayout);

    // Подключаем сигналы кнопок
    connect(addButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(backButton, &QPushButton::clicked, this, &QDialog::reject);
}

QString AddContactDialog::getOnion() const {
    return onionInput->text();
}
void AddContactDialog::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void AddContactDialog::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPosition().toPoint() - dragPosition);
        event->accept();
    }
}