#include "SettingsWindow.h"
#include <QVBoxLayout>
#include <QLabel>

SettingsWindow::SettingsWindow(QWidget *parent) : QWidget(parent) {
    // Устанавливаем градиентный фон
    setStyleSheet(R"(
        QWidget {
            background: qlineargradient(
                x1:0, y1:0, x2:0, y2:1,
                stop:0 #424242,  /* Светло-серый сверху */
                stop:1 #212121   /* Темно-серый снизу */
            );
        }
    )");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Добавляем метку "Настройки" по центру
    QLabel *label = new QLabel("Настройки", this);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("font-size: 24px; color: #B0B0B0;");
    layout->addWidget(label);
}