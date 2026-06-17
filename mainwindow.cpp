#include "mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QScrollArea>
#include <QHeaderView>
#include <QDir>
#include <QCoreApplication>

// ─── CONSTRUCTOR ─────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), isAdminLoggedIn(false) {
    setWindowTitle("JnU CodeExpress - Bus Ticketing Management System");
    setMinimumSize(1100, 700);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    setupManagers();
    setupSidebar();

    stackedWidget = new QStackedWidget();
    setupHomePage();
    setupRouteBusPage();
    setupBookingPage();
    setupAdminPage();

    stackedWidget->addWidget(homePage);
    stackedWidget->addWidget(routeBusPage);
    stackedWidget->addWidget(bookingPage);
    stackedWidget->addWidget(adminPage);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(stackedWidget);

    applyStyles();
    loadRouteTable();
    loadRouteCombo();
}

MainWindow::~MainWindow() {}

// ─── SETUP MANAGERS ──────────────────────────────────────────
void MainWindow::setupManagers() {
    QString base = QCoreApplication::applicationDirPath() + "/data/";
    QDir().mkpath(base);
    fleetManager = FleetManager(base + "buses.csv", base + "routes.csv");
    bookingManager = BookingManager(base + "bookings.csv", base + "seats.csv");
    ticketManager = TicketManager(base + "tickets.csv", base + "tickets/");
    fleetManager.loadBuses();
    fleetManager.loadRoutes();
    bookingManager.loadBookings();
    bookingManager.loadSeats();
    ticketManager.loadTickets();
    loadSchedules();
    loadPassengers();
}

// ─── SETUP SIDEBAR ───────────────────────────────────────────
void MainWindow::setupSidebar() {
    sidebar = new QListWidget();
    sidebar->setFixedWidth(200);
    sidebar->addItem("  Home");
    sidebar->addItem("  Route & Bus");
    sidebar->addItem("  Booking");
    sidebar->addItem("  Admin");
    sidebar->setCurrentRow(0);
    connect(sidebar, &QListWidget::currentRowChanged, this, &MainWindow::onSidebarChanged);
}

// ─── APPLY STYLES ────────────────────────────────────────────
void MainWindow::applyStyles() {
    setStyleSheet(
        "QMainWindow { background: #f5f6fa; }"
        "QWidget { background: transparent; }"
        "QListWidget { background: #1a237e; border: none; outline: none; }"
        "QListWidget::item { color: #c5cae9; padding: 16px 10px; font-size: 14px; }"
        "QListWidget::item:selected { background: #283593; color: white; border-left: 4px solid #ffca28; }"
        "QListWidget::item:hover { background: #1e2a8a; color: white; }"
        "QStackedWidget { background: #f5f6fa; }"
        "QGroupBox { background: white; font-size: 13px; font-weight: bold; color: #1a237e; border: 1.5px solid #c5cae9; border-radius: 8px; margin-top: 10px; padding-top: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 5px; background: white; }"
        "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; }"
        "QPushButton:hover { background: #283593; }"
        "QPushButton:pressed { background: #0d1257; }"
        "QPushButton#dangerBtn { background: #c62828; }"
        "QPushButton#dangerBtn:hover { background: #b71c1c; }"
        "QPushButton#successBtn { background: #2e7d32; }"
        "QPushButton#successBtn:hover { background: #1b5e20; }"
        "QLineEdit { border: 1.5px solid #c5cae9; border-radius: 6px; padding: 7px 10px; font-size: 13px; background: white; color: #212121; }"
        "QLineEdit:focus { border-color: #1a237e; }"
        "QComboBox { border: 1.5px solid #c5cae9; border-radius: 6px; padding: 6px 10px; font-size: 13px; background: white; color: #212121; min-height: 30px; max-height: 36px; }"
        "QComboBox:focus { border-color: #1a237e; }"
        "QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: right center; width: 24px; border: none; }"
        "QComboBox QAbstractItemView { background: white; border: 1px solid #c5cae9; selection-background-color: #e8eaf6; color: #212121; }"
        "QTableWidget { background: white; border: 1px solid #e0e0e0; border-radius: 8px; gridline-color: #f0f0f0; font-size: 13px; color: #212121; }"
        "QTableWidget::item { padding: 8px; background: white; color: #212121; }"
        "QTableWidget::item:selected { background: #e8eaf6; color: #1a237e; }"
        "QHeaderView::section { background: #1a237e; color: white; padding: 10px; font-size: 13px; border: none; }"
        "QLabel { color: #212121; background: transparent; }"
        "QLabel#titleLabel { font-size: 22px; font-weight: bold; color: #1a237e; background: transparent; }"
        "QLabel#subLabel { font-size: 13px; color: #757575; background: transparent; }"
        "QScrollArea { background: white; border: none; }"
    );
}

// ─── HOME PAGE ───────────────────────────────────────────────
void MainWindow::setupHomePage() {
    homePage = new QWidget();
    homePage->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *layout = new QVBoxLayout(homePage);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QWidget *banner = new QWidget();
    banner->setFixedHeight(220);
    banner->setStyleSheet("background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1a237e,stop:1 #283593);");
    QVBoxLayout *bannerLayout = new QVBoxLayout(banner);
    bannerLayout->setAlignment(Qt::AlignCenter);

    QLabel *title = new QLabel("Welcome to JnU CodeExpress");
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: white; background: transparent;");
    title->setAlignment(Qt::AlignCenter);

    QLabel *sub = new QLabel("Your Journey, Our Priority  |  Smart  |  Safe  |  Reliable");
    sub->setStyleSheet("font-size: 15px; color: #c5cae9; margin-top: 8px; background: transparent;");
    sub->setAlignment(Qt::AlignCenter);

    bannerLayout->addWidget(title);
    bannerLayout->addWidget(sub);

    QWidget *statsWidget = new QWidget();
    statsWidget->setStyleSheet("background: white;");
    statsWidget->setFixedHeight(130);
    QHBoxLayout *statsLayout = new QHBoxLayout(statsWidget);
    statsLayout->setContentsMargins(40, 20, 40, 20);
    statsLayout->setSpacing(20);

    auto makeStatCard = [](QString number, QString label, QString color) -> QWidget* {
        QWidget *card = new QWidget();
        card->setStyleSheet(QString("QWidget { background: %1; border-radius: 10px; }").arg(color));
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setAlignment(Qt::AlignCenter);
        cl->setContentsMargins(10, 10, 10, 10);
        QLabel *num = new QLabel(number);
        num->setStyleSheet(QString("QLabel { font-size: 26px; font-weight: bold; color: white; background: %1; font-family: Arial; border: none; }").arg(color));
        num->setAlignment(Qt::AlignCenter);
        QLabel *lbl = new QLabel(label);
        lbl->setStyleSheet(QString("QLabel { font-size: 12px; color: white; background: %1; border: none; }").arg(color));
        lbl->setAlignment(Qt::AlignCenter);
        cl->addWidget(num);
        cl->addWidget(lbl);
        return card;
    };

    statsLayout->addWidget(makeStatCard("12", "Total Routes", "#1565c0"));
    statsLayout->addWidget(makeStatCard("28", "Total Buses", "#00695c"));
    statsLayout->addWidget(makeStatCard("562", "Total Bookings", "#e65100"));
    statsLayout->addWidget(makeStatCard("2.3K+", "Happy Passengers", "#4a148c"));

    layout->addWidget(banner);
    layout->addWidget(statsWidget);
    layout->addStretch();
}

