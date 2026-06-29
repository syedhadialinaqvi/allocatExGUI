#pragma once
#include <QMainWindow>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include "seating.h"
#include "roomspanel.h"
#include "classespanel.h"
#include "invigilatorspanel.h"
#include "seatingpanel.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Exam Seating System");
        setMinimumSize(1100, 700);
        resize(1200, 760);
        setupUI();
    }

private:
    AppData appData;
    QStackedWidget* stack;
    RoomsPanel* roomsPanel;
    ClassesPanel* classesPanel;
    InvigilatorsPanel* invigPanel;
    SeatingPanel* seatingPanel;
    QVector<QPushButton*> navBtns;

    struct NavItem { QString icon; QString label; int page; };

    void setupUI() {
        setStyleSheet("QMainWindow { background: #0f1117; }");

        auto* central = new QWidget;
        central->setStyleSheet("background:#0f1117;");
        setCentralWidget(central);

        auto* root = new QHBoxLayout(central);
        root->setSpacing(0);
        root->setContentsMargins(0, 0, 0, 0);

        // ─── Sidebar ──────────────────────────────
        auto* sidebar = new QWidget;
        sidebar->setFixedWidth(220);
        sidebar->setStyleSheet("background:#080b12; border-right:1px solid #1a1d27;");

        auto* sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(0, 0, 0, 0);
        sideLayout->setSpacing(0);

        // Logo area
        auto* logoArea = new QWidget;
        logoArea->setFixedHeight(80);
        logoArea->setStyleSheet("background:#080b12;");
        auto* logoLayout = new QVBoxLayout(logoArea);
        logoLayout->setContentsMargins(20, 0, 20, 0);
        logoLayout->setAlignment(Qt::AlignVCenter);

        auto* logoRow = new QHBoxLayout;
        auto* logoIcon = new QLabel("📋");
        logoIcon->setStyleSheet("font-size:22px; background:transparent;");
        auto* logoText = new QLabel("ExamSeat");
        logoText->setStyleSheet("color:#f1f5f9; font-size:17px; font-weight:700; font-family:'Segoe UI'; background:transparent; letter-spacing:-0.3px;");
        auto* logoSub = new QLabel("Pro");
        logoSub->setStyleSheet("color:#6366f1; font-size:11px; font-weight:700; font-family:'Segoe UI'; background:transparent;");

        auto* logoTextVL = new QVBoxLayout;
        auto* logoNameRow = new QHBoxLayout;
        logoNameRow->setSpacing(4);
        logoNameRow->addWidget(logoText);
        logoNameRow->addWidget(logoSub);
        logoNameRow->addStretch();
        logoTextVL->addLayout(logoNameRow);

        logoRow->setSpacing(10);
        logoRow->addWidget(logoIcon);
        logoRow->addLayout(logoTextVL);
        logoLayout->addLayout(logoRow);
        sideLayout->addWidget(logoArea);

        // Divider
        auto* div = new QFrame; div->setFrameShape(QFrame::HLine);
        div->setStyleSheet("color:#1a1d27; background:#1a1d27;"); div->setFixedHeight(1);
        sideLayout->addWidget(div);
        sideLayout->addSpacing(12);

        // Nav section label
        auto* navLabel = new QLabel("  MANAGEMENT");
        navLabel->setStyleSheet("color:#334155; font-size:10px; font-weight:700; font-family:'Segoe UI'; letter-spacing:1px; background:transparent;");
        sideLayout->addWidget(navLabel);
        sideLayout->addSpacing(6);

        // Nav buttons
        QVector<NavItem> navItems = {
            {"🏛", "Rooms",        0},
            {"🎓", "Classes",      1},
            {"👤", "Invigilators", 2},
            {"📋", "Seating Plan", 3},
        };
        for (auto& ni : navItems) {
            auto* btn = makeNavBtn(ni.icon, ni.label, ni.page);
            sideLayout->addWidget(btn);
            navBtns.append(btn);
        }

        sideLayout->addStretch();

        // Bottom user badge
        auto* userBadge = new QWidget;
        userBadge->setStyleSheet("background:#080b12;");
        auto* userLayout = new QHBoxLayout(userBadge);
        userLayout->setContentsMargins(16, 14, 16, 14);
        auto* avatar = new QLabel("A");
        avatar->setFixedSize(32, 32);
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setStyleSheet("background:#6366f1;color:white;border-radius:16px;font-size:14px;font-weight:700;font-family:'Segoe UI';");
        auto* userInfo = new QVBoxLayout;
        auto* uname = new QLabel("Admin");
        uname->setStyleSheet("color:#f1f5f9;font-size:13px;font-weight:600;font-family:'Segoe UI';background:transparent;");
        auto* urole = new QLabel("Administrator");
        urole->setStyleSheet("color:#475569;font-size:11px;font-family:'Segoe UI';background:transparent;");
        userInfo->addWidget(uname); userInfo->addWidget(urole);
        userLayout->addWidget(avatar); userLayout->addLayout(userInfo); userLayout->addStretch();
        sideLayout->addWidget(userBadge);

        root->addWidget(sidebar);

        // ─── Content area ─────────────────────────
        auto* contentArea = new QWidget;
        contentArea->setStyleSheet("background:#0f1117;");
        auto* contentLayout = new QVBoxLayout(contentArea);
        contentLayout->setContentsMargins(0, 0, 0, 0);
        contentLayout->setSpacing(0);

        stack = new QStackedWidget;
        stack->setStyleSheet("background:#0f1117;");

        roomsPanel   = new RoomsPanel(appData);
        classesPanel = new ClassesPanel(appData);
        invigPanel   = new InvigilatorsPanel(appData);
        seatingPanel = new SeatingPanel(appData);

        stack->addWidget(roomsPanel);
        stack->addWidget(classesPanel);
        stack->addWidget(invigPanel);
        stack->addWidget(seatingPanel);

        contentLayout->addWidget(stack);
        root->addWidget(contentArea, 1);

        // Activate first nav
        activateNav(0);

        // Connect signals
        connect(roomsPanel,   &RoomsPanel::dataChanged,       this, &MainWindow::onDataChanged);
        connect(classesPanel, &ClassesPanel::dataChanged,     this, &MainWindow::onDataChanged);
        connect(invigPanel,   &InvigilatorsPanel::dataChanged, this, &MainWindow::onDataChanged);
    }

    QPushButton* makeNavBtn(const QString& icon, const QString& label, int page) {
        auto* btn = new QPushButton(QString("  %1   %2").arg(icon).arg(label));
        btn->setFixedHeight(42);
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(navBtnStyle(false));
        connect(btn, &QPushButton::clicked, this, [this, page]() { activateNav(page); });
        return btn;
    }

    void activateNav(int page) {
        stack->setCurrentIndex(page);
        for (int i = 0; i < navBtns.size(); i++) {
            navBtns[i]->setChecked(i == page);
            navBtns[i]->setStyleSheet(navBtnStyle(i == page));
        }
        // Refresh the activated panel
        switch (page) {
            case 0: roomsPanel->refresh();   break;
            case 1: classesPanel->refresh(); break;
            case 2: invigPanel->refresh();   break;
            case 3: seatingPanel->refresh(); break;
        }
    }

    QString navBtnStyle(bool active) {
        if (active) {
            return R"(
                QPushButton {
                    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1a1d2e,stop:1 #1e213a);
                    color: #818cf8;
                    border: none;
                    border-left: 3px solid #6366f1;
                    text-align: left;
                    font-size: 13px;
                    font-weight: 600;
                    font-family: 'Segoe UI';
                    padding-left: 17px;
                }
            )";
        }
        return R"(
            QPushButton {
                background: transparent;
                color: #475569;
                border: none;
                border-left: 3px solid transparent;
                text-align: left;
                font-size: 13px;
                font-weight: 500;
                font-family: 'Segoe UI';
                padding-left: 17px;
            }
            QPushButton:hover {
                background: #13151e;
                color: #94a3b8;
            }
        )";
    }

private slots:
    void onDataChanged() {
        // keep panels in sync
        appData.planGenerated = false;
        appData.seatingPlan.clear();
        // reset room available counts
        for (auto& r : appData.rooms) r.available = r.capacity;
    }
};
