#pragma once
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QFrame>
#include "seating.h"

class RoomsPanel : public QWidget {
    Q_OBJECT
public:
    explicit RoomsPanel(AppData& data, QWidget* parent = nullptr)
        : QWidget(parent), appData(data)
    {
        setupUI();
    }

    void refresh() { populateTable(); }

private:
    AppData& appData;
    QTableWidget* table;
    QLineEdit* roomNumEdit;
    QSpinBox* capacitySpin;

    void setupUI() {
        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(20);
        mainLayout->setContentsMargins(24, 24, 24, 24);

        // Page header
        auto* header = new QLabel("Room Management");
        header->setStyleSheet("color:#f1f5f9; font-size:22px; font-weight:700; font-family:'Segoe UI';");
        mainLayout->addWidget(header);

        auto* subHeader = new QLabel("Add and manage examination rooms with seating capacity.");
        subHeader->setStyleSheet("color:#64748b; font-size:13px; font-family:'Segoe UI';");
        mainLayout->addWidget(subHeader);

        // Add form card
        auto* formCard = new QFrame;
        formCard->setStyleSheet(R"(
            QFrame {
                background: #1e2130;
                border: 1px solid #2a2d3a;
                border-radius: 12px;
            }
        )");
        auto* formLayout = new QHBoxLayout(formCard);
        formLayout->setContentsMargins(20, 16, 20, 16);
        formLayout->setSpacing(16);

        auto* roomLabel = new QLabel("Room No.");
        roomLabel->setStyleSheet("color:#94a3b8; font-size:12px; font-weight:600; font-family:'Segoe UI'; background:transparent;");
        roomNumEdit = new QLineEdit;
        roomNumEdit->setPlaceholderText("e.g. A101");
        roomNumEdit->setFixedHeight(38);
        roomNumEdit->setStyleSheet(fieldStyle());

        auto* capLabel = new QLabel("Capacity");
        capLabel->setStyleSheet("color:#94a3b8; font-size:12px; font-weight:600; font-family:'Segoe UI'; background:transparent;");
        capacitySpin = new QSpinBox;
        capacitySpin->setRange(1, 500);
        capacitySpin->setValue(30);
        capacitySpin->setFixedHeight(38);
        capacitySpin->setFixedWidth(100);
        capacitySpin->setStyleSheet(spinStyle());

        auto* addBtn = new QPushButton("+ Add Room");
        addBtn->setFixedHeight(38);
        addBtn->setCursor(Qt::PointingHandCursor);
        addBtn->setStyleSheet(primaryBtnStyle());

        auto* clearBtn = new QPushButton("Clear All");
        clearBtn->setFixedHeight(38);
        clearBtn->setCursor(Qt::PointingHandCursor);
        clearBtn->setStyleSheet(dangerBtnStyle());

        auto* fv1 = new QVBoxLayout; fv1->addWidget(roomLabel); fv1->addWidget(roomNumEdit);
        auto* fv2 = new QVBoxLayout; fv2->addWidget(capLabel); fv2->addWidget(capacitySpin);

        formLayout->addLayout(fv1, 2);
        formLayout->addLayout(fv2, 1);
        formLayout->addWidget(addBtn, 0, Qt::AlignBottom);
        formLayout->addWidget(clearBtn, 0, Qt::AlignBottom);
        mainLayout->addWidget(formCard);

        // Stats row
        auto* statsLayout = new QHBoxLayout;
        auto* countCard = makeStatCard("Total Rooms", "0", "#6366f1");
        auto* capCard   = makeStatCard("Total Capacity", "0", "#10b981");
        statsLayout->addWidget(countCard);
        statsLayout->addWidget(capCard);
        mainLayout->addLayout(statsLayout);

        // Table
        table = new QTableWidget;
        table->setColumnCount(4);
        table->setHorizontalHeaderLabels({"#", "Room No.", "Capacity", "Available"});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
        table->setColumnWidth(0, 50);
        table->verticalHeader()->setVisible(false);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setAlternatingRowColors(true);
        table->setStyleSheet(tableStyle());
        table->setShowGrid(false);
        table->setFocusPolicy(Qt::NoFocus);
        mainLayout->addWidget(table);

        connect(addBtn, &QPushButton::clicked, this, &RoomsPanel::addRoom);
        connect(clearBtn, &QPushButton::clicked, this, &RoomsPanel::clearRooms);
    }

