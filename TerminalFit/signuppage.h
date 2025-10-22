#ifndef SIGNUPPage_H
#define SIGNUPPage_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QGridLayout>
#include <QPixmap>
#include <QMessageBox>

class SignUpPage : public QWidget
{
    Q_OBJECT


public:
    explicit SignUpPage(QWidget *parent = nullptr);

private slots:
    void saveUserDataToFile(const QString &username, const QString &password);
    void goBackToMainPage();
    void goToDashboard();
    bool doesUserExist(const QString &username);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QLabel *titleLabel;

    QLabel *nameLabel;
    QLineEdit *nameLineEdit;

    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;

    QPushButton *signupButton;
};

#endif // SIGNUPPaget_H

