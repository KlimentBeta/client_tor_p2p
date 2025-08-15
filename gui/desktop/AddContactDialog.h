// AddContactDialog.h
#ifndef ADDCONTACTDIALOG_H
#define ADDCONTACTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMouseEvent>

class AddContactDialog : public QDialog {
    Q_OBJECT

public:
    explicit AddContactDialog(QWidget *parent = nullptr);
    QString getOnion() const;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QPoint dragPosition;
    QLineEdit *onionInput;
    QPushButton *addButton;
    QPushButton *backButton;
};

#endif // ADDCONTACTDIALOG_H