#pragma once
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QFrame>
#include <QTextEdit>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QScrollArea>
#include <QGridLayout>
#include "seating.h"

class SeatingPanel : public QWidget {
    Q_OBJECT
public:
    explicit SeatingPanel(AppData& data, QWidget* parent = nullptr)
        : QWidget(parent), appData(data)
    { setupUI(); }

    void refresh() { updateRoomFilter(); }

private:
    AppData& appData;
    QComboBox* roomFilter;
    QTableWidget* table;
    QLabel* statusLabel;
    QLabel* modeTag;
    QLabel* statsSeated;
    QLabel* statsRooms;
    QLabel* statsUnseated;

    // ── helpers ─────────────────────────────────────────────────────────
    static QString classColor(int idx) {
        // Subtle per-class tint for Anti-Cheat mode rows
        static const char* colors[] = {
            "#2d1f4e","#1a2d1a","#2d2010","#10202d",
            "#2d1a2d","#0f2020","#2d2020","#1a1f2d"
        };
        return colors[idx % 8];
    }

    // ── UI ──────────────────────────────────────────────────────────────
    void setupUI() {
        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(0);
        mainLayout->setContentsMargins(0,0,0,0);

        // ── Scrollable content wrapper
        auto* scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setStyleSheet("QScrollArea{background:#0f1117;border:none;}");
        auto* inner = new QWidget;
        inner->setStyleSheet("background:#0f1117;");
        auto* lay = new QVBoxLayout(inner);
        lay->setSpacing(18);
        lay->setContentsMargins(28,28,28,28);
        scroll->setWidget(inner);
        mainLayout->addWidget(scroll);

        // ── Page header
        auto* hdrRow = new QHBoxLayout;
        auto* hdrLeft = new QVBoxLayout;
        auto* header = new QLabel("Seating Plan");
        header->setStyleSheet("color:#f1f5f9;font-size:24px;font-weight:800;font-family:'Segoe UI';letter-spacing:-0.5px;");
        auto* sub = new QLabel("Generate normal or anti-cheating seating arrangements");
        sub->setStyleSheet("color:#475569;font-size:13px;font-family:'Segoe UI';");
        modeTag = new QLabel("NO PLAN");
        modeTag->setStyleSheet("color:#475569;background:#1e2130;border:1px solid #2a2d3a;"
                               "border-radius:5px;font-size:10px;font-weight:700;font-family:'Segoe UI';"
                               "letter-spacing:1px;padding:3px 10px;");
        auto* modeRow = new QHBoxLayout;
        modeRow->addWidget(modeTag);
        modeRow->addStretch();
        hdrLeft->addWidget(header);
        hdrLeft->addWidget(sub);
        hdrLeft->addSpacing(4);
        hdrLeft->addLayout(modeRow);
        hdrRow->addLayout(hdrLeft,1);
        lay->addLayout(hdrRow);

        // ── Stats strip
        auto* statsRow = new QHBoxLayout;
        statsRow->setSpacing(12);
        auto* sc1 = makeStatCard("Seated", &statsSeated, "#6366f1");
        auto* sc2 = makeStatCard("Rooms Used", &statsRooms, "#10b981");
        auto* sc3 = makeStatCard("Unseated", &statsUnseated, "#f59e0b");
        statsRow->addWidget(sc1);
        statsRow->addWidget(sc2);
        statsRow->addWidget(sc3);
        statsRow->addStretch(1);
        lay->addLayout(statsRow);

        // ── Action bar
        auto* actionCard = new QFrame;
        actionCard->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:14px;}");
        auto* actionLayout = new QVBoxLayout(actionCard);
        actionLayout->setContentsMargins(20,18,20,18);
        actionLayout->setSpacing(14);

        // Section label
        auto* actLabel = new QLabel("GENERATE PLAN");
        actLabel->setStyleSheet("color:#334155;font-size:10px;font-weight:700;font-family:'Segoe UI';letter-spacing:1px;background:transparent;");
        actionLayout->addWidget(actLabel);

        auto* btnRow = new QHBoxLayout;
        btnRow->setSpacing(12);

