#include "Ticket.h"
#include <QFile>
#include <QTextStream>

Ticket::Ticket() : fare(0) {}

Ticket::Ticket(QString bookingRef, QString passengerName, QString nationalId, QString contact,
               QString fromCity, QString toCity, QString busNumber, QString seatNumber,
               QString departureTime, QString bookingDate, double fare)
    : bookingRef(bookingRef), passengerName(passengerName), nationalId(nationalId),
      contact(contact), fromCity(fromCity), toCity(toCity), busNumber(busNumber),
      seatNumber(seatNumber), departureTime(departureTime), bookingDate(bookingDate), fare(fare) {}

QString Ticket::getBookingRef() const { return bookingRef; }

void Ticket::setBookingRef(QString bookingRef) { this->bookingRef = bookingRef; }
void Ticket::setPassengerName(QString passengerName) { this->passengerName = passengerName; }
void Ticket::setNationalId(QString nationalId) { this->nationalId = nationalId; }
void Ticket::setContact(QString contact) { this->contact = contact; }
void Ticket::setFromCity(QString fromCity) { this->fromCity = fromCity; }
void Ticket::setToCity(QString toCity) { this->toCity = toCity; }
void Ticket::setBusNumber(QString busNumber) { this->busNumber = busNumber; }
void Ticket::setSeatNumber(QString seatNumber) { this->seatNumber = seatNumber; }
void Ticket::setDepartureTime(QString departureTime) { this->departureTime = departureTime; }
void Ticket::setBookingDate(QString bookingDate) { this->bookingDate = bookingDate; }
void Ticket::setFare(double fare) { this->fare = fare; }

QString Ticket::generate() const {
    QString ticket;
    ticket += "========================================\n";
    ticket += "       JnU CodeExpress\n";
    ticket += "   Bus Ticketing Management System\n";
    ticket += "========================================\n";
    ticket += "Booking Ref : " + bookingRef + "\n";
    ticket += "Booking Date: " + bookingDate + "\n";
    ticket += "----------------------------------------\n";
    ticket += "Passenger   : " + passengerName + "\n";
    ticket += "National ID : " + nationalId + "\n";
    ticket += "Contact     : " + contact + "\n";
    ticket += "----------------------------------------\n";
    ticket += "From        : " + fromCity + "\n";
    ticket += "To          : " + toCity + "\n";
    ticket += "Bus No      : " + busNumber + "\n";
    ticket += "Seat        : " + seatNumber + "\n";
    ticket += "Departure   : " + departureTime + "\n";
    ticket += "----------------------------------------\n";
    ticket += "Fare        : BDT " + QString::number(fare) + "\n";
    ticket += "========================================\n";
    ticket += "     Have a safe journey!\n";
    ticket += "========================================\n";
    return ticket;
}

bool Ticket::saveToFile(const QString &folderPath) const {
    QString filePath = folderPath + "/" + bookingRef + ".txt";
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;
    QTextStream out(&file);
    out << generate();
    file.close();
    return true;
}