// ─── ROUTE & BUS PAGE ────────────────────────────────────────
void MainWindow::setupRouteBusPage() {
    routeBusPage = new QWidget();
    routeBusPage->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *layout = new QVBoxLayout(routeBusPage);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    QLabel *title = new QLabel("Route & Bus Information");
    title->setObjectName("titleLabel");

    QGroupBox *routeGroup = new QGroupBox("Available Routes");
    QVBoxLayout *routeLayout = new QVBoxLayout(routeGroup);
    routeTable = new QTableWidget();
    routeTable->setColumnCount(4);
    routeTable->setHorizontalHeaderLabels({"Route ID", "From", "To", "Distance (km)"});
    routeTable->horizontalHeader()->setStretchLastSection(true);
    routeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    routeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    routeTable->setFixedHeight(180);

    QPushButton *viewBusBtn = new QPushButton("View Buses for Selected Route");
    viewBusBtn->setStyleSheet("QPushButton { background: #2e7d32; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #1b5e20; }");
    connect(viewBusBtn, &QPushButton::clicked, this, [this]() {
        int row = routeTable->currentRow();
        if (row >= 0) onViewBusesClicked(row);
        else QMessageBox::warning(this, "Warning", "Please select a route first.");
    });

    routeLayout->addWidget(routeTable);
    routeLayout->addWidget(viewBusBtn);

    QGroupBox *busGroup = new QGroupBox("Buses & Schedules");
    QVBoxLayout *busLayout = new QVBoxLayout(busGroup);
    selectedRouteLabel = new QLabel("Select a route above to see buses");
    selectedRouteLabel->setObjectName("subLabel");
    busScheduleTable = new QTableWidget();
    busScheduleTable->setColumnCount(6);
    busScheduleTable->setHorizontalHeaderLabels({"Bus No", "Type", "Capacity", "Departure", "Fare (BDT)", "Available Seats"});
    busScheduleTable->horizontalHeader()->setStretchLastSection(true);
    busScheduleTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    busScheduleTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    busLayout->addWidget(selectedRouteLabel);
    busLayout->addWidget(busScheduleTable);

    layout->addWidget(title);
    layout->addWidget(routeGroup);
    layout->addWidget(busGroup);
}

void MainWindow::loadRouteTable() {
    QList<Route> routes = fleetManager.getAllRoutes();
    routeTable->setRowCount(0);
    for (int i = 0; i < routes.size(); i++) {
        routeTable->insertRow(i);
        QTableWidgetItem *idItem = new QTableWidgetItem(routes[i].getRouteId().trimmed());
        QTableWidgetItem *fromItem = new QTableWidgetItem(routes[i].getFromCity().trimmed());
        QTableWidgetItem *toItem = new QTableWidgetItem(routes[i].getToCity().trimmed());
        QTableWidgetItem *distItem = new QTableWidgetItem(QString::number(routes[i].getDistance()) + " km");
        idItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        fromItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        toItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        distItem->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        routeTable->setItem(i, 0, idItem);
        routeTable->setItem(i, 1, fromItem);
        routeTable->setItem(i, 2, toItem);
        routeTable->setItem(i, 3, distItem);
    }
}

void MainWindow::onViewBusesClicked(int row) {
    QString routeId = routeTable->item(row, 0)->text();
    QString from = routeTable->item(row, 1)->text();
    QString to = routeTable->item(row, 2)->text();
    selectedRouteLabel->setText("Buses on: " + from + " -> " + to);
    loadBusScheduleTable(routeId);
}

void MainWindow::loadBusScheduleTable(const QString &routeId) {
    busScheduleTable->setRowCount(0);
    for (const Schedule &s : schedules) {
        if (s.getRouteId() != routeId) continue;
        Bus bus = fleetManager.getBus(s.getBusId());
        int row = busScheduleTable->rowCount();
        busScheduleTable->insertRow(row);
        busScheduleTable->setItem(row, 0, new QTableWidgetItem(bus.getBusNumber()));
        busScheduleTable->setItem(row, 1, new QTableWidgetItem(bus.getType()));
        busScheduleTable->setItem(row, 2, new QTableWidgetItem(QString::number(bus.getCapacity())));
        busScheduleTable->setItem(row, 3, new QTableWidgetItem(s.getDepartureTime()));
        busScheduleTable->setItem(row, 4, new QTableWidgetItem(QString::number(s.getFare())));
        busScheduleTable->setItem(row, 5, new QTableWidgetItem(QString::number(s.getAvailableSeats())));
    }
}

void MainWindow::onSidebarChanged(int index) {
    if (index == 3) {
        if (!isAdminLoggedIn) {
            if (!showAdminLogin()) {
                sidebar->setCurrentRow(0);
                return;
            }
        }
    }
    stackedWidget->setCurrentIndex(index);
}

// ─── CSV HELPERS ─────────────────────────────────────────────
void MainWindow::loadSchedules() {
    schedules.clear();
    QString path = QCoreApplication::applicationDirPath() + "/data/schedules.csv";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) schedules.append(Schedule::fromCSV(line));
    }
    file.close();
}

void MainWindow::saveSchedules() {
    QString path = QCoreApplication::applicationDirPath() + "/data/schedules.csv";
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Schedule &s : schedules) out << s.toCSV() << "\n";
    file.close();
}

void MainWindow::loadPassengers() {
    passengers.clear();
    QString path = QCoreApplication::applicationDirPath() + "/data/passengers.csv";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) passengers.append(Passenger::fromCSV(line));
    }
    file.close();
}

void MainWindow::savePassengers() {
    QString path = QCoreApplication::applicationDirPath() + "/data/passengers.csv";
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Passenger &p : passengers) out << p.toCSV() << "\n";
    file.close();
}

