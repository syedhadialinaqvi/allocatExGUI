#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QApplication>

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Exam Seating System");
        setFixedSize(420, 480);
        setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground);
        setupUI();
    }

private:
    QLineEdit* userEdit;
    QLineEdit* passEdit;
    QLabel* errorLabel;

    void setupUI() {
        auto* outer = new QVBoxLayout(this);
        outer->setContentsMargins(20, 20, 20, 20);

        auto* card = new QWidget(this);
        card->setObjectName("card");
        card->setStyleSheet(R"(
            #card {
                background: #0f1117;
                border-radius: 18px;
                border: 1px solid #2a2d3a;
            }
        )");

        auto* shadow = new QGraphicsDropShadowEffect;
        shadow->setBlurRadius(40);
        shadow->setOffset(0, 8);
        shadow->setColor(QColor(0, 0, 0, 180));
        card->setGraphicsEffect(shadow);

        auto* layout = new QVBoxLayout(card);
        layout->setSpacing(0);
        layout->setContentsMargins(40, 40, 40, 40);

        // Header accent bar
        auto* accentBar = new QWidget;
        accentBar->setFixedHeight(4);
        accentBar->setStyleSheet("background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6); border-radius:2px;");
        layout->addWidget(accentBar);
        layout->addSpacing(28);

        // Icon
        auto* iconLabel = new QLabel("📋");
        iconLabel->setAlignment(Qt::AlignCenter);
        iconLabel->setStyleSheet("font-size: 40px; background: transparent;");
        layout->addWidget(iconLabel);
        layout->addSpacing(12);

        // Title
        auto* title = new QLabel("Exam Seating System");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("color: #f1f5f9; font-size: 20px; font-weight: 700; font-family: 'Segoe UI'; background: transparent;");
        layout->addWidget(title);

        auto* subtitle = new QLabel("Sign in to continue");
        subtitle->setAlignment(Qt::AlignCenter);
        subtitle->setStyleSheet("color: #64748b; font-size: 13px; font-family: 'Segoe UI'; background: transparent;");
        layout->addWidget(subtitle);
        layout->addSpacing(32);

        // Username
        auto* userLabel = new QLabel("Username");
        userLabel->setStyleSheet("color: #94a3b8; font-size: 12px; font-weight: 600; font-family: 'Segoe UI'; letter-spacing: 0.5px; background: transparent;");
        layout->addWidget(userLabel);
        layout->addSpacing(6);

        userEdit = new QLineEdit;
        userEdit->setPlaceholderText("Enter username");
        userEdit->setFixedHeight(44);
        userEdit->setStyleSheet(R"(
            QLineEdit {
                background: #1e2130;
                border: 1.5px solid #2a2d3a;
                border-radius: 8px;
                color: #f1f5f9;
                font-size: 14px;
                font-family: 'Segoe UI';
                padding: 0 14px;
            }
            QLineEdit:focus {
                border: 1.5px solid #6366f1;
                background: #1e2130;
            }
            QLineEdit::placeholder { color: #475569; }
        )");
        layout->addWidget(userEdit);
        layout->addSpacing(16);

        // Password
        auto* passLabel = new QLabel("Password");
        passLabel->setStyleSheet("color: #94a3b8; font-size: 12px; font-weight: 600; font-family: 'Segoe UI'; letter-spacing: 0.5px; background: transparent;");
        layout->addWidget(passLabel);
        layout->addSpacing(6);

        passEdit = new QLineEdit;
        passEdit->setPlaceholderText("Enter password");
        passEdit->setEchoMode(QLineEdit::Password);
        passEdit->setFixedHeight(44);
        passEdit->setStyleSheet(userEdit->styleSheet());
        layout->addWidget(passEdit);
        layout->addSpacing(8);

        // Error label
        errorLabel = new QLabel("");
        errorLabel->setAlignment(Qt::AlignCenter);
        errorLabel->setStyleSheet("color: #f87171; font-size: 12px; font-family: 'Segoe UI'; background: transparent;");
        layout->addWidget(errorLabel);
        layout->addSpacing(20);

        // Login button
        auto* loginBtn = new QPushButton("Sign In");
        loginBtn->setFixedHeight(46);
        loginBtn->setCursor(Qt::PointingHandCursor);
        loginBtn->setStyleSheet(R"(
            QPushButton {
                background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6);
                color: white;
                border: none;
                border-radius: 8px;
                font-size: 15px;
                font-weight: 600;
                font-family: 'Segoe UI';
            }
            QPushButton:hover {
                background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #4f46e5,stop:1 #7c3aed);
            }
            QPushButton:pressed {
                background: #4338ca;
            }
        )");
        layout->addWidget(loginBtn);

        outer->addWidget(card);

        connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::tryLogin);
        connect(passEdit, &QLineEdit::returnPressed, this, &LoginDialog::tryLogin);
        connect(userEdit, &QLineEdit::returnPressed, this, &LoginDialog::tryLogin);
    }

private slots:
    void tryLogin() {
        if (userEdit->text() == "admin" && passEdit->text() == "admin123") {
            accept();
        } else {
            errorLabel->setText("⚠  Invalid credentials. Please try again.");
            passEdit->clear();
            passEdit->setFocus();
        }
    }
};
