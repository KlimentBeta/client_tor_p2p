#include "MainWindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QScreen>
#include <QGuiApplication>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      stackedWidget(new QStackedWidget(this)),
      chatWindow(new ChatWindow(this)),
      settingsWindow(new SettingsWindow(this)),
      bottomPanel(new BottomPanel(this)) {
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Устанавливаем начальный размер окна
    resize(1200, 700);

    // Создаем центральный виджет
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Устанавливаем градиентный фон для центрального виджета
    centralWidget->setStyleSheet(R"(
        QWidget {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #424242,  /* Светло-серый сверху */
                stop:1 #212121   /* Темно-серый снизу */
            );
        }
    )");

    // Добавляем виджеты в QStackedWidget
    stackedWidget->addWidget(chatWindow);      // Индекс 0 — чаты
    stackedWidget->addWidget(settingsWindow); // Индекс 1 — настройки

    // Устанавливаем начальное окно (чаты)
    stackedWidget->setCurrentIndex(0);

    // Добавляем QStackedWidget в основной макет
    layout->addWidget(stackedWidget);

    // Добавляем нижнюю панель
    layout->addWidget(bottomPanel);

    // Устанавливаем центральный виджет
    setCentralWidget(centralWidget);

    // Подключаем сигналы нижней панели
    connect(bottomPanel, &BottomPanel::chatButtonClicked, [this]() {
        stackedWidget->setCurrentIndex(0);  // Переключаемся на чаты
    });

    connect(bottomPanel, &BottomPanel::settingsButtonClicked, [this]() {
        stackedWidget->setCurrentIndex(1);  // Переключаемся на настройки
    });
}