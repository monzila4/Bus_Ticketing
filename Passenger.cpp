#include "Passenger.h"
#include <QStringList>

Passenger::Passenger() {}

Passenger::Passenger(QString passengerId, QString name, QString nationalId, QString contact, QString email)
    : passengerId(passengerId), name(name), nationalId(nationalId), contact(contact), email(email) {}

QString Passenger::getPassengerId() const { return passengerId; }
QString Passenger::getName() const { return name; }
QString Passenger::getNationalId() const { return nationalId; }
QString Passenger::getContact() const { return contact; }
QString Passenger::getEmail() const { return email; }

void Passenger::setPassengerId(QString passengerId) { this->passengerId = passengerId; }
void Passenger::setName(QString name) { this->name = name; }
void Passenger::setNationalId(QString nationalId) { this->nationalId = nationalId; }
void Passenger::setContact(QString contact) { this->contact = contact; }
void Passenger::setEmail(QString email) { this->email = email; }

QString Passenger::toCSV() const {
    return passengerId + "," + name + "," + nationalId + "," + contact + "," + email;
}

Passenger Passenger::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    return Passenger(parts[0], parts[1], parts[2], parts[3], parts[4]);
}
