#include "signinpage.h"
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QSettings>
#include <QFile>
#include <QMessageBox>
#include "dashboardpage.h"
#include "mainwindow.h"
#include <QPainter>
#include <sqlite3.h>

SignInPage::SignInPage(QWidget *parent) : QWidget(parent)
{
    QLabel *titleLabel = new QLabel("Welcome Back", this);
    titleLabel->setFont(QFont("Times New Roman", 30));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: white;");

    QLabel *usernameLabel = new QLabel("Username:", this);
    usernameLineEdit = new QLineEdit(this);
    usernameLineEdit->setFixedSize(200, 30);
    usernameLabel->setFont(QFont("Arial", 15));
    usernameLabel->setStyleSheet("color: white;");

    QLabel *passwordLabel = new QLabel("Password:", this);
    passwordLineEdit = new QLineEdit(this);
    passwordLineEdit->setFixedSize(200, 30);
    passwordLineEdit->setEchoMode(QLineEdit::Password);
    passwordLabel->setFont(QFont("Arial", 15));
    passwordLabel->setStyleSheet("color: white;");

    QPushButton *signInButton = new QPushButton("Sign In", this);
    signInButton->setFixedSize(100, 30);
    signInButton->setStyleSheet("background-color: green; color: white;");

    connect(signInButton, &QPushButton::clicked, this, &SignInPage::signIn);

    QPushButton *backButton = new QPushButton("Back", this);
    connect(backButton, &QPushButton::clicked, this, &SignInPage::goBackToMainPage);
    backButton->setFixedSize(100, 30);
    backButton->setStyleSheet("background-color: red; color: white;");

    QGridLayout *layout = new QGridLayout;
    layout->addWidget(titleLabel, 0, 0, 1, 2, Qt::AlignCenter);

    // Add stretch to push everything down
    layout->setRowStretch(1, 1); // This creates a stretchable empty space

    // Add the username label and line edit
    layout->addWidget(usernameLabel, 2, 0);
    layout->addWidget(usernameLineEdit, 2, 1);

    // Add the password label and line edit
    layout->addWidget(passwordLabel, 3, 0);
    layout->addWidget(passwordLineEdit, 3, 1);

    // Add the sign in and back buttons
    layout->addWidget(signInButton, 4, 0, 1, 2, Qt::AlignCenter);
    layout->addWidget(backButton, 5, 0, 1, 2, Qt::AlignCenter);

    layout->setContentsMargins(50, 20, 50, 20);
    setLayout(layout);

}

void SignInPage::goBackToMainPage()
{
    MainWindow *mainWindow = new MainWindow;
    this->hide(); // Hide the sign-in page
    mainWindow->show(); // Show the main page
}

int SignInPage::validateUserCredentials(const QString &username, const QString &password)
{
    sqlite3* db;
    const char* dbPath = "C:/Users/Dalton/Downloads/TerminalFit/Users.db";
    if (sqlite3_open(dbPath, &db) == SQLITE_OK) {
        const char* sql = "SELECT Password FROM Users WHERE Username = ?";
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);

            if (sqlite3_step(stmt) == SQLITE_ROW) {
                QString dbPassword = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                sqlite3_finalize(stmt);
                sqlite3_close(db);
                return (dbPassword == password) ? 0 : 1; // 0: valid, 1: incorrect password
            } else {
                // Username not found
                sqlite3_finalize(stmt);
                sqlite3_close(db);
                return 2;
            }
        }
        sqlite3_close(db);
    }
    return 2;
}

void SignInPage::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap backgroundImage("C:/Users/Dalton/Downloads/TerminalFit/image.png");
    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    QWidget::paintEvent(event); // Call the base class implementation
}
void SignInPage::signIn()
{
    QString enteredUsername = usernameLineEdit->text();
    QString enteredPassword = passwordLineEdit->text();

    int result = validateUserCredentials(enteredUsername, enteredPassword);

    switch (result)
    {
    case 0: // Credentials are valid
    {
        DashboardPage *dashboardPage = new DashboardPage;
        dashboardPage->setCurrentUser(enteredUsername);
        this->hide();
        dashboardPage->show();
        break;
    }
    case 1: // Incorrect password
        QMessageBox::warning(this, "Error", "Wrong password");
        break;
    case 2: // User not found
        QMessageBox::warning(this, "Error", "User not found");
        break;
    }
}



