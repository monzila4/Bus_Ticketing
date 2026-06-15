#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QListWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDialog>
#include <QScrollArea>
#include <QDir>
#include <QCoreApplication>

#include "FleetManager.h"
#include "BookingManager.h"
#include "TicketManager.h"
#include "Passenger.h"
#include "Schedule.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    // Managers
    FleetManager fleetManager;
    BookingManager bookingManager;
    TicketManager ticketManager;
    QList<Schedule> schedules;
    QList<Passenger> passengers;

    // Main layout
    QWidget *centralWidget;
    QHBoxLayout *mainLayout;
    QListWidget *sidebar;
    QStackedWidget *stackedWidget;

    // Pages
    QWidget *homePage;
    QWidget *routeBusPage;
    QWidget *bookingPage;
    QWidget *adminPage;

    // Route & Bus page widgets
    QTableWidget *routeTable;
    QTableWidget *busScheduleTable;
    QLabel *selectedRouteLabel;

    // Booking page widgets
    QLineEdit *nameInput;
    QLineEdit *nidInput;
    QLineEdit *contactInput;
    QLineEdit *emailInput;
    QComboBox *routeCombo;
    QComboBox *scheduleCombo;
    QLabel *fareLabel;
    QGridLayout *seatGrid;
    QWidget *seatWidget;
    QString selectedSeat;
    QString currentScheduleId;
    QPushButton *confirmBookingBtn;

    // Admin page widgets
    QStackedWidget *adminStack;
    QListWidget *adminSidebar;
    QTableWidget *adminBusTable;
    QTableWidget *adminRouteTable;
    QTableWidget *adminScheduleTable;
    QTableWidget *adminPassengerTable;
    QTableWidget *adminBookingTable;

    // Admin state
    bool isAdminLoggedIn;
    const QString ADMIN_USERNAME = "admin";
    const QString ADMIN_PASSWORD = "admin123";

    // Setup functions
    void setupManagers();
    void setupSidebar();
    void setupHomePage();
    void setupRouteBusPage();
    void setupBookingPage();
    void setupAdminPage();
    void applyStyles();

    // Admin sub-pages
    QWidget* setupAdminBusPage();
    QWidget* setupAdminRoutePage();
    QWidget* setupAdminPassengerPage();
    QWidget* setupAdminBookingPage();

    // Route & Bus functions
    void loadRouteTable();
    void loadBusScheduleTable(const QString &routeId);

    // Booking functions
    void loadRouteCombo();
    void loadScheduleCombo(const QString &routeId);
    void loadSeatMap(const QString &scheduleId);
    void clearBookingForm();

    // Admin functions
    bool showAdminLogin();
    void loadAdminBusTable();
    void loadAdminRouteTable();
    void loadAdminScheduleTable();
    void loadAdminPassengerTable();
    void loadAdminBookingTable();

    // CSV helpers
    void loadSchedules();
    void saveSchedules();
    void loadPassengers();
    void savePassengers();

private slots:
    void onSidebarChanged(int index);
    void onAdminSidebarChanged(int index);
    void onViewBusesClicked(int row);
    void onRouteComboChanged(int index);
    void onScheduleComboChanged(int index);
    void onSeatButtonClicked(const QString &seatNumber);
    void onConfirmBooking();

    void onAdminAddBus();
    void onAdminEditBus();
    void onAdminDeleteBus();

    void onAdminAddRoute();
    void onAdminEditRoute();
    void onAdminDeleteRoute();

    void onAdminAddSchedule();
    void onAdminEditSchedule();
    void onAdminDeleteSchedule();

    void onAdminAddPassenger();
    void onAdminEditPassenger();
    void onAdminDeletePassenger();

    void onAdminCancelBooking();
    void onAdminReprintTicket();
    void onAdminLogout();
};

#endif