// ─── BOOKING PAGE ────────────────────────────────────────────
void MainWindow::setupBookingPage() {
    bookingPage = new QWidget();
    bookingPage->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *mainLay = new QVBoxLayout(bookingPage);
    mainLay->setContentsMargins(24, 24, 24, 24);
    mainLay->setSpacing(16);

    QLabel *title = new QLabel("Ticket Booking");
    title->setObjectName("titleLabel");
    mainLay->addWidget(title);

    QHBoxLayout *contentLay = new QHBoxLayout();
    contentLay->setSpacing(16);

    // ── Left: Passenger & Trip info ──
    QGroupBox *infoGroup = new QGroupBox("Passenger & Journey Info");
    QVBoxLayout *infoLay = new QVBoxLayout(infoGroup);
    infoLay->setSpacing(8);

    auto makeField = [](QString labelText, QLineEdit *&input) -> QWidget* {
        QWidget *w = new QWidget();
        w->setStyleSheet("background: transparent;");
        QHBoxLayout *l = new QHBoxLayout(w);
        l->setContentsMargins(0, 2, 0, 2);
        QLabel *lbl = new QLabel(labelText);
        lbl->setFixedWidth(100);
        lbl->setStyleSheet("font-size: 13px; color: #424242; background: transparent;");
        input = new QLineEdit();
        input->setFixedHeight(36);
        input->setStyleSheet("font-size: 14px; padding: 6px 10px; border: 1.5px solid #c5cae9; border-radius: 6px; background: white; color: #212121;");
        l->addWidget(lbl);
        l->addWidget(input);
        return w;
    };

    infoLay->addWidget(makeField("Name:", nameInput));
    infoLay->addWidget(makeField("National ID:", nidInput));
    infoLay->addWidget(makeField("Contact:", contactInput));
    infoLay->addWidget(makeField("Email:", emailInput));

    // Route combo
    QWidget *routeWidget = new QWidget();
    routeWidget->setStyleSheet("background: transparent;");
    QHBoxLayout *routeLay = new QHBoxLayout(routeWidget);
    routeLay->setContentsMargins(0, 2, 0, 2);
    QLabel *routeLbl = new QLabel("Route:");
    routeLbl->setFixedWidth(100);
    routeLbl->setStyleSheet("font-size: 13px; color: #424242; background: transparent;");
    routeCombo = new QComboBox();
    routeCombo->setFixedHeight(36);
    routeCombo->setStyleSheet("font-size: 14px; padding: 4px 10px; border: 1.5px solid #c5cae9; border-radius: 6px; background: white; color: #212121;");
    routeLay->addWidget(routeLbl);
    routeLay->addWidget(routeCombo);
    infoLay->addWidget(routeWidget);

    // Schedule combo
    QWidget *schedWidget = new QWidget();
    schedWidget->setStyleSheet("background: transparent;");
    QHBoxLayout *schedLay = new QHBoxLayout(schedWidget);
    schedLay->setContentsMargins(0, 2, 0, 2);
    QLabel *schedLbl = new QLabel("Schedule:");
    schedLbl->setFixedWidth(100);
    schedLbl->setStyleSheet("font-size: 13px; color: #424242; background: transparent;");
    scheduleCombo = new QComboBox();
    scheduleCombo->setFixedHeight(36);
    scheduleCombo->setStyleSheet("font-size: 14px; padding: 4px 10px; border: 1.5px solid #c5cae9; border-radius: 6px; background: white; color: #212121;");
    schedLay->addWidget(schedLbl);
    schedLay->addWidget(scheduleCombo);
    infoLay->addWidget(schedWidget);

    fareLabel = new QLabel("Fare: BDT 0");
    fareLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #1a237e; margin-top: 8px; background: transparent;");
    infoLay->addWidget(fareLabel);
    infoLay->addStretch();

    connect(routeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onRouteComboChanged);
    connect(scheduleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onScheduleComboChanged);

    // ── Middle: Seat map ──
    QGroupBox *seatGroup = new QGroupBox("Select Seat");
    QVBoxLayout *seatLay = new QVBoxLayout(seatGroup);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("border: none; background: white;");
    seatWidget = new QWidget();
    seatWidget->setStyleSheet("background: white;");
    seatGrid = new QGridLayout(seatWidget);
    seatGrid->setSpacing(6);
    scrollArea->setWidget(seatWidget);
    seatLay->addWidget(scrollArea);

    QWidget *legendWidget = new QWidget();
    legendWidget->setStyleSheet("background: transparent;");
    QHBoxLayout *legendLay = new QHBoxLayout(legendWidget);
    legendLay->setContentsMargins(0, 0, 0, 0);

    auto makeLegend = [](QString color, QString text) -> QWidget* {
        QWidget *w = new QWidget();
        w->setStyleSheet("background: transparent;");
        QHBoxLayout *l = new QHBoxLayout(w);
        l->setContentsMargins(0, 0, 0, 0);
        l->setSpacing(4);
        QLabel *box = new QLabel();
        box->setFixedSize(16, 16);
        box->setStyleSheet(QString("background: %1; border-radius: 3px;").arg(color));
        QLabel *lbl = new QLabel(text);
        lbl->setStyleSheet("font-size: 12px; background: transparent;");
        l->addWidget(box);
        l->addWidget(lbl);
        return w;
    };

    legendLay->addWidget(makeLegend("#4caf50", "Available"));
    legendLay->addWidget(makeLegend("#1a237e", "Selected"));
    legendLay->addWidget(makeLegend("#ef5350", "Booked"));
    legendLay->addStretch();
    seatLay->addWidget(legendWidget);

    // ── Right: Confirm ──
    QGroupBox *confirmGroup = new QGroupBox("Booking Confirmed");
    confirmGroup->setStyleSheet("QGroupBox { background: white; border: 1.5px solid #c5cae9; border-radius: 8px; margin-top: 10px; padding-top: 10px; font-size: 13px; font-weight: bold; color: #1a237e; } QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 5px; background: white; }");
    QVBoxLayout *confirmLay = new QVBoxLayout(confirmGroup);
    confirmLay->setSpacing(10);

    QLabel *selectedSeatLbl = new QLabel("Selected Seat:");
    selectedSeatLbl->setStyleSheet("font-size: 13px; color: #757575; background: transparent;");
    QLabel *selectedSeatVal = new QLabel("-");
    selectedSeatVal->setObjectName("selectedSeatVal");
    selectedSeatVal->setStyleSheet("font-size: 22px; font-weight: bold; color: #1a237e; background: transparent;");

    confirmLay->addWidget(selectedSeatLbl);
    confirmLay->addWidget(selectedSeatVal);
    confirmLay->addStretch();

    QPushButton *clearBtn = new QPushButton("Clear");
    clearBtn->setStyleSheet("QPushButton { background: #c62828; color: white; border: none; border-radius: 6px; padding: 10px 18px; font-size: 14px; font-weight: bold; } QPushButton:hover { background: #b71c1c; }");
    confirmBookingBtn = new QPushButton("Confirm Booking");
    confirmBookingBtn->setStyleSheet("QPushButton { background: #2e7d32; color: white; border: none; border-radius: 6px; padding: 10px 18px; font-size: 14px; font-weight: bold; } QPushButton:hover { background: #1b5e20; }");

    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearBookingForm);
    connect(confirmBookingBtn, &QPushButton::clicked, this, &MainWindow::onConfirmBooking);

    confirmLay->addWidget(clearBtn);
    confirmLay->addWidget(confirmBookingBtn);

    contentLay->addWidget(infoGroup, 3);
    contentLay->addWidget(seatGroup, 3);
    contentLay->addWidget(confirmGroup, 2);
    mainLay->addLayout(contentLay);
}

void MainWindow::loadRouteCombo() {
    routeCombo->clear();
    routeCombo->addItem("-- Select Route --", "");
    for (const Route &r : fleetManager.getAllRoutes())
        routeCombo->addItem(r.getFromCity() + " -> " + r.getToCity(), r.getRouteId().trimmed());
}

void MainWindow::onRouteComboChanged(int index) {
    QString routeId = routeCombo->itemData(index).toString();
    loadScheduleCombo(routeId);
}

void MainWindow::loadScheduleCombo(const QString &routeId) {
    scheduleCombo->clear();
    scheduleCombo->addItem("-- Select Schedule --", "");
    if (routeId.isEmpty()) return;
    QString trimmedRouteId = routeId.trimmed();
    for (const Schedule &s : schedules) {
        if (s.getRouteId().trimmed() != trimmedRouteId) continue;
        QString label = s.getDepartureTime() + " | " + s.getDate() + " | BDT " + QString::number(s.getFare());
        scheduleCombo->addItem(label, s.getScheduleId());
    }
}

void MainWindow::onScheduleComboChanged(int index) {
    QString scheduleId = scheduleCombo->itemData(index).toString();
    if (scheduleId.isEmpty()) {
        fareLabel->setText("Fare: BDT 0");
        return;
    }
    for (const Schedule &s : schedules) {
        if (s.getScheduleId() == scheduleId) {
            fareLabel->setText("Fare: BDT " + QString::number(s.getFare()));
            currentScheduleId = scheduleId;
            loadSeatMap(scheduleId);
            break;
        }
    }
}

void MainWindow::loadSeatMap(const QString &scheduleId) {
    while (seatGrid->count() > 0) {
        QLayoutItem *item = seatGrid->takeAt(0);
        delete item->widget();
        delete item;
    }

    QList<Seat> seats = bookingManager.getSeatsBySchedule(scheduleId);
    if (seats.isEmpty()) {
        for (const Schedule &s : schedules) {
            if (s.getScheduleId() == scheduleId) {
                Bus b = fleetManager.getBus(s.getBusId());
                int cap = b.getCapacity() > 0 ? b.getCapacity() : s.getAvailableSeats();
                bookingManager.generateSeats(scheduleId, cap);
                seats = bookingManager.getSeatsBySchedule(scheduleId);
                break;
            }
        }
    }

    int col = 0, row = 0;
    for (const Seat &seat : seats) {
        QPushButton *btn = new QPushButton(seat.getSeatNumber());
        btn->setFixedSize(52, 38);
        QString seatNum = seat.getSeatNumber();
        if (seatNum == selectedSeat) {
            btn->setStyleSheet("background: #1a237e; color: white; border-radius: 5px; font-size: 12px; font-weight: bold;");
        } else if (seat.isAvailable()) {
            btn->setStyleSheet("background: #4caf50; color: white; border-radius: 5px; font-size: 12px;");
            connect(btn, &QPushButton::clicked, this, [this, seatNum]() {
                onSeatButtonClicked(seatNum);
            });
        } else {
            btn->setStyleSheet("background: #ef5350; color: white; border-radius: 5px; font-size: 12px;");
            btn->setEnabled(false);
        }
        seatGrid->addWidget(btn, row, col);
        col++;
        if (col >= 4) { col = 0; row++; }
    }
}

