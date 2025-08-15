#include "BottomPanel.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QIcon>
#include <QPropertyAnimation>

BottomPanel::BottomPanel(QWidget *parent)
    : QWidget(parent),
      chatButton(new QPushButton(this)),
      settingsButton(new QPushButton(this)) {

    // Создаем горизонтальный макет для кнопок
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(0);

    // Настройка кнопок
    chatButton->setFixedHeight(50);
    settingsButton->setFixedHeight(50);
    chatButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    settingsButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // Установка иконок
    chatButton->setIcon(QIcon(":/icons/chat.svg"));
    chatButton->setIconSize(QSize(30, 30));
    settingsButton->setIcon(QIcon(":/icons/settings.svg"));
    settingsButton->setIconSize(QSize(30, 30));

    // Базовый стиль кнопок
    QString defaultStyle = R"(
        QPushButton {
            background-color: #555555;
            border: none;
            padding: 5px;
            color: #FF5555;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #666666;
        }
    )";

    // Активный стиль кнопок с градиентом и тенью
    QString activeStyle = R"(
        QPushButton {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #FF7F7F, /* Светло-красный */
                stop:1 #FF5555  /* Ярко-красный */
            );
            border: none;
            padding: 5px;
            color: #FFFFFF;
            font-weight: bold;
            font-size: 14px;
            box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.3); /* Тень */
        }
    )";

    // Применяем базовый стиль к кнопкам
    chatButton->setStyleSheet(defaultStyle);
    settingsButton->setStyleSheet(defaultStyle);

    // Добавляем кнопки в макет
    buttonLayout->addWidget(chatButton);
    buttonLayout->addWidget(settingsButton);

    // Создаем вертикальный макет для всей панели
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    // Фиксируем высоту панели
    this->setFixedHeight(50);

    // Подключаем сигналы к слотам
    connect(chatButton, &QPushButton::clicked, this, &BottomPanel::onChatButtonClicked);
    connect(settingsButton, &QPushButton::clicked, this, &BottomPanel::onSettingsButtonClicked);

    // Устанавливаем стиль активной кнопки для "Chat" при загрузке
    onChatButtonClicked(); // Имитируем нажатие на кнопку "Chat"
}

void BottomPanel::onChatButtonClicked() {
    emit chatButtonClicked();  // Испускаем сигнал

    // Плавная анимация фона для кнопки "Chat"
    QPropertyAnimation *animation = new QPropertyAnimation(chatButton, "styleSheet");
    animation->setDuration(200); // Продолжительность анимации (в миллисекундах)
    animation->setStartValue(chatButton->styleSheet());
    animation->setEndValue(R"(
        QPushButton {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #FF7F7F,
                stop:1 #FF5555
            );
            border: none;
            padding: 5px;
            color: #FFFFFF;
            font-weight: bold;
            font-size: 14px;
            box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.3);
        }
    )");
    animation->start(QAbstractAnimation::DeleteWhenStopped);

    // Возвращаем базовый стиль для кнопки "Settings"
    settingsButton->setStyleSheet(R"(
        QPushButton {
            background-color: #555555;
            border: none;
            padding: 5px;
            color: #FF5555;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #666666;
        }
    )");
}

void BottomPanel::onSettingsButtonClicked() {
    emit settingsButtonClicked();  // Испускаем сигнал

    // Плавная анимация фона для кнопки "Settings"
    QPropertyAnimation *animation = new QPropertyAnimation(settingsButton, "styleSheet");
    animation->setDuration(200); // Продолжительность анимации (в миллисекундах)
    animation->setStartValue(settingsButton->styleSheet());
    animation->setEndValue(R"(
        QPushButton {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #FF7F7F,
                stop:1 #FF5555
            );
            border: none;
            padding: 5px;
            color: #FFFFFF;
            font-weight: bold;
            font-size: 14px;
            box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.3);
        }
    )");
    animation->start(QAbstractAnimation::DeleteWhenStopped);

    // Возвращаем базовый стиль для кнопки "Chat"
    chatButton->setStyleSheet(R"(
        QPushButton {
            background-color: #555555;
            border: none;
            padding: 5px;
            color: #FF5555;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #666666;
        }
    )");
}