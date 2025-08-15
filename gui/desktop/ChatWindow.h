#ifndef CHATWINDOW_H
#define CHATWINDOW_H

#include <QWidget>
#include <QSplitter>
#include "ContactListWidget.h"
#include "ChatAreaWidget.h"
#include "../../core/contact/Contact.h"

class ChatWindow : public QWidget {
    Q_OBJECT

public:
    ChatWindow(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void restrictSplitter(int pos, int index);
    void onContactClicked(QListWidgetItem *item);

private:
    ContactListWidget *contactListWidget;
    ChatAreaWidget *chatAreaWidget;
    QSplitter *splitter;
};

#endif // CHATWINDOW_H