void MainWindow::onSeatButtonClicked(const QString &seatNumber) {
    selectedSeat = seatNumber;
    QLabel *val = bookingPage->findChild<QLabel*>("selectedSeatVal");
    if (val) val->setText(seatNumber);
    loadSeatMap(currentScheduleId);
}

void MainWindow::clearBookingForm() {
    nameInput->clear();
    nidInput->clear();
    contactInput->clear();
    emailInput->clear();
    routeCombo->setCurrentIndex(0);
    scheduleCombo->clear();
    fareLabel->setText("Fare: BDT 0");
    selectedSeat = "";
    currentScheduleId = "";
    QLabel *val = bookingPage->findChild<QLabel*>("selectedSeatVal");
    if (val) val->setText("-");
    while (seatGrid->count() > 0) {
        QLayoutItem *item = seatGrid->takeAt(0);
        delete item->widget();
        delete item;
    }
}

void MainWindow::onConfirmBooking() {
    if (nameInput->text().isEmpty() || nidInput->text().isEmpty() ||
        contactInput->text().isEmpty() || emailInput->text().isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please fill all passenger information.");
        return;
    }
    if (currentScheduleId.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a schedule.");
        return;
    }
    if (selectedSeat.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a seat.");
        return;
    }
    if (!bookingManager.isSeatAvailable(currentScheduleId, selectedSeat)) {
        QMessageBox::warning(this, "Warning", "This seat is already booked.");
        return;
    }

    QString passengerId = "P" + QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    Passenger passenger(passengerId, nameInput->text(), nidInput->text(), contactInput->text(), emailInput->text());
    passengers.append(passenger);
    savePassengers();

    QString bookingRef = bookingManager.generateBookingRef();
    QString bookingDate = QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm");
    Booking booking(bookingRef, passengerId, currentScheduleId, selectedSeat, bookingDate, "Confirmed");
    bookingManager.addBooking(booking);
    bookingManager.reserveSeat(currentScheduleId, selectedSeat);

    for (int i = 0; i < schedules.size(); i++) {
        if (schedules[i].getScheduleId() == currentScheduleId) {
            schedules[i].decreaseSeat();
            break;
        }
    }
    saveSchedules();

    Schedule currentSchedule;
    for (const Schedule &s : schedules)
        if (s.getScheduleId() == currentScheduleId) { currentSchedule = s; break; }
    Route currentRoute = fleetManager.getRoute(currentSchedule.getRouteId());
    Bus currentBus = fleetManager.getBus(currentSchedule.getBusId());

    Ticket ticket = ticketManager.createTicket(booking, passenger, currentSchedule, currentRoute, currentBus);
    ticketManager.saveTicketFile(ticket);

    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Booking Confirmed");
    dialog->setMinimumWidth(420);
    dialog->setStyleSheet(
        "QDialog { background: #ffffff; }"
        "QWidget { background: #ffffff; }"
        "QLabel { color: #212121; background: #ffffff; }"
        "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 10px 18px; font-size: 14px; }"
    );
    QVBoxLayout *dLay = new QVBoxLayout(dialog);
    dLay->setSpacing(10);
    dLay->setContentsMargins(24, 20, 24, 20);

    QLabel *successLbl = new QLabel("Booking Confirmed!");
    successLbl->setStyleSheet("font-size: 20px; font-weight: bold; color: #2e7d32; background: white;");
    successLbl->setAlignment(Qt::AlignCenter);
    dLay->addWidget(successLbl);

    QLabel *refLbl = new QLabel("Ref: " + bookingRef);
    refLbl->setStyleSheet("font-size: 14px; color: #1a237e; font-weight: bold; background: white;");
    refLbl->setAlignment(Qt::AlignCenter);
    dLay->addWidget(refLbl);

    auto makeRow = [](QString label, QString value) -> QWidget* {
        QWidget *w = new QWidget();
        w->setStyleSheet("background: white;");
        QHBoxLayout *l = new QHBoxLayout(w);
        l->setContentsMargins(0, 4, 0, 4);
        QLabel *lbl = new QLabel(label);
        lbl->setStyleSheet("color: #757575; font-size: 13px; background: white;");
        lbl->setFixedWidth(120);
        QLabel *val = new QLabel(value);
        val->setStyleSheet("font-size: 13px; color: #212121; background: white;");
        l->addWidget(lbl);
        l->addWidget(val);
        return w;
    };

    dLay->addWidget(makeRow("Passenger:", passenger.getName()));
    dLay->addWidget(makeRow("Route:", currentRoute.getFromCity() + " -> " + currentRoute.getToCity()));
    dLay->addWidget(makeRow("Bus:", currentBus.getBusNumber()));
    dLay->addWidget(makeRow("Seat:", selectedSeat));
    dLay->addWidget(makeRow("Departure:", currentSchedule.getDepartureTime()));
    dLay->addWidget(makeRow("Date:", currentSchedule.getDate()));
    dLay->addWidget(makeRow("Fare:", "BDT " + QString::number(currentSchedule.getFare())));

    QPushButton *closeBtn = new QPushButton("Close");
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    dLay->addWidget(closeBtn);

    dialog->exec();
    clearBookingForm();
}

// ─── ADMIN LOGIN ─────────────────────────────────────────────
bool MainWindow::showAdminLogin() {
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Admin Login");
    dialog->setFixedSize(380, 280);
    dialog->setStyleSheet(
        "QDialog { background: #ffffff; }"
        "QWidget { background: #ffffff; }"
        "QLabel { color: #212121; font-size: 14px; background: white; }"
        "QLineEdit { background: white; color: #212121; border: 2px solid #c5cae9; border-radius: 6px; padding: 10px 14px; font-size: 14px; min-height: 40px; }"
        "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 10px 18px; font-size: 14px; min-height: 42px; }"
    );
    QVBoxLayout *lay = new QVBoxLayout(dialog);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLabel *title = new QLabel("Admin Login");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #1a237e; background: white;");
    title->setAlignment(Qt::AlignCenter);

    QLineEdit *userInput = new QLineEdit();
    userInput->setPlaceholderText("Username");

    QLineEdit *passInput = new QLineEdit();
    passInput->setPlaceholderText("Password");
    passInput->setEchoMode(QLineEdit::Password);

    QPushButton *loginBtn = new QPushButton("Login");
    QLabel *errorLbl = new QLabel("");
    errorLbl->setStyleSheet("color: #c62828; font-size: 12px; background: white;");
    errorLbl->setAlignment(Qt::AlignCenter);

    bool success = false;
    connect(loginBtn, &QPushButton::clicked, this, [&]() {
        if (userInput->text() == ADMIN_USERNAME && passInput->text() == ADMIN_PASSWORD) {
            success = true;
            isAdminLoggedIn = true;
            dialog->accept();
        } else {
            errorLbl->setText("Invalid username or password.");
        }
    });

    lay->addWidget(title);
    lay->addWidget(userInput);
    lay->addWidget(passInput);
    lay->addWidget(loginBtn);
    lay->addWidget(errorLbl);
    dialog->exec();
    return success;
}

