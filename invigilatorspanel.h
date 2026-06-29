#pragma once
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QFrame>
#include "seating.h"

class InvigilatorsPanel : public QWidget {
    Q_OBJECT
public:
    explicit InvigilatorsPanel(AppData& data, QWidget* parent = nullptr)
        : QWidget(parent), appData(data)
    { setupUI(); }

    void refresh() { populateList(); }

private:
    AppData& appData;
    QListWidget* listWidget;
    QLineEdit* nameEdit;

    void setupUI() {
        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(20);
        mainLayout->setContentsMargins(24, 24, 24, 24);

        auto* header = new QLabel("Invigilators");
        header->setStyleSheet("color:#f1f5f9;font-size:22px;font-weight:700;font-family:'Segoe UI';");
        mainLayout->addWidget(header);

        auto* sub = new QLabel("Manage invigilators to be assigned to examination rooms.");
        sub->setStyleSheet("color:#64748b;font-size:13px;font-family:'Segoe UI';");
        mainLayout->addWidget(sub);

        // Add form
        auto* formCard = new QFrame;
        formCard->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:12px;}");
        auto* formLayout = new QHBoxLayout(formCard);
        formLayout->setContentsMargins(20, 16, 20, 16);
        formLayout->setSpacing(14);

        auto* nameLabel = new QLabel("Invigilator Name");
        nameLabel->setStyleSheet("color:#94a3b8;font-size:12px;font-weight:600;font-family:'Segoe UI';background:transparent;");
        nameEdit = new QLineEdit;
        nameEdit->setPlaceholderText("Enter full name");
        nameEdit->setFixedHeight(38);
        nameEdit->setStyleSheet(R"(
            QLineEdit{background:#0f1117;border:1.5px solid #2a2d3a;border-radius:7px;
                      color:#f1f5f9;font-size:13px;font-family:'Segoe UI';padding:0 10px;}
            QLineEdit:focus{border:1.5px solid #6366f1;}
        )");

        auto* addBtn = new QPushButton("+ Add Invigilator");
        addBtn->setFixedHeight(38);
        addBtn->setCursor(Qt::PointingHandCursor);
        addBtn->setStyleSheet(R"(
            QPushButton{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6);
                        color:white;border:none;border-radius:7px;font-size:13px;font-weight:600;
                        font-family:'Segoe UI';padding:0 18px;}
            QPushButton:hover{background:#4f46e5;}
            QPushButton:pressed{background:#4338ca;}
        )");

        auto* removeBtn = new QPushButton("Remove Selected");
        removeBtn->setFixedHeight(38);
        removeBtn->setCursor(Qt::PointingHandCursor);
        removeBtn->setStyleSheet(R"(
            QPushButton{background:#1e2130;color:#f87171;border:1.5px solid #3f2222;
                        border-radius:7px;font-size:13px;font-weight:600;font-family:'Segoe UI';padding:0 18px;}
            QPushButton:hover{background:#2d1f1f;}
        )");

        auto* vl = new QVBoxLayout;
        vl->addWidget(nameLabel); vl->addWidget(nameEdit);

        formLayout->addLayout(vl, 3);
        formLayout->addWidget(addBtn, 0, Qt::AlignBottom);
        formLayout->addWidget(removeBtn, 0, Qt::AlignBottom);
        mainLayout->addWidget(formCard);

        // Count badge
        auto* countCard = new QFrame;
        countCard->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:10px;}");
        auto* countLayout = new QHBoxLayout(countCard);
        countLayout->setContentsMargins(18, 12, 18, 12);
        auto* dot = new QLabel("●");
        dot->setStyleSheet("color:#a78bfa;font-size:18px;background:transparent;");
        auto* vl2 = new QVBoxLayout;
        auto* clbl = new QLabel("Total Invigilators");
        clbl->setStyleSheet("color:#64748b;font-size:11px;font-family:'Segoe UI';background:transparent;");
        auto* cval = new QLabel("0");
        cval->setObjectName("invigCount");
        cval->setStyleSheet("color:#f1f5f9;font-size:22px;font-weight:700;font-family:'Segoe UI';background:transparent;");
        vl2->addWidget(clbl); vl2->addWidget(cval);
        countLayout->addWidget(dot); countLayout->addLayout(vl2); countLayout->addStretch();
        mainLayout->addWidget(countCard);

        // List
        listWidget = new QListWidget;
        listWidget->setStyleSheet(R"(
            QListWidget{background:#0f1117;border:1px solid #2a2d3a;border-radius:10px;
                        color:#cbd5e1;font-size:13px;font-family:'Segoe UI';outline:none;}
            QListWidget::item{padding:12px 16px;border-bottom:1px solid #1e2130;}
            QListWidget::item:selected{background:#6366f130;color:#f1f5f9;}
            QListWidget::item:hover{background:#1e2130;}
        )");
        mainLayout->addWidget(listWidget);

        connect(addBtn, &QPushButton::clicked, this, &InvigilatorsPanel::addInvigilator);
        connect(removeBtn, &QPushButton::clicked, this, &InvigilatorsPanel::removeInvigilator);
        connect(nameEdit, &QLineEdit::returnPressed, this, &InvigilatorsPanel::addInvigilator);
    }

private slots:
    void addInvigilator() {
        QString name = nameEdit->text().trimmed();
        if (name.isEmpty()) { QMessageBox::warning(this, "Input Error", "Please enter a name."); return; }
        if ((int)appData.invigilators.size() >= MAX_INVIGILATORS) {
            QMessageBox::warning(this, "Limit", "Maximum invigilators reached."); return;
        }
        Invigilator inv; inv.name = name.toStdString();
        appData.invigilators.push_back(inv);
        nameEdit->clear();
        populateList();
        emit dataChanged();
    }

    void removeInvigilator() {
        auto* item = listWidget->currentItem();
        if (!item) { QMessageBox::information(this, "Select", "Please select an invigilator."); return; }
        int row = listWidget->row(item);
        appData.invigilators.erase(appData.invigilators.begin() + row);
        populateList();
        emit dataChanged();
    }

    void populateList() {
        listWidget->clear();
        for (int i = 0; i < (int)appData.invigilators.size(); i++) {
            auto* item = new QListWidgetItem(
                QString("  %1.   %2").arg(i+1).arg(QString::fromStdString(appData.invigilators[i].name))
            );
            item->setForeground(QColor("#cbd5e1"));
            listWidget->addItem(item);
        }
        if (auto* w = findChild<QLabel*>("invigCount"))
            w->setText(QString::number(appData.invigilators.size()));
    }

signals:
    void dataChanged();
};
