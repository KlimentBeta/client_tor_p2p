#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "ChatWindow.h"
#include "SettingsWindow.h"
#include "BottomPanel.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUI();

    QStackedWidget *stackedWidget;  // Виджет для переключения между окнами
    ChatWindow *chatWindow;         // Окно чатов
    SettingsWindow *settingsWindow; // Окно настроек
    BottomPanel *bottomPanel;       // Нижняя панель
};

#endif // MAINWINDOW_H