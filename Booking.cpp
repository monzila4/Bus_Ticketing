#include "Booking.h"
#include <QStringList>

Booking::Booking() : status("Confirmed") {}

Booking::Booking(QString bookingRef, QString passengerId, QString scheduleId, QString seatNumber, QString bookingDate, QString status)
    : bookingRef(bookingRef), passengerId(passengerId), scheduleId(scheduleId), seatNumber(seatNumber), bookingDate(bookingDate), status(status) {}

QString Booking::getBookingRef() const { return bookingRef; }
QString Booking::getPassengerId() const { return passengerId; }
QString Booking::getScheduleId() const { return scheduleId; }
QString Booking::getSeatNumber() const { return seatNumber; }
QString Booking::getBookingDate() const { return bookingDate; }
QString Booking::getStatus() const { return status; }

void Booking::setBookingRef(QString bookingRef) { this->bookingRef = bookingRef; }
void Booking::setPassengerId(QString passengerId) { this->passengerId = passengerId; }
void Booking::setScheduleId(QString scheduleId) { this->scheduleId = scheduleId; }
void Booking::setSeatNumber(QString seatNumber) { this->seatNumber = seatNumber; }
void Booking::setBookingDate(QString bookingDate) { this->bookingDate = bookingDate; }
void Booking::setStatus(QString status) { this->status = status; }

void Booking::cancel() { status = "Cancelled"; }
bool Booking::isCancelled() const { return status == "Cancelled"; }

QString Booking::toCSV() const {
    return bookingRef + "," + passengerId + "," + scheduleId + "," + seatNumber + "," + bookingDate + "," + status;
}

Booking Booking::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    return Booking(parts[0], parts[1], parts[2], parts[3], parts[4], parts[5]);
}
