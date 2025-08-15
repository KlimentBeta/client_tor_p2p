#ifndef BOTTOMPANEL_H
#define BOTTOMPANEL_H

#include <QWidget>
#include <QPushButton>
#include <QStyle>

class BottomPanel : public QWidget {
    Q_OBJECT

public:
    explicit BottomPanel(QWidget *parent = nullptr);

signals:
    void chatButtonClicked();       // Сигнал для кнопки "Chat"
    void settingsButtonClicked();  // Сигнал для кнопки "Settings"

private slots:
    void onChatButtonClicked();       // Приватный слот для обработки клика
    void onSettingsButtonClicked();  // Приватный слот для обработки клика

private:
    QPushButton *chatButton;
    QPushButton *settingsButton;
};

#endif // BOTTOMPANEL_H