// ─── ADMIN PAGE SETUP ────────────────────────────────────────
void MainWindow::setupAdminPage() {
    adminPage = new QWidget();
    adminPage->setStyleSheet("background: #f5f6fa;");
    QHBoxLayout *lay = new QHBoxLayout(adminPage);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    adminSidebar = new QListWidget();
    adminSidebar->setFixedWidth(180);
    adminSidebar->setStyleSheet(
        "QListWidget { background: #283593; border: none; }"
        "QListWidget::item { color: #c5cae9; padding: 14px 10px; font-size: 13px; }"
        "QListWidget::item:selected { background: #1a237e; color: white; border-left: 4px solid #ffca28; }"
        "QListWidget::item:hover { background: #303f9f; color: white; }"
    );
    adminSidebar->addItem("  Bus Management");
    adminSidebar->addItem("  Route & Schedule");
    adminSidebar->addItem("  Passengers");
    adminSidebar->addItem("  All Bookings");
    adminSidebar->addItem("  Logout");
    adminSidebar->setCurrentRow(0);

    adminStack = new QStackedWidget();
    adminStack->addWidget(setupAdminBusPage());
    adminStack->addWidget(setupAdminRoutePage());
    adminStack->addWidget(setupAdminPassengerPage());
    adminStack->addWidget(setupAdminBookingPage());

    connect(adminSidebar, &QListWidget::currentRowChanged, this, &MainWindow::onAdminSidebarChanged);

    lay->addWidget(adminSidebar);
    lay->addWidget(adminStack);
}

void MainWindow::onAdminSidebarChanged(int index) {
    if (index == 4) {
        isAdminLoggedIn = false;
        sidebar->setCurrentRow(0);
        adminSidebar->setCurrentRow(0);
        return;
    }
    adminStack->setCurrentIndex(index);
    if (index == 0) loadAdminBusTable();
    else if (index == 1) { loadAdminRouteTable(); loadAdminScheduleTable(); }
    else if (index == 2) loadAdminPassengerTable();
    else if (index == 3) loadAdminBookingTable();
}

// ─── ADMIN SUB-PAGES ─────────────────────────────────────────
QWidget* MainWindow::setupAdminBusPage() {
    QWidget *page = new QWidget();
    page->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *lay = new QVBoxLayout(page);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(12);

    QLabel *title = new QLabel("Bus Management");
    title->setObjectName("titleLabel");

    QHBoxLayout *btnLay = new QHBoxLayout();
    QPushButton *addBtn = new QPushButton("Add Bus");
    QPushButton *editBtn = new QPushButton("Edit Bus");
    QPushButton *delBtn = new QPushButton("Delete Bus");
    QString btnStyle = "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #283593; }";
    QString dangerStyle = "QPushButton { background: #c62828; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #b71c1c; }";
    addBtn->setStyleSheet(btnStyle);
    editBtn->setStyleSheet(btnStyle);
    delBtn->setStyleSheet(dangerStyle);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdminAddBus);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onAdminEditBus);
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onAdminDeleteBus);
    btnLay->addWidget(addBtn);
    btnLay->addWidget(editBtn);
    btnLay->addWidget(delBtn);
    btnLay->addStretch();

    adminBusTable = new QTableWidget();
    adminBusTable->setColumnCount(4);
    adminBusTable->setHorizontalHeaderLabels({"Bus Number", "Type", "Capacity", "Status"});
    adminBusTable->horizontalHeader()->setStretchLastSection(true);
    adminBusTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminBusTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    lay->addWidget(title);
    lay->addLayout(btnLay);
    lay->addWidget(adminBusTable);
    return page;
}

QWidget* MainWindow::setupAdminRoutePage() {
    QWidget *page = new QWidget();
    page->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *lay = new QVBoxLayout(page);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(12);

    QLabel *title = new QLabel("Route & Schedule Management");
    title->setObjectName("titleLabel");

    QGroupBox *routeGroup = new QGroupBox("Routes");
    QVBoxLayout *rLay = new QVBoxLayout(routeGroup);
    QHBoxLayout *rBtnLay = new QHBoxLayout();
    QString btnStyle = "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #283593; }";
    QString dangerStyle = "QPushButton { background: #c62828; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #b71c1c; }";
    QPushButton *addRBtn = new QPushButton("Add Route");
    QPushButton *editRBtn = new QPushButton("Edit Route");
    QPushButton *delRBtn = new QPushButton("Delete Route");
    addRBtn->setStyleSheet(btnStyle);
    editRBtn->setStyleSheet(btnStyle);
    delRBtn->setStyleSheet(dangerStyle);
    connect(addRBtn, &QPushButton::clicked, this, &MainWindow::onAdminAddRoute);
    connect(editRBtn, &QPushButton::clicked, this, &MainWindow::onAdminEditRoute);
    connect(delRBtn, &QPushButton::clicked, this, &MainWindow::onAdminDeleteRoute);
    rBtnLay->addWidget(addRBtn);
    rBtnLay->addWidget(editRBtn);
    rBtnLay->addWidget(delRBtn);
    rBtnLay->addStretch();
    adminRouteTable = new QTableWidget();
    adminRouteTable->setColumnCount(4);
    adminRouteTable->setHorizontalHeaderLabels({"Route ID", "From", "To", "Distance (km)"});
    adminRouteTable->horizontalHeader()->setStretchLastSection(true);
    adminRouteTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminRouteTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    adminRouteTable->setFixedHeight(180);
    rLay->addLayout(rBtnLay);
    rLay->addWidget(adminRouteTable);

    QGroupBox *schedGroup = new QGroupBox("Schedules");
    QVBoxLayout *sLay = new QVBoxLayout(schedGroup);
    QHBoxLayout *sBtnLay = new QHBoxLayout();
    QPushButton *addSBtn = new QPushButton("Add Schedule");
    QPushButton *editSBtn = new QPushButton("Edit Schedule");
    QPushButton *delSBtn = new QPushButton("Delete Schedule");
    addSBtn->setStyleSheet(btnStyle);
    editSBtn->setStyleSheet(btnStyle);
    delSBtn->setStyleSheet(dangerStyle);
    connect(addSBtn, &QPushButton::clicked, this, &MainWindow::onAdminAddSchedule);
    connect(editSBtn, &QPushButton::clicked, this, &MainWindow::onAdminEditSchedule);
    connect(delSBtn, &QPushButton::clicked, this, &MainWindow::onAdminDeleteSchedule);
    sBtnLay->addWidget(addSBtn);
    sBtnLay->addWidget(editSBtn);
    sBtnLay->addWidget(delSBtn);
    sBtnLay->addStretch();
    adminScheduleTable = new QTableWidget();
    adminScheduleTable->setColumnCount(6);
    adminScheduleTable->setHorizontalHeaderLabels({"Schedule ID", "Route", "Bus", "Date", "Time", "Fare"});
    adminScheduleTable->horizontalHeader()->setStretchLastSection(true);
    adminScheduleTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminScheduleTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    sLay->addLayout(sBtnLay);
    sLay->addWidget(adminScheduleTable);

    lay->addWidget(title);
    lay->addWidget(routeGroup);
    lay->addWidget(schedGroup);
    return page;
}

QWidget* MainWindow::setupAdminPassengerPage() {
    QWidget *page = new QWidget();
    page->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *lay = new QVBoxLayout(page);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(12);

    QLabel *title = new QLabel("Passenger Management");
    title->setObjectName("titleLabel");

    QHBoxLayout *btnLay = new QHBoxLayout();
    QPushButton *addBtn = new QPushButton("Add Passenger");
    QPushButton *editBtn = new QPushButton("Edit Passenger");
    QPushButton *delBtn = new QPushButton("Delete Passenger");
    QString btnStyle = "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #283593; }";
    QString dangerStyle = "QPushButton { background: #c62828; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #b71c1c; }";
    addBtn->setStyleSheet(btnStyle);
    editBtn->setStyleSheet(btnStyle);
    delBtn->setStyleSheet(dangerStyle);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdminAddPassenger);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onAdminEditPassenger);
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onAdminDeletePassenger);
    btnLay->addWidget(addBtn);
    btnLay->addWidget(editBtn);
    btnLay->addWidget(delBtn);
    btnLay->addStretch();

    adminPassengerTable = new QTableWidget();
    adminPassengerTable->setColumnCount(5);
    adminPassengerTable->setHorizontalHeaderLabels({"ID", "Name", "National ID", "Contact", "Email"});
    adminPassengerTable->horizontalHeader()->setStretchLastSection(true);
    adminPassengerTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminPassengerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    lay->addWidget(title);
    lay->addLayout(btnLay);
    lay->addWidget(adminPassengerTable);
    return page;
}

QWidget* MainWindow::setupAdminBookingPage() {
    QWidget *page = new QWidget();
    page->setStyleSheet("background: #f5f6fa;");
    QVBoxLayout *lay = new QVBoxLayout(page);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(12);

    QLabel *title = new QLabel("All Bookings");
    title->setObjectName("titleLabel");

    QHBoxLayout *btnLay = new QHBoxLayout();
    QPushButton *cancelBtn = new QPushButton("Cancel Booking");
    QPushButton *reprintBtn = new QPushButton("Reprint Ticket");
    cancelBtn->setStyleSheet("QPushButton { background: #c62828; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #b71c1c; }");
    reprintBtn->setStyleSheet("QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 8px 18px; font-size: 13px; font-weight: bold; } QPushButton:hover { background: #283593; }");
    connect(cancelBtn, &QPushButton::clicked, this, &MainWindow::onAdminCancelBooking);
    connect(reprintBtn, &QPushButton::clicked, this, &MainWindow::onAdminReprintTicket);
    btnLay->addWidget(cancelBtn);
    btnLay->addWidget(reprintBtn);
    btnLay->addStretch();

    adminBookingTable = new QTableWidget();
    adminBookingTable->setColumnCount(6);
    adminBookingTable->setHorizontalHeaderLabels({"Booking Ref", "Passenger ID", "Schedule", "Seat", "Date", "Status"});
    adminBookingTable->horizontalHeader()->setStretchLastSection(true);
    adminBookingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminBookingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    lay->addWidget(title);
    lay->addLayout(btnLay);
    lay->addWidget(adminBookingTable);
    return page;
}

// ─── ADMIN TABLE LOADERS ─────────────────────────────────────
void MainWindow::loadAdminBusTable() {
    QList<Bus> buses = fleetManager.getAllBuses();
    adminBusTable->setRowCount(buses.size());
    for (int i = 0; i < buses.size(); i++) {
        adminBusTable->setItem(i, 0, new QTableWidgetItem(buses[i].getBusNumber()));
        adminBusTable->setItem(i, 1, new QTableWidgetItem(buses[i].getType()));
        adminBusTable->setItem(i, 2, new QTableWidgetItem(QString::number(buses[i].getCapacity())));
        adminBusTable->setItem(i, 3, new QTableWidgetItem(buses[i].getStatus()));
    }
}

void MainWindow::loadAdminRouteTable() {
    QList<Route> routes = fleetManager.getAllRoutes();
    adminRouteTable->setRowCount(routes.size());
    for (int i = 0; i < routes.size(); i++) {
        adminRouteTable->setItem(i, 0, new QTableWidgetItem(routes[i].getRouteId()));
        adminRouteTable->setItem(i, 1, new QTableWidgetItem(routes[i].getFromCity()));
        adminRouteTable->setItem(i, 2, new QTableWidgetItem(routes[i].getToCity()));
        adminRouteTable->setItem(i, 3, new QTableWidgetItem(QString::number(routes[i].getDistance())));
    }
}

void MainWindow::loadAdminScheduleTable() {
    adminScheduleTable->setRowCount(schedules.size());
    for (int i = 0; i < schedules.size(); i++) {
        Route r = fleetManager.getRoute(schedules[i].getRouteId());
        adminScheduleTable->setItem(i, 0, new QTableWidgetItem(schedules[i].getScheduleId()));
        adminScheduleTable->setItem(i, 1, new QTableWidgetItem(r.getFromCity() + " -> " + r.getToCity()));
        adminScheduleTable->setItem(i, 2, new QTableWidgetItem(schedules[i].getBusId()));
        adminScheduleTable->setItem(i, 3, new QTableWidgetItem(schedules[i].getDate()));
        adminScheduleTable->setItem(i, 4, new QTableWidgetItem(schedules[i].getDepartureTime()));
        adminScheduleTable->setItem(i, 5, new QTableWidgetItem(QString::number(schedules[i].getFare())));
    }
}

void MainWindow::loadAdminPassengerTable() {
    adminPassengerTable->setRowCount(passengers.size());
    for (int i = 0; i < passengers.size(); i++) {
        adminPassengerTable->setItem(i, 0, new QTableWidgetItem(passengers[i].getPassengerId()));
        adminPassengerTable->setItem(i, 1, new QTableWidgetItem(passengers[i].getName()));
        adminPassengerTable->setItem(i, 2, new QTableWidgetItem(passengers[i].getNationalId()));
        adminPassengerTable->setItem(i, 3, new QTableWidgetItem(passengers[i].getContact()));
        adminPassengerTable->setItem(i, 4, new QTableWidgetItem(passengers[i].getEmail()));
    }
}

void MainWindow::loadAdminBookingTable() {
    QList<Booking> bookings = bookingManager.getAllBookings();
    adminBookingTable->setRowCount(bookings.size());
    for (int i = 0; i < bookings.size(); i++) {
        adminBookingTable->setItem(i, 0, new QTableWidgetItem(bookings[i].getBookingRef()));
        adminBookingTable->setItem(i, 1, new QTableWidgetItem(bookings[i].getPassengerId()));
        adminBookingTable->setItem(i, 2, new QTableWidgetItem(bookings[i].getScheduleId()));
        adminBookingTable->setItem(i, 3, new QTableWidgetItem(bookings[i].getSeatNumber()));
        adminBookingTable->setItem(i, 4, new QTableWidgetItem(bookings[i].getBookingDate()));
        adminBookingTable->setItem(i, 5, new QTableWidgetItem(bookings[i].getStatus()));
    }
}

// ─── DIALOG STYLE HELPER ─────────────────────────────────────
static QString dialogStyle() {
    return
        "QDialog { background: #ffffff; }"
        "QWidget { background: #ffffff; }"
        "QLabel { color: #212121; background: #ffffff; font-size: 15px; }"
        "QLineEdit { background: white; color: #212121; border: 2px solid #c5cae9; border-radius: 6px; padding: 10px 14px; font-size: 15px; min-height: 42px; max-height: 42px; }"
        "QComboBox { background: white; color: #212121; border: 2px solid #c5cae9; border-radius: 6px; padding: 0px 14px; font-size: 15px; min-height: 42px; max-height: 42px; }"
        "QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: right center; width: 24px; border: none; }"
        "QComboBox QAbstractItemView { background: white; color: #212121; selection-background-color: #e8eaf6; border: 1px solid #c5cae9; font-size: 15px; padding: 4px; }"
        "QPushButton { background: #1a237e; color: white; border: none; border-radius: 6px; padding: 12px 18px; font-size: 15px; min-height: 44px; }"
        "QPushButton:hover { background: #283593; }";
}

