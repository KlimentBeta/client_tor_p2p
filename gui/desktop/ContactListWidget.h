#ifndef CONTACTLISTWIDGET_H
#define CONTACTLISTWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QShowEvent>

class ContactListWidget : public QWidget {
    Q_OBJECT

public:
    ContactListWidget(QWidget *parent = nullptr);
    void addContact(const QString &onion);
    void updateButtonPosition(); // Уже публичный

signals:
    void contactClicked(QListWidgetItem *item);

private slots:
    void onAddContact();

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override; // Добавляем для отслеживания изменения размера

private:
    QListWidget *contactsList;
    QPushButton *addButton;
};

#endif // CONTACTLISTWIDGET_H