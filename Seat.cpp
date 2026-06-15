#include "Seat.h"
#include <QStringList>

Seat::Seat() : status("Available") {}

Seat::Seat(QString seatNumber, QString status, QString scheduleId)
    : seatNumber(seatNumber), status(status), scheduleId(scheduleId) {}

QString Seat::getSeatNumber() const { return seatNumber; }
QString Seat::getStatus() const { return status; }
QString Seat::getScheduleId() const { return scheduleId; }

void Seat::setSeatNumber(QString seatNumber) { this->seatNumber = seatNumber; }
void Seat::setStatus(QString status) { this->status = status; }
void Seat::setScheduleId(QString scheduleId) { this->scheduleId = scheduleId; }

bool Seat::isAvailable() const { return status == "Available"; }

QString Seat::toCSV() const {
    return seatNumber + "," + status + "," + scheduleId;
}

Seat Seat::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    return Seat(parts[0], parts[1], parts[2]);
}
