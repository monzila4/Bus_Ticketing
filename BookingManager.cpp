#include "BookingManager.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>

BookingManager::BookingManager() {}

BookingManager::BookingManager(QString bookingFilePath, QString seatFilePath)
    : bookingFilePath(bookingFilePath), seatFilePath(seatFilePath) {}

void BookingManager::loadBookings() {
    bookings.clear();
    QFile file(bookingFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) bookings.append(Booking::fromCSV(line));
    }
    file.close();
}

void BookingManager::saveBookings() {
    QFile file(bookingFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Booking &b : bookings) out << b.toCSV() << "\n";
    file.close();
}

void BookingManager::addBooking(const Booking &booking) {
    bookings.append(booking);
    saveBookings();
}

void BookingManager::cancelBooking(const QString &bookingRef, Schedule &schedule) {
    for (int i = 0; i < bookings.size(); i++) {
        if (bookings[i].getBookingRef() == bookingRef) {
            releaseSeat(bookings[i].getScheduleId(), bookings[i].getSeatNumber());
            schedule.increaseSeat();
            bookings[i].cancel();
            break;
        }
    }
    saveBookings();
}

Booking BookingManager::getBooking(const QString &bookingRef) const {
    for (const Booking &b : bookings)
        if (b.getBookingRef() == bookingRef) return b;
    return Booking();
}

QList<Booking> BookingManager::getAllBookings() const { return bookings; }

QList<Booking> BookingManager::getBookingsByPassenger(const QString &passengerId) const {
    QList<Booking> result;
    for (const Booking &b : bookings)
        if (b.getPassengerId() == passengerId) result.append(b);
    return result;
}

void BookingManager::loadSeats() {
    seats.clear();
    QFile file(seatFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) seats.append(Seat::fromCSV(line));
    }
    file.close();
}

void BookingManager::saveSeats() {
    QFile file(seatFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Seat &s : seats) out << s.toCSV() << "\n";
    file.close();
}

void BookingManager::generateSeats(const QString &scheduleId, int capacity) {
    QStringList rows = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J"};
    int cols = 4;
    int count = 0;
    for (int r = 0; r < rows.size() && count < capacity; r++) {
        for (int c = 1; c <= cols && count < capacity; c++) {
            QString seatNum = rows[r] + QString::number(c);
            seats.append(Seat(seatNum, "Available", scheduleId));
            count++;
        }
    }
    saveSeats();
}

bool BookingManager::isSeatAvailable(const QString &scheduleId, const QString &seatNumber) const {
    for (const Seat &s : seats)
        if (s.getScheduleId() == scheduleId && s.getSeatNumber() == seatNumber)
            return s.isAvailable();
    return false;
}

void BookingManager::reserveSeat(const QString &scheduleId, const QString &seatNumber) {
    for (int i = 0; i < seats.size(); i++) {
        if (seats[i].getScheduleId() == scheduleId && seats[i].getSeatNumber() == seatNumber) {
            seats[i].setStatus("Reserved");
            break;
        }
    }
    saveSeats();
}

void BookingManager::releaseSeat(const QString &scheduleId, const QString &seatNumber) {
    for (int i = 0; i < seats.size(); i++) {
        if (seats[i].getScheduleId() == scheduleId && seats[i].getSeatNumber() == seatNumber) {
            seats[i].setStatus("Available");
            break;
        }
    }
    saveSeats();
}

QList<Seat> BookingManager::getSeatsBySchedule(const QString &scheduleId) const {
    QList<Seat> result;
    for (const Seat &s : seats)
        if (s.getScheduleId() == scheduleId) result.append(s);
    return result;
}

QString BookingManager::generateBookingRef() const {
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    return "BK" + timestamp + QString::number(bookings.size() + 1);
}