    QWidget* makeStatCard(const QString& label, const QString& value, const QString& color) {
        auto* card = new QFrame;
        card->setStyleSheet(QString(R"(
            QFrame { background:#1e2130; border:1px solid #2a2d3a; border-radius:10px; }
        )"));
        auto* layout = new QHBoxLayout(card);
        layout->setContentsMargins(18, 14, 18, 14);
        auto* dot = new QLabel("●");
        dot->setStyleSheet(QString("color:%1; font-size:18px; background:transparent;").arg(color));
        auto* vl = new QVBoxLayout;
        auto* lbl = new QLabel(label);
        lbl->setStyleSheet("color:#64748b; font-size:11px; font-family:'Segoe UI'; background:transparent;");
        auto* val = new QLabel(value);
        val->setObjectName("statVal_" + label.simplified().replace(" ",""));
        val->setStyleSheet("color:#f1f5f9; font-size:22px; font-weight:700; font-family:'Segoe UI'; background:transparent;");
        vl->addWidget(lbl); vl->addWidget(val);
        layout->addWidget(dot); layout->addLayout(vl);
        return card;
    }

private slots:
    void addRoom() {
        QString rn = roomNumEdit->text().trimmed();
        if (rn.isEmpty()) { QMessageBox::warning(this, "Input Error", "Please enter a room number."); return; }
        for (auto& r : appData.rooms)
            if (QString::fromStdString(r.roomNumber) == rn) {
                QMessageBox::warning(this, "Duplicate", "Room already exists."); return;
            }
        if ((int)appData.rooms.size() >= MAX_ROOMS) {
            QMessageBox::warning(this, "Limit", "Maximum rooms reached."); return;
        }
        Room r; r.roomNumber = rn.toStdString(); r.capacity = capacitySpin->value(); r.available = r.capacity;
        appData.rooms.push_back(r);
        roomNumEdit->clear(); capacitySpin->setValue(30);
        populateTable();
        emit dataChanged();
    }

    void clearRooms() {
        if (appData.rooms.empty()) return;
        auto ans = QMessageBox::question(this, "Confirm", "Remove all rooms?");
        if (ans != QMessageBox::Yes) return;
        appData.rooms.clear();
        populateTable();
        emit dataChanged();
    }

    void populateTable() {
        table->setRowCount(0);
        int totalCap = 0;
        for (int i = 0; i < (int)appData.rooms.size(); i++) {
            auto& r = appData.rooms[i];
            totalCap += r.capacity;
            int row = table->rowCount(); table->insertRow(row);
            table->setItem(row, 0, centeredItem(QString::number(i+1)));
            table->setItem(row, 1, centeredItem(QString::fromStdString(r.roomNumber)));
            table->setItem(row, 2, centeredItem(QString::number(r.capacity)));
            table->setItem(row, 3, centeredItem(QString::number(r.available)));
            table->setRowHeight(row, 40);
        }
        // Update stat cards
        if (auto* w = findChild<QLabel*>("statVal_TotalRooms"))
            w->setText(QString::number(appData.rooms.size()));
        if (auto* w = findChild<QLabel*>("statVal_TotalCapacity"))
            w->setText(QString::number(totalCap));
    }

    QTableWidgetItem* centeredItem(const QString& text) {
        auto* item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#cbd5e1"));
        return item;
    }

    QString fieldStyle() { return R"(
        QLineEdit {
            background:#0f1117; border:1.5px solid #2a2d3a;
            border-radius:7px; color:#f1f5f9; font-size:13px;
            font-family:'Segoe UI'; padding:0 10px;
        }
        QLineEdit:focus { border:1.5px solid #6366f1; }
    )"; }

    QString spinStyle() { return R"(
        QSpinBox {
            background:#0f1117; border:1.5px solid #2a2d3a;
            border-radius:7px; color:#f1f5f9; font-size:13px;
            font-family:'Segoe UI'; padding:0 6px;
        }
        QSpinBox:focus { border:1.5px solid #6366f1; }
        QSpinBox::up-button, QSpinBox::down-button { width:18px; background:#2a2d3a; border:none; }
    )"; }

    QString primaryBtnStyle() { return R"(
        QPushButton {
            background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6);
            color:white; border:none; border-radius:7px;
            font-size:13px; font-weight:600; font-family:'Segoe UI'; padding:0 18px;
        }
        QPushButton:hover { background:#4f46e5; }
        QPushButton:pressed { background:#4338ca; }
    )"; }

    QString dangerBtnStyle() { return R"(
        QPushButton {
            background:#1e2130; color:#f87171; border:1.5px solid #3f2222;
            border-radius:7px; font-size:13px; font-weight:600;
            font-family:'Segoe UI'; padding:0 18px;
        }
        QPushButton:hover { background:#2d1f1f; }
    )"; }

    QString tableStyle() { return R"(
        QTableWidget {
            background:#0f1117; border:1px solid #2a2d3a;
            border-radius:10px; gridline-color:transparent;
            color:#cbd5e1; font-size:13px; font-family:'Segoe UI';
        }
        QTableWidget::item { padding:8px; border-bottom:1px solid #1e2130; }
        QTableWidget::item:selected { background:#6366f130; color:#f1f5f9; }
        QTableWidget::item:alternate { background:#13151e; }
        QHeaderView::section {
            background:#1e2130; color:#64748b; border:none;
            font-size:11px; font-weight:700; font-family:'Segoe UI';
            letter-spacing:0.5px; padding:10px 4px;
        }
    )"; }

signals:
    void dataChanged();
};