        // Normal plan button
        auto* genBtn = new QPushButton("  Generate Normal Plan");
        genBtn->setFixedHeight(44);
        genBtn->setCursor(Qt::PointingHandCursor);
        genBtn->setStyleSheet(R"(
            QPushButton{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #6366f1,stop:1 #8b5cf6);
                        color:white;border:none;border-radius:9px;font-size:13px;font-weight:700;
                        font-family:'Segoe UI';padding:0 22px;}
            QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #4f46e5,stop:1 #7c3aed);}
            QPushButton:pressed{background:#4338ca;}
        )");

        // Anti-cheat button — visually distinct (amber/orange gradient)
        auto* antiBtn = new QPushButton("  Generate Anti-Cheat Plan");
        antiBtn->setFixedHeight(44);
        antiBtn->setCursor(Qt::PointingHandCursor);
        antiBtn->setStyleSheet(R"(
            QPushButton{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #d97706,stop:1 #dc2626);
                        color:white;border:none;border-radius:9px;font-size:13px;font-weight:700;
                        font-family:'Segoe UI';padding:0 22px;}
            QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #b45309,stop:1 #b91c1c);}
            QPushButton:pressed{background:#92400e;}
        )");

        // Export button
        auto* exportBtn = new QPushButton("  Export Report");
        exportBtn->setFixedHeight(44);
        exportBtn->setCursor(Qt::PointingHandCursor);
        exportBtn->setStyleSheet(R"(
            QPushButton{background:#0f1117;color:#34d399;border:1.5px solid #064e3b;
                        border-radius:9px;font-size:13px;font-weight:700;
                        font-family:'Segoe UI';padding:0 20px;}
            QPushButton:hover{background:#022c22;border-color:#10b981;}
        )");

        btnRow->addWidget(genBtn);
        btnRow->addWidget(antiBtn);
        btnRow->addStretch();
        btnRow->addWidget(exportBtn);
        actionLayout->addLayout(btnRow);

        // Algorithm description row
        auto* descRow = new QHBoxLayout;
        descRow->setSpacing(24);
        auto* d1 = new QLabel("Normal: students seated in class order — A1,A2,A3…B1,B2,B3…");
        d1->setStyleSheet("color:#334155;font-size:11px;font-family:'Segoe UI';background:transparent;");
        auto* d2 = new QLabel("Anti-Cheat: students interleaved across classes — A1,B1,C1,A2,B2,C2…");
        d2->setStyleSheet("color:#78350f;font-size:11px;font-family:'Segoe UI';background:transparent;");
        descRow->addWidget(d1);
        descRow->addWidget(d2);
        descRow->addStretch();
        actionLayout->addLayout(descRow);

        lay->addWidget(actionCard);

        // ── Status bar
        statusLabel = new QLabel("No plan generated yet. Use the buttons above.");
        statusLabel->setStyleSheet("color:#475569;font-size:12px;font-family:'Segoe UI';"
                                   "background:#13151e;border:1px solid #1e2130;border-radius:8px;padding:10px 16px;");
        lay->addWidget(statusLabel);

        // ── Filter + table card
        auto* tableCard = new QFrame;
        tableCard->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:14px;}");
        auto* tableLayout = new QVBoxLayout(tableCard);
        tableLayout->setContentsMargins(0,0,0,0);
        tableLayout->setSpacing(0);

        // Table header bar
        auto* tblHdr = new QWidget;
        tblHdr->setStyleSheet("background:#1e2130;border-radius:14px 14px 0 0;");
        auto* tblHdrLayout = new QHBoxLayout(tblHdr);
        tblHdrLayout->setContentsMargins(16,12,16,12);
        auto* tblTitle = new QLabel("Seating Assignments");
        tblTitle->setStyleSheet("color:#94a3b8;font-size:12px;font-weight:700;font-family:'Segoe UI';"
                                "letter-spacing:0.5px;background:transparent;");
        auto* filterLabel = new QLabel("Filter:");
        filterLabel->setStyleSheet("color:#475569;font-size:12px;font-weight:600;font-family:'Segoe UI';background:transparent;");
        roomFilter = new QComboBox;
        roomFilter->setFixedHeight(34);
        roomFilter->setMinimumWidth(160);
        roomFilter->setStyleSheet(R"(
            QComboBox{background:#0f1117;border:1.5px solid #2a2d3a;border-radius:7px;
                      color:#f1f5f9;font-size:12px;font-family:'Segoe UI';padding:0 10px;}
            QComboBox:focus{border:1.5px solid #6366f1;}
            QComboBox QAbstractItemView{background:#1e2130;color:#f1f5f9;border:1px solid #2a2d3a;
                                        selection-background-color:#6366f130;}
            QComboBox::drop-down{border:none;}
        )");
        tblHdrLayout->addWidget(tblTitle);
        tblHdrLayout->addStretch();
        tblHdrLayout->addWidget(filterLabel);
        tblHdrLayout->addWidget(roomFilter);
        tableLayout->addWidget(tblHdr);

        // Divider
        auto* divLine = new QFrame; divLine->setFrameShape(QFrame::HLine);
        divLine->setStyleSheet("color:#2a2d3a;background:#2a2d3a;"); divLine->setFixedHeight(1);
        tableLayout->addWidget(divLine);

        // Table
        table = new QTableWidget;
        table->setColumnCount(5);
        table->setHorizontalHeaderLabels({"Seat", "Roll Number", "Class", "Room", "Invigilator"});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
        table->setColumnWidth(0, 60);
        table->verticalHeader()->setVisible(false);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setAlternatingRowColors(false);  // We'll color manually in anti-cheat mode
        table->setStyleSheet(tableStyle());
        table->setShowGrid(false);
        table->setFocusPolicy(Qt::NoFocus);
        table->setFrameShape(QFrame::NoFrame);
        tableLayout->addWidget(table);

        lay->addWidget(tableCard, 1);

        connect(genBtn,    &QPushButton::clicked, this, &SeatingPanel::generateNormalPlan);
        connect(antiBtn,   &QPushButton::clicked, this, &SeatingPanel::generateAntiCheatPlan);
        connect(exportBtn, &QPushButton::clicked, this, &SeatingPanel::exportReport);
        connect(roomFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &SeatingPanel::filterByRoom);
    }

    QWidget* makeStatCard(const QString& label, QLabel** valPtr, const QString& color) {
        auto* card = new QFrame;
        card->setStyleSheet("QFrame{background:#1e2130;border:1px solid #2a2d3a;border-radius:10px;}");
        card->setFixedWidth(160);
        auto* lay = new QVBoxLayout(card);
        lay->setContentsMargins(16,12,16,12);
        lay->setSpacing(2);
        auto* dot = new QLabel("●  " + label);
        dot->setStyleSheet(QString("color:#475569;font-size:10px;font-weight:700;"
                                   "font-family:'Segoe UI';letter-spacing:0.5px;background:transparent;"));
        *valPtr = new QLabel("—");
        (*valPtr)->setStyleSheet(QString("color:%1;font-size:26px;font-weight:800;"
                                         "font-family:'Segoe UI';background:transparent;").arg(color));
        lay->addWidget(dot);
        lay->addWidget(*valPtr);
        return card;
    }

    // ── Validation ───────────────────────────────────────────────────────
    bool validateInput() {
        if (appData.rooms.empty())   { QMessageBox::warning(this,"Setup Error","Add at least one room first."); return false; }
        if (appData.classes.empty()) { QMessageBox::warning(this,"Setup Error","Add at least one class first."); return false; }
        return true;
    }

    // ── Collect all roll numbers with class info ──────────────────────
    // Returns vector of {rollNumber, className} pairs
    struct RollEntry { std::string roll; std::string cls; };

    std::vector<RollEntry> collectNormal() {
        std::vector<RollEntry> all;
        for (auto& cls : appData.classes)
            for (int r = cls.startRoll; r <= cls.endRoll; r++)
                all.push_back({cls.rollPrefix + std::to_string(r), cls.className});
        return all;
    }

    // Anti-cheat: interleave round-robin across classes
    // A1,B1,C1, A2,B2,C2, A3,B3,C3 ...
    std::vector<RollEntry> collectAntiCheat() {
        // Build per-class roll lists
        std::vector<std::vector<RollEntry>> perClass;
        for (auto& cls : appData.classes) {
            std::vector<RollEntry> v;
            for (int r = cls.startRoll; r <= cls.endRoll; r++)
                v.push_back({cls.rollPrefix + std::to_string(r), cls.className});
            perClass.push_back(v);
        }
        std::vector<RollEntry> result;
        bool any = true;
        int idx = 0;
        while (any) {
            any = false;
            for (auto& v : perClass) {
                if (idx < (int)v.size()) { result.push_back(v[idx]); any = true; }
            }
            idx++;
        }
        return result;
    }

    void buildSeatingPlan(const std::vector<RollEntry>& rolls) {
        appData.seatingPlan.clear();
        int rollIdx = 0;
        int invigIdx = 0;
        for (int ri = 0; ri < (int)appData.rooms.size() && rollIdx < (int)rolls.size(); ri++) {
            auto& room = appData.rooms[ri];
            SeatingRoom sr;
            sr.roomNumber  = room.roomNumber;
            sr.capacity    = room.capacity;
            sr.filled      = 0;
            sr.invigilator = (invigIdx < (int)appData.invigilators.size())
                                 ? appData.invigilators[invigIdx++].name : "Not Assigned";
            for (int s = 1; s <= room.capacity && rollIdx < (int)rolls.size(); s++, rollIdx++) {
                SeatEntry se;
                se.seatNo     = s;
                se.rollNumber = rolls[rollIdx].roll;
                se.className  = rolls[rollIdx].cls;
                sr.seats.push_back(se);
                sr.filled++;
            }
            appData.seatingPlan.push_back(sr);
            room.available = room.capacity - sr.filled;
        }
        appData.planGenerated = true;
    }

    void finalizePlan(int totalRolls) {
        int seated = 0;
        for (auto& sr : appData.seatingPlan) seated += sr.filled;
        int unseated = totalRolls - seated;

        statsSeated->setText(QString::number(seated));
        statsRooms->setText(QString::number(appData.seatingPlan.size()));
        statsUnseated->setText(QString::number(unseated));

        bool isAnti = appData.planMode == PlanMode::AntiCheat;
        modeTag->setText(isAnti ? "ANTI-CHEAT MODE" : "NORMAL MODE");
        modeTag->setStyleSheet(isAnti
                                   ? "color:#fbbf24;background:#1c1008;border:1px solid #78350f;"
                                     "border-radius:5px;font-size:10px;font-weight:700;font-family:'Segoe UI';"
                                     "letter-spacing:1px;padding:3px 10px;"
                                   : "color:#818cf8;background:#13122a;border:1px solid #312e81;"
                                     "border-radius:5px;font-size:10px;font-weight:700;font-family:'Segoe UI';"
                                     "letter-spacing:1px;padding:3px 10px;");

        QString msg = QString("✔  Plan generated — %1 / %2 students seated across %3 room(s).")
                          .arg(seated).arg(totalRolls).arg(appData.seatingPlan.size());
        if (unseated > 0)
            msg += QString("  ⚠  %1 student(s) could not be seated (insufficient room capacity).").arg(unseated);
        if (isAnti)
            msg += "  Students from different classes are interleaved per seat.";

        statusLabel->setText(msg);
        statusLabel->setStyleSheet(unseated > 0
                                       ? "color:#fbbf24;font-size:12px;font-family:'Segoe UI';"
                                         "background:#1c1200;border:1px solid #78350f;border-radius:8px;padding:10px 16px;"
                                       : "color:#34d399;font-size:12px;font-family:'Segoe UI';"
                                         "background:#021a0e;border:1px solid #064e3b;border-radius:8px;padding:10px 16px;");

        updateRoomFilter();
        populateTable(-1);
    }

private slots:
    void generateNormalPlan() {
        if (!validateInput()) return;
        auto rolls = collectNormal();
        appData.planMode = PlanMode::Normal;
        buildSeatingPlan(rolls);
        finalizePlan((int)rolls.size());
    }

    void generateAntiCheatPlan() {
        if (!validateInput()) return;
        auto rolls = collectAntiCheat();
        appData.planMode = PlanMode::AntiCheat;
        buildSeatingPlan(rolls);
        finalizePlan((int)rolls.size());
    }

    void updateRoomFilter() {
        roomFilter->blockSignals(true);
        roomFilter->clear();
        roomFilter->addItem("All Rooms");
        for (auto& sr : appData.seatingPlan)
            roomFilter->addItem(QString("Room %1").arg(QString::fromStdString(sr.roomNumber)));
        roomFilter->blockSignals(false);
        if (appData.planGenerated) populateTable(-1);
    }

    void filterByRoom(int idx) { populateTable(idx - 1); }

    void populateTable(int roomIdx) {
        table->setRowCount(0);
        bool isAnti = appData.planMode == PlanMode::AntiCheat;

        // Build class→index map for color coding
        std::map<std::string,int> classColorMap;
        int colorIdx = 0;
        for (auto& cls : appData.classes)
            if (classColorMap.find(cls.className) == classColorMap.end())
                classColorMap[cls.className] = colorIdx++;

        for (int ri = 0; ri < (int)appData.seatingPlan.size(); ri++) {
            if (roomIdx >= 0 && ri != roomIdx) continue;
            auto& sr = appData.seatingPlan[ri];
            for (auto& se : sr.seats) {
                int row = table->rowCount();
                table->insertRow(row);

                auto* itSeat  = ci(QString::number(se.seatNo));
                auto* itRoll  = ci(QString::fromStdString(se.rollNumber));
                auto* itCls   = ci(QString::fromStdString(se.className));
                auto* itRoom  = ci(QString::fromStdString(sr.roomNumber));
                auto* itInvig = ci(QString::fromStdString(sr.invigilator));

                // In anti-cheat mode, highlight each class with a subtle background tint
                if (isAnti) {
                    int ci_idx = classColorMap.count(se.className) ? classColorMap[se.className] : 0;
                    QColor bg(classColor(ci_idx));
                    for (auto* it : {itSeat, itRoll, itCls, itRoom, itInvig})
                        it->setBackground(bg);
                    // Bold the roll number for readability
                    QFont f = itRoll->font();
                    f.setWeight(QFont::DemiBold);
                    itRoll->setFont(f);
                    itCls->setForeground(QColor("#fbbf24"));
                }

                table->setItem(row, 0, itSeat);
                table->setItem(row, 1, itRoll);
                table->setItem(row, 2, itCls);
                table->setItem(row, 3, itRoom);
                table->setItem(row, 4, itInvig);
                table->setRowHeight(row, 40);
            }
        }
    }

    void exportReport() {
        if (!appData.planGenerated || appData.seatingPlan.empty()) {
            QMessageBox::information(this, "No Plan", "Generate a seating plan first."); return;
        }
        QString path = QFileDialog::getSaveFileName(this, "Save Report",
                                                    "SeatingPlan_Report.txt", "Text Files (*.txt)");
        if (path.isEmpty()) return;

        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::critical(this, "Error", "Cannot create file."); return;
        }
        QTextStream out(&file);
        bool isAnti = appData.planMode == PlanMode::AntiCheat;
        out << "============================================================\n";
        out << "   EXAMINATION SEATING PLAN REPORT\n";
        out << "   Mode: " << (isAnti ? "ANTI-CHEAT (Interleaved)" : "NORMAL (Sequential)") << "\n";
        out << "   Generated: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
        out << "============================================================\n\n";
        if (isAnti) {
            out << "  Algorithm: Students from different classes are interleaved:\n";
            out << "  A1, B1, C1, A2, B2, C2, A3, B3, C3 ...\n";
            out << "  This ensures no two adjacent seats share the same class.\n\n";
        }

        for (auto& sr : appData.seatingPlan) {
            out << "Room No.    : " << QString::fromStdString(sr.roomNumber) << "\n";
            out << "Capacity    : " << sr.capacity << "\n";
            out << "Filled      : " << sr.filled << "\n";
            out << "Invigilator : " << QString::fromStdString(sr.invigilator) << "\n";
            out << "------------------------------------------------------------\n";
            out << QString("Seat    ").leftJustified(8)
                << "  " << QString("Roll Number").leftJustified(25)
                << "  " << QString("Class").leftJustified(20) << "\n";
            out << "------------------------------------------------------------\n";
            for (auto& se : sr.seats)
                out << QString::number(se.seatNo).leftJustified(8)
                    << "  " << QString::fromStdString(se.rollNumber).leftJustified(25)
                    << "  " << QString::fromStdString(se.className).leftJustified(20) << "\n";
            out << "============================================================\n\n";
        }
        file.close();
        QMessageBox::information(this, "Exported", "Report saved to:\n" + path);
    }

    QTableWidgetItem* ci(const QString& text) {
        auto* item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#cbd5e1"));
        return item;
    }

    QString tableStyle() { return R"(
        QTableWidget{background:#0f1117;border:none;
                     gridline-color:transparent;color:#cbd5e1;font-size:13px;font-family:'Segoe UI';}
        QTableWidget::item{padding:8px;border-bottom:1px solid #13151e;}
        QTableWidget::item:selected{background:#6366f130;color:#f1f5f9;}
        QHeaderView::section{background:#1e2130;color:#64748b;border:none;border-bottom:1px solid #2a2d3a;
                             font-size:11px;font-weight:700;font-family:'Segoe UI';
                             letter-spacing:0.5px;padding:10px 4px;}
    )"; }
};