#ifndef TICKET_H
#define TICKET_H

#include <QString>

class Ticket {
private:
    QString bookingRef;
    QString passengerName;
    QString nationalId;
    QString contact;
    QString fromCity;
    QString toCity;
    QString busNumber;
    QString seatNumber;
    QString departureTime;
    QString bookingDate;
    double fare;

public:
    Ticket();
    Ticket(QString bookingRef, QString passengerName, QString nationalId, QString contact,
           QString fromCity, QString toCity, QString busNumber, QString seatNumber,
           QString departureTime, QString bookingDate, double fare);

    QString getBookingRef() const;

    void setBookingRef(QString bookingRef);
    void setPassengerName(QString passengerName);
    void setNationalId(QString nationalId);
    void setContact(QString contact);
    void setFromCity(QString fromCity);
    void setToCity(QString toCity);
    void setBusNumber(QString busNumber);
    void setSeatNumber(QString seatNumber);
    void setDepartureTime(QString departureTime);
    void setBookingDate(QString bookingDate);
    void setFare(double fare);

    QString generate() const;
    bool saveToFile(const QString &folderPath) const;
};

#endif
