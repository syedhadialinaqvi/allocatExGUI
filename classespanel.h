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

class ClassesPanel : public QWidget {
    Q_OBJECT
public:
    explicit ClassesPanel(AppData& data, QWidget* parent = nullptr)
        : QWidget(parent), appData(data)
    { setupUI(); }

    void refresh() { populateTable(); }

private:
    AppData& appData;
    QTableWidget* table;
    QLineEdit* classNameEdit;
    QLineEdit* prefixEdit;
    QSpinBox* startSpin;
    QSpinBox* endSpin;

    void setupUI() {
        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(20);
        mainLayout->setContentsMargins(24, 24, 24, 24);

        auto* header = new QLabel("Classes & Students");
        header->setStyleSheet("color:#f1f5f9; font-size:22px; font-weight:700; font-family:'Segoe UI';");
        mainLayout->addWidget(header);

        auto* sub = new QLabel("Register classes with student roll number ranges.");
        sub->setStyleSheet("color:#64748b; font-size:13px; font-family:'Segoe UI';");
        mainLayout->addWidget(sub);

        // Form
        auto* formCard = new QFrame;
        formCard->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:12px;}");
        auto* fg = new QVBoxLayout(formCard);
        fg->setContentsMargins(20, 16, 20, 16);
        fg->setSpacing(12);

        auto* row1 = new QHBoxLayout;
        row1->setSpacing(14);

        classNameEdit = new QLineEdit; classNameEdit->setPlaceholderText("e.g. BSEF23M");
        classNameEdit->setFixedHeight(38); classNameEdit->setStyleSheet(fieldStyle());
        prefixEdit = new QLineEdit; prefixEdit->setPlaceholderText("e.g. BSEF23F");
        prefixEdit->setFixedHeight(38); prefixEdit->setStyleSheet(fieldStyle());

        auto* c1 = new QVBoxLayout;
        auto* l1 = new QLabel("Class Name"); l1->setStyleSheet(labelStyle());
        c1->addWidget(l1); c1->addWidget(classNameEdit);

        auto* c2 = new QVBoxLayout;
        auto* l2 = new QLabel("Roll Prefix"); l2->setStyleSheet(labelStyle());
        c2->addWidget(l2); c2->addWidget(prefixEdit);

        row1->addLayout(c1,2); row1->addLayout(c2,2);

        auto* row2 = new QHBoxLayout;
        row2->setSpacing(14);

        startSpin = new QSpinBox; startSpin->setRange(1,9999); startSpin->setValue(1);
        startSpin->setFixedHeight(38); startSpin->setStyleSheet(spinStyle());
        endSpin   = new QSpinBox; endSpin->setRange(1,9999);   endSpin->setValue(50);
        endSpin->setFixedHeight(38); endSpin->setStyleSheet(spinStyle());

        auto* c3 = new QVBoxLayout;
        auto* l3 = new QLabel("Start Roll No."); l3->setStyleSheet(labelStyle());
        c3->addWidget(l3); c3->addWidget(startSpin);

        auto* c4 = new QVBoxLayout;
        auto* l4 = new QLabel("End Roll No."); l4->setStyleSheet(labelStyle());
        c4->addWidget(l4); c4->addWidget(endSpin);

        auto* addBtn = new QPushButton("+ Add Class");
        addBtn->setFixedHeight(38); addBtn->setCursor(Qt::PointingHandCursor);
        addBtn->setStyleSheet(primaryBtnStyle());

        auto* clearBtn = new QPushButton("Clear All");
        clearBtn->setFixedHeight(38); clearBtn->setCursor(Qt::PointingHandCursor);
        clearBtn->setStyleSheet(dangerBtnStyle());

        auto* c5 = new QVBoxLayout;
        auto* lBlank = new QLabel(""); lBlank->setStyleSheet("background:transparent;");
        c5->addWidget(lBlank); c5->addWidget(addBtn);

        auto* c6 = new QVBoxLayout;
        auto* lBlank2 = new QLabel(""); lBlank2->setStyleSheet("background:transparent;");
        c6->addWidget(lBlank2); c6->addWidget(clearBtn);

        row2->addLayout(c3,1); row2->addLayout(c4,1); row2->addLayout(c5,0); row2->addLayout(c6,0);

        fg->addLayout(row1);
        fg->addLayout(row2);
        mainLayout->addWidget(formCard);

        // Stats
        auto* statsRow = new QHBoxLayout;
        statsRow->addWidget(makeStatCard("Total Classes", "classCount", "#f59e0b"));
        statsRow->addWidget(makeStatCard("Total Students", "studentCount", "#10b981"));
        mainLayout->addLayout(statsRow);

        // Table
        table = new QTableWidget;
        table->setColumnCount(6);
        table->setHorizontalHeaderLabels({"#", "Class Name", "Roll Prefix", "Start", "End", "Students"});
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

