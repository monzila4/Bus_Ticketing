#include "Bus.h"
#include <QStringList>

Bus::Bus() : capacity(0), status("Active") {}

Bus::Bus(QString busNumber, QString type, int capacity, QString status)
    : busNumber(busNumber), type(type), capacity(capacity), status(status) {}

QString Bus::getBusNumber() const { return busNumber; }
QString Bus::getType() const { return type; }
int Bus::getCapacity() const { return capacity; }
QString Bus::getStatus() const { return status; }

void Bus::setBusNumber(QString busNumber) { this->busNumber = busNumber; }
void Bus::setType(QString type) { this->type = type; }
void Bus::setCapacity(int capacity) { this->capacity = capacity; }
void Bus::setStatus(QString status) { this->status = status; }

QString Bus::toCSV() const {
    return busNumber + "," + type + "," + QString::number(capacity) + "," + status;
}

Bus Bus::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    return Bus(parts[0], parts[1], parts[2].toInt(), parts[3]);
}