// ─── BUS CRUD ────────────────────────────────────────────────
void MainWindow::onAdminAddBus() {
    QDialog *d = new QDialog(this);
    d->setWindowTitle("Add Bus");
    d->setFixedSize(480, 440);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *numIn = new QLineEdit();
    numIn->setPlaceholderText("Bus Number (e.g. BD-1001)");
    QComboBox *typeIn = new QComboBox();
    typeIn->addItems({"AC", "Non-AC"});
    QLineEdit *capIn = new QLineEdit();
    capIn->setPlaceholderText("Capacity (e.g. 40)");
    QComboBox *statusIn = new QComboBox();
    statusIn->addItems({"Active", "Inactive"});
    QPushButton *saveBtn = new QPushButton("Save");

    lay->addWidget(new QLabel("Bus Number:")); lay->addWidget(numIn);
    lay->addWidget(new QLabel("Type:"));       lay->addWidget(typeIn);
    lay->addWidget(new QLabel("Capacity:"));   lay->addWidget(capIn);
    lay->addWidget(new QLabel("Status:"));     lay->addWidget(statusIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        if (numIn->text().isEmpty() || capIn->text().isEmpty()) {
            QMessageBox::warning(d, "Warning", "Please fill all fields.");
            return;
        }
        Bus bus(numIn->text(), typeIn->currentText(), capIn->text().toInt(), statusIn->currentText());
        fleetManager.addBus(bus);
        loadAdminBusTable();
        loadRouteCombo();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminEditBus() {
    int row = adminBusTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a bus."); return; }
    QString busNum = adminBusTable->item(row, 0)->text();
    Bus bus = fleetManager.getBus(busNum);

    QDialog *d = new QDialog(this);
    d->setWindowTitle("Edit Bus");
    d->setFixedSize(480, 440);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *numIn = new QLineEdit(bus.getBusNumber());
    QComboBox *typeIn = new QComboBox();
    typeIn->addItems({"AC", "Non-AC"});
    typeIn->setCurrentText(bus.getType());
    QLineEdit *capIn = new QLineEdit(QString::number(bus.getCapacity()));
    QComboBox *statusIn = new QComboBox();
    statusIn->addItems({"Active", "Inactive"});
    statusIn->setCurrentText(bus.getStatus());
    QPushButton *saveBtn = new QPushButton("Update");

    lay->addWidget(new QLabel("Bus Number:")); lay->addWidget(numIn);
    lay->addWidget(new QLabel("Type:"));       lay->addWidget(typeIn);
    lay->addWidget(new QLabel("Capacity:"));   lay->addWidget(capIn);
    lay->addWidget(new QLabel("Status:"));     lay->addWidget(statusIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        Bus updated(numIn->text(), typeIn->currentText(), capIn->text().toInt(), statusIn->currentText());
        fleetManager.updateBus(busNum, updated);
        loadAdminBusTable();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminDeleteBus() {
    int row = adminBusTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a bus."); return; }
    QString busNum = adminBusTable->item(row, 0)->text();
    auto reply = QMessageBox::question(this, "Confirm", "Delete bus " + busNum + "?");
    if (reply == QMessageBox::Yes) {
        fleetManager.deleteBus(busNum);
        loadAdminBusTable();
    }
}

// ─── ROUTE CRUD ──────────────────────────────────────────────
void MainWindow::onAdminAddRoute() {
    QDialog *d = new QDialog(this);
    d->setWindowTitle("Add Route");
    d->setFixedSize(480, 420);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *idIn   = new QLineEdit(); idIn->setPlaceholderText("Route ID (e.g. R001)");
    QLineEdit *fromIn = new QLineEdit(); fromIn->setPlaceholderText("From City");
    QLineEdit *toIn   = new QLineEdit(); toIn->setPlaceholderText("To City");
    QLineEdit *distIn = new QLineEdit(); distIn->setPlaceholderText("Distance (km)");
    QPushButton *saveBtn = new QPushButton("Save");

    lay->addWidget(new QLabel("Route ID:"));   lay->addWidget(idIn);
    lay->addWidget(new QLabel("From:"));       lay->addWidget(fromIn);
    lay->addWidget(new QLabel("To:"));         lay->addWidget(toIn);
    lay->addWidget(new QLabel("Distance:"));   lay->addWidget(distIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        if (idIn->text().isEmpty() || fromIn->text().isEmpty() || toIn->text().isEmpty()) {
            QMessageBox::warning(d, "Warning", "Please fill all fields.");
            return;
        }
        Route route(idIn->text(), fromIn->text(), toIn->text(), distIn->text().toDouble());
        fleetManager.addRoute(route);
        loadAdminRouteTable();
        loadRouteTable();
        loadRouteCombo();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminEditRoute() {
    int row = adminRouteTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a route."); return; }
    QString routeId = adminRouteTable->item(row, 0)->text();
    Route route = fleetManager.getRoute(routeId);

    QDialog *d = new QDialog(this);
    d->setWindowTitle("Edit Route");
    d->setFixedSize(480, 420);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *idIn   = new QLineEdit(route.getRouteId());
    QLineEdit *fromIn = new QLineEdit(route.getFromCity());
    QLineEdit *toIn   = new QLineEdit(route.getToCity());
    QLineEdit *distIn = new QLineEdit(QString::number(route.getDistance()));
    QPushButton *saveBtn = new QPushButton("Update");

    lay->addWidget(new QLabel("Route ID:"));   lay->addWidget(idIn);
    lay->addWidget(new QLabel("From:"));       lay->addWidget(fromIn);
    lay->addWidget(new QLabel("To:"));         lay->addWidget(toIn);
    lay->addWidget(new QLabel("Distance:"));   lay->addWidget(distIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        Route updated(idIn->text(), fromIn->text(), toIn->text(), distIn->text().toDouble());
        fleetManager.updateRoute(routeId, updated);
        loadAdminRouteTable();
        loadRouteTable();
        loadRouteCombo();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminDeleteRoute() {
    int row = adminRouteTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a route."); return; }
    QString routeId = adminRouteTable->item(row, 0)->text();
    auto reply = QMessageBox::question(this, "Confirm", "Delete route " + routeId + "?");
    if (reply == QMessageBox::Yes) {
        fleetManager.deleteRoute(routeId);
        loadAdminRouteTable();
        loadRouteTable();
        loadRouteCombo();
    }
}

// ─── SCHEDULE CRUD ───────────────────────────────────────────
void MainWindow::onAdminAddSchedule() {
    QDialog *d = new QDialog(this);
    d->setWindowTitle("Add Schedule");
    d->setFixedSize(500, 560);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *idIn   = new QLineEdit(); idIn->setPlaceholderText("Schedule ID (e.g. SC001)");
    QComboBox *routeIn = new QComboBox();
    for (const Route &r : fleetManager.getAllRoutes())
        routeIn->addItem(r.getFromCity() + " -> " + r.getToCity(), r.getRouteId());
    QComboBox *busIn = new QComboBox();
    for (const Bus &b : fleetManager.getAllBuses())
        busIn->addItem(b.getBusNumber(), b.getBusNumber());
    QLineEdit *dateIn = new QLineEdit(); dateIn->setPlaceholderText("Date (DD/MM/YYYY)");
    QLineEdit *timeIn = new QLineEdit(); timeIn->setPlaceholderText("Time (e.g. 08:30 AM)");
    QLineEdit *fareIn = new QLineEdit(); fareIn->setPlaceholderText("Fare (BDT)");
    QPushButton *saveBtn = new QPushButton("Save");

    lay->addWidget(new QLabel("Schedule ID:")); lay->addWidget(idIn);
    lay->addWidget(new QLabel("Route:"));       lay->addWidget(routeIn);
    lay->addWidget(new QLabel("Bus:"));         lay->addWidget(busIn);
    lay->addWidget(new QLabel("Date:"));        lay->addWidget(dateIn);
    lay->addWidget(new QLabel("Time:"));        lay->addWidget(timeIn);
    lay->addWidget(new QLabel("Fare:"));        lay->addWidget(fareIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        if (idIn->text().isEmpty() || dateIn->text().isEmpty() || timeIn->text().isEmpty() || fareIn->text().isEmpty()) {
            QMessageBox::warning(d, "Warning", "Please fill all fields.");
            return;
        }
        QString routeId = routeIn->currentData().toString();
        QString busId   = busIn->currentData().toString();
        Bus bus = fleetManager.getBus(busId);
        Schedule s(idIn->text(), routeId, busId, dateIn->text(), timeIn->text(), fareIn->text().toDouble(), bus.getCapacity());
        schedules.append(s);
        bookingManager.generateSeats(s.getScheduleId(), bus.getCapacity());
        saveSchedules();
        loadAdminScheduleTable();
        loadScheduleCombo(routeId);
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminEditSchedule() {
    int row = adminScheduleTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a schedule."); return; }
    QString schedId = adminScheduleTable->item(row, 0)->text();

    for (int i = 0; i < schedules.size(); i++) {
        if (schedules[i].getScheduleId() != schedId) continue;
        QDialog *d = new QDialog(this);
        d->setWindowTitle("Edit Schedule");
        d->setFixedSize(480, 340);
        d->setStyleSheet(dialogStyle());
        QVBoxLayout *lay = new QVBoxLayout(d);
        lay->setSpacing(14);
        lay->setContentsMargins(28, 24, 28, 24);

        QLineEdit *dateIn = new QLineEdit(schedules[i].getDate());
        QLineEdit *timeIn = new QLineEdit(schedules[i].getDepartureTime());
        QLineEdit *fareIn = new QLineEdit(QString::number(schedules[i].getFare()));
        QPushButton *saveBtn = new QPushButton("Update");

        lay->addWidget(new QLabel("Date:"));  lay->addWidget(dateIn);
        lay->addWidget(new QLabel("Time:"));  lay->addWidget(timeIn);
        lay->addWidget(new QLabel("Fare:"));  lay->addWidget(fareIn);
        lay->addWidget(saveBtn);

        connect(saveBtn, &QPushButton::clicked, this, [&, i]() {
            schedules[i].setDate(dateIn->text());
            schedules[i].setDepartureTime(timeIn->text());
            schedules[i].setFare(fareIn->text().toDouble());
            saveSchedules();
            loadAdminScheduleTable();
            d->accept();
        });
        d->exec();
        break;
    }
}

void MainWindow::onAdminDeleteSchedule() {
    int row = adminScheduleTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a schedule."); return; }
    QString schedId = adminScheduleTable->item(row, 0)->text();
    auto reply = QMessageBox::question(this, "Confirm", "Delete schedule " + schedId + "?");
    if (reply == QMessageBox::Yes) {
        for (int i = 0; i < schedules.size(); i++) {
            if (schedules[i].getScheduleId() == schedId) {
                schedules.removeAt(i);
                break;
            }
        }
        saveSchedules();
        loadAdminScheduleTable();
    }
}

// ─── PASSENGER CRUD ──────────────────────────────────────────
void MainWindow::onAdminAddPassenger() {
    QDialog *d = new QDialog(this);
    d->setWindowTitle("Add Passenger");
    d->setFixedSize(480, 460);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *nameIn = new QLineEdit(); nameIn->setPlaceholderText("Full Name");
    QLineEdit *nidIn  = new QLineEdit(); nidIn->setPlaceholderText("National ID");
    QLineEdit *conIn  = new QLineEdit(); conIn->setPlaceholderText("Contact Number");
    QLineEdit *emlIn  = new QLineEdit(); emlIn->setPlaceholderText("Email");
    QPushButton *saveBtn = new QPushButton("Save");

    lay->addWidget(new QLabel("Name:"));        lay->addWidget(nameIn);
    lay->addWidget(new QLabel("National ID:")); lay->addWidget(nidIn);
    lay->addWidget(new QLabel("Contact:"));     lay->addWidget(conIn);
    lay->addWidget(new QLabel("Email:"));       lay->addWidget(emlIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        if (nameIn->text().isEmpty() || nidIn->text().isEmpty()) {
            QMessageBox::warning(d, "Warning", "Please fill all fields.");
            return;
        }
        QString pid = "P" + QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
        Passenger p(pid, nameIn->text(), nidIn->text(), conIn->text(), emlIn->text());
        passengers.append(p);
        savePassengers();
        loadAdminPassengerTable();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminEditPassenger() {
    int row = adminPassengerTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a passenger."); return; }
    Passenger &p = passengers[row];

    QDialog *d = new QDialog(this);
    d->setWindowTitle("Edit Passenger");
    d->setFixedSize(480, 460);
    d->setStyleSheet(dialogStyle());
    QVBoxLayout *lay = new QVBoxLayout(d);
    lay->setSpacing(14);
    lay->setContentsMargins(28, 24, 28, 24);

    QLineEdit *nameIn = new QLineEdit(p.getName());
    QLineEdit *nidIn  = new QLineEdit(p.getNationalId());
    QLineEdit *conIn  = new QLineEdit(p.getContact());
    QLineEdit *emlIn  = new QLineEdit(p.getEmail());
    QPushButton *saveBtn = new QPushButton("Update");

    lay->addWidget(new QLabel("Name:"));        lay->addWidget(nameIn);
    lay->addWidget(new QLabel("National ID:")); lay->addWidget(nidIn);
    lay->addWidget(new QLabel("Contact:"));     lay->addWidget(conIn);
    lay->addWidget(new QLabel("Email:"));       lay->addWidget(emlIn);
    lay->addWidget(saveBtn);

    connect(saveBtn, &QPushButton::clicked, this, [&]() {
        p.setName(nameIn->text());
        p.setNationalId(nidIn->text());
        p.setContact(conIn->text());
        p.setEmail(emlIn->text());
        savePassengers();
        loadAdminPassengerTable();
        d->accept();
    });
    d->exec();
}

void MainWindow::onAdminDeletePassenger() {
    int row = adminPassengerTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a passenger."); return; }
    QString name = passengers[row].getName();
    auto reply = QMessageBox::question(this, "Confirm", "Delete passenger " + name + "?");
    if (reply == QMessageBox::Yes) {
        passengers.removeAt(row);
        savePassengers();
        loadAdminPassengerTable();
    }
}

// ─── BOOKING ACTIONS ─────────────────────────────────────────
void MainWindow::onAdminCancelBooking() {
    int row = adminBookingTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a booking."); return; }
    QString ref    = adminBookingTable->item(row, 0)->text();
    QString schedId = adminBookingTable->item(row, 2)->text();
    auto reply = QMessageBox::question(this, "Confirm", "Cancel booking " + ref + "?");
    if (reply == QMessageBox::Yes) {
        for (int i = 0; i < schedules.size(); i++) {
            if (schedules[i].getScheduleId() == schedId) {
                bookingManager.cancelBooking(ref, schedules[i]);
                break;
            }
        }
        saveSchedules();
        loadAdminBookingTable();
        QMessageBox::information(this, "Done", "Booking cancelled successfully.");
    }
}

void MainWindow::onAdminReprintTicket() {
    int row = adminBookingTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "Warning", "Please select a booking."); return; }
    QString ref = adminBookingTable->item(row, 0)->text();
    QString ticketText = ticketManager.reprintTicket(ref);
    if (ticketText.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Ticket not found.");
        return;
    }
    QDialog *d = new QDialog(this);
    d->setWindowTitle("Ticket - " + ref);
    d->setMinimumSize(420, 400);
    d->setStyleSheet("QDialog { background: white; } QWidget { background: white; }");
    QVBoxLayout *lay = new QVBoxLayout(d);
    QLabel *lbl = new QLabel(ticketText);
    lbl->setStyleSheet("font-family: Courier; font-size: 13px; background: #f5f5f5; padding: 16px; border-radius: 8px; color: #212121;");
    lbl->setWordWrap(true);
    QPushButton *closeBtn = new QPushButton("Close");
    closeBtn->setStyleSheet("background: #1a237e; color: white; border: none; border-radius: 6px; padding: 10px 18px; font-size: 14px;");
    connect(closeBtn, &QPushButton::clicked, d, &QDialog::accept);
    lay->addWidget(lbl);
    lay->addWidget(closeBtn);
    d->exec();
}

void MainWindow::onAdminLogout() {
    isAdminLoggedIn = false;
    sidebar->setCurrentRow(0);
    adminSidebar->setCurrentRow(0);
}