        connect(addBtn, &QPushButton::clicked, this, &ClassesPanel::addClass);
        connect(clearBtn, &QPushButton::clicked, this, &ClassesPanel::clearClasses);
    }

    QWidget* makeStatCard(const QString& label, const QString& objName, const QString& color) {
        auto* card = new QFrame;
        card->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:10px;}");
        auto* layout = new QHBoxLayout(card);
        layout->setContentsMargins(18, 14, 18, 14);
        auto* dot = new QLabel("●");
        dot->setStyleSheet(QString("color:%1;font-size:18px;background:transparent;").arg(color));
        auto* vl = new QVBoxLayout;
        auto* lbl = new QLabel(label);
        lbl->setStyleSheet("color:#64748b;font-size:11px;font-family:'Segoe UI';background:transparent;");
        auto* val = new QLabel("0");
        val->setObjectName(objName);
        val->setStyleSheet("color:#f1f5f9;font-size:22px;font-weight:700;font-family:'Segoe UI';background:transparent;");
        vl->addWidget(lbl); vl->addWidget(val);
        layout->addWidget(dot); layout->addLayout(vl);
        return card;
    }

private slots:
    void addClass() {
        QString cn = classNameEdit->text().trimmed();
        QString pfx = prefixEdit->text().trimmed();
        if (cn.isEmpty() || pfx.isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Class name and prefix required."); return;
        }
        if (startSpin->value() > endSpin->value()) {
            QMessageBox::warning(this, "Input Error", "Start roll must be ≤ end roll."); return;
        }
        if ((int)appData.classes.size() >= MAX_CLASSES) {
            QMessageBox::warning(this, "Limit", "Maximum classes reached."); return;
        }
        StudentClass cls;
        cls.className = cn.toStdString();
        cls.rollPrefix = pfx.toStdString();
        cls.startRoll = startSpin->value();
        cls.endRoll   = endSpin->value();
        cls.studentCount = cls.endRoll - cls.startRoll + 1;
        appData.classes.push_back(cls);
        classNameEdit->clear(); prefixEdit->clear();
        startSpin->setValue(1); endSpin->setValue(50);
        populateTable();
        emit dataChanged();
    }

    void clearClasses() {
        if (appData.classes.empty()) return;
        if (QMessageBox::question(this, "Confirm", "Remove all classes?") != QMessageBox::Yes) return;
        appData.classes.clear();
        populateTable();
        emit dataChanged();
    }

    void populateTable() {
        table->setRowCount(0);
        int total = 0;
        for (int i = 0; i < (int)appData.classes.size(); i++) {
            auto& c = appData.classes[i];
            total += c.studentCount;
            int row = table->rowCount(); table->insertRow(row);
            table->setItem(row, 0, ci(QString::number(i+1)));
            table->setItem(row, 1, ci(QString::fromStdString(c.className)));
            table->setItem(row, 2, ci(QString::fromStdString(c.rollPrefix)));
            table->setItem(row, 3, ci(QString::number(c.startRoll)));
            table->setItem(row, 4, ci(QString::number(c.endRoll)));
            table->setItem(row, 5, ci(QString::number(c.studentCount)));
            table->setRowHeight(row, 40);
        }
        if (auto* w = findChild<QLabel*>("classCount")) w->setText(QString::number(appData.classes.size()));
        if (auto* w = findChild<QLabel*>("studentCount")) w->setText(QString::number(total));
    }

    QTableWidgetItem* ci(const QString& text) {
        auto* item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#cbd5e1"));
        return item;
    }

    QString labelStyle() { return "color:#94a3b8;font-size:12px;font-weight:600;font-family:'Segoe UI';background:transparent;"; }
    QString fieldStyle() { return R"(
        QLineEdit{background:#0f1117;border:1.5px solid #2a2d3a;border-radius:7px;
                  color:#f1f5f9;font-size:13px;font-family:'Segoe UI';padding:0 10px;}
        QLineEdit:focus{border:1.5px solid #6366f1;}
    )"; }
    QString spinStyle() { return R"(
        QSpinBox{background:#0f1117;border:1.5px solid #2a2d3a;border-radius:7px;
                 color:#f1f5f9;font-size:13px;font-family:'Segoe UI';padding:0 6px;}
        QSpinBox:focus{border:1.5px solid #6366f1;}
        QSpinBox::up-button,QSpinBox::down-button{width:18px;background:#2a2d3a;border:none;}
    )"; }
    QString primaryBtnStyle() { return R"(
        QPushButton{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6);
                    color:white;border:none;border-radius:7px;font-size:13px;font-weight:600;
                    font-family:'Segoe UI';padding:0 18px;}
        QPushButton:hover{background:#4f46e5;}
        QPushButton:pressed{background:#4338ca;}
    )"; }
    QString dangerBtnStyle() { return R"(
        QPushButton{background:#1e2130;color:#f87171;border:1.5px solid #3f2222;
                    border-radius:7px;font-size:13px;font-weight:600;
                    font-family:'Segoe UI';padding:0 18px;}
        QPushButton:hover{background:#2d1f1f;}
    )"; }
    QString tableStyle() { return R"(
        QTableWidget{background:#0f1117;border:1px solid #2a2d3a;border-radius:10px;
                     gridline-color:transparent;color:#cbd5e1;font-size:13px;font-family:'Segoe UI';}
        QTableWidget::item{padding:8px;border-bottom:1px solid #1e2130;}
        QTableWidget::item:selected{background:#6366f130;color:#f1f5f9;}
        QTableWidget::item:alternate{background:#13151e;}
        QHeaderView::section{background:#1e2130;color:#64748b;border:none;
                             font-size:11px;font-weight:700;font-family:'Segoe UI';
                             letter-spacing:0.5px;padding:10px 4px;}
    )"; }

signals:
    void dataChanged();
};
