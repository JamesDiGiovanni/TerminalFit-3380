#ifndef SIGNINPAGE_H
#define SIGNINPAGE_H

#include <QLabel>
#include <QLineEdit>
#include <QWidget>

// An enum class to represent different validation results.
enum class ValidationResult
{
    UserNotFound,
    IncorrectPassword,
    Valid
};

class SignInPage : public QWidget
{
    Q_OBJECT

public:
    explicit SignInPage(QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private slots:
    void goBackToMainPage();
    int validateUserCredentials(const QString &username, const QString &password);

public slots:
    void signIn();

private:
    QLabel *usernameLabel;
    QLineEdit *usernameLineEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;
};

#endif // SIGNINPAGE_H

