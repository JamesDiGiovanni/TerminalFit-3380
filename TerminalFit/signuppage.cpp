#include "signuppage.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout> // Include QHBoxLayout
#include <QSettings>
#include <QFile>
#include <QTextStream>
#include <QFormLayout>
#include "dashboardpage.h"
#include "mainwindow.h"
#include <QPainter>
#include <sqlite3.h>
#include <iostream>

SignUpPage::SignUpPage(QWidget *parent) : QWidget(parent)
{
    QLabel *titleLabel = new QLabel("Welcome to Terminal Fitness", this);
    titleLabel->setFont(QFont("Times New Roman", 30));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: white;");

    nameLabel = new QLabel("Username:", this);
    nameLineEdit = new QLineEdit(this);
    nameLineEdit->setFixedSize(200, 30);
    nameLabel->setFont(QFont("Arial", 15));
    nameLabel->setStyleSheet("color: white;");

    QLabel *passwordLabel = new QLabel("Password:", this);
    passwordLineEdit = new QLineEdit(this);
    passwordLineEdit->setFixedSize(200, 30);
    passwordLineEdit->setEchoMode(QLineEdit::Password);
    passwordLabel->setFont(QFont("Arial", 15));
    passwordLabel->setStyleSheet("color: white;");

    signupButton = new QPushButton("Sign Up", this);
    signupButton->setFixedSize(100, 30);
    connect(signupButton, &QPushButton::clicked, this, &SignUpPage::goToDashboard);

    QPushButton *backButton = new QPushButton("Back", this);
    connect(backButton, &QPushButton::clicked, this, &SignUpPage::goBackToMainPage);
    backButton->setFixedSize(100, 30);

    QGridLayout *layout = new QGridLayout;

    // Add the title label
    layout->addWidget(titleLabel, 0, 0, 1, 2, Qt::AlignCenter);

    // Add stretch to push everything down
    layout->setRowStretch(1, 1); // This will create a stretchable empty space

    // Add the username label and line edit
    layout->addWidget(nameLabel, 2, 0);
    layout->addWidget(nameLineEdit, 2, 1);

    // Add the password label and line edit
    layout->addWidget(passwordLabel, 3, 0);
    layout->addWidget(passwordLineEdit, 3, 1);

    // Add the sign up and back buttons
    layout->addWidget(signupButton, 4, 0, 1, 2, Qt::AlignCenter);
    layout->addWidget(backButton, 5, 0, 1, 2, Qt::AlignCenter);

    // Set margins and spacing
    layout->setContentsMargins(50, 20, 50, 20);

    setLayout(layout);
   ;

    setLayout(layout);

    signupButton->setStyleSheet("background-color: #4CAF50; color: white; border: none; padding: 5px 20px;");
    backButton->setStyleSheet("background-color: #f44336; color: white; border: none; padding: 5px 20px;");

    layout->setContentsMargins(50, 20, 50, 20);

    QPixmap appIcon("C:/Users/Dalton/Downloads/imaget.png");
    setWindowIcon(appIcon);

    setLayout(layout);
}
void SignUpPage::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap backgroundImage("C:/Users/Dalton/Downloads/TerminalFit/image.png");
    painter.drawPixmap(0, 0, width(), height(), backgroundImage);

    QWidget::paintEvent(event); // Call the base class implementation
}
void SignUpPage::saveUserDataToFile(const QString &username, const QString &password)
{
    sqlite3* db;
    const char* dbPath = "C:/Users/Dalton/Downloads/TerminalFit/Users.db";
    if (sqlite3_open(dbPath, &db) == SQLITE_OK) {
        const char* sql = "INSERT INTO Users (Username, Password) VALUES (?, ?)";
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, password.toUtf8().constData(), -1, SQLITE_TRANSIENT);

            if (sqlite3_step(stmt) != SQLITE_DONE) {
                std::cerr << "insertion error" << std::endl;
            }

            sqlite3_finalize(stmt);
        } else {
            std::cerr << "syntax error" << std::endl;
        }

        sqlite3_close(db);
    } else {
        std::cerr << "query failed" << std::endl;
    }
}

void SignUpPage::goBackToMainPage()
{
    MainWindow *mainWindow = new MainWindow;
    this->hide(); // Hide the sign-up height
    mainWindow->show(); // Show the main pheight
}

bool SignUpPage::doesUserExist(const QString &username)
{
    sqlite3* db;
    const char* dbPath = "C:/Users/Dalton/Downloads/TerminalFit/Users.db";
    bool userExists = false;

    if (sqlite3_open(dbPath, &db) == SQLITE_OK) {
        const char* sql = "SELECT COUNT(*) FROM users WHERE username = ?";
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);

            if (sqlite3_step(stmt) == SQLITE_ROW) {
                int count = sqlite3_column_int(stmt, 0);
                if (count > 0) {
                    userExists = true;
                }

                sqlite3_finalize(stmt);
            }

            sqlite3_close(db);
        }
    }

    return userExists;
}
void SignUpPage::goToDashboard()
{
    // Get the user data from the QLineEdit widgets
    QString username = nameLineEdit->text();
    QString password = passwordLineEdit->text();

    // Check if the user already exists
    if (doesUserExist(username))
    {
        // Display an error
        QMessageBox::warning(this, "Error", "User already exists");
        return;
    }

    // Save the user information
    saveUserDataToFile(username, password);

    // Navigate to the dashboard pheight
    DashboardPage *dashboardPage = new DashboardPage;
    dashboardPage->setCurrentUser(username);
    this->hide(); // Hide the sign-up pheight
    dashboardPage->show(); // Show the dashboard pheight
}


