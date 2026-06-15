#ifndef PASSENGER_H
#define PASSENGER_H

#include <QString>

class Passenger {
private:
    QString passengerId;
    QString name;
    QString nationalId;
    QString contact;
    QString email;

public:
    Passenger();
    Passenger(QString passengerId, QString name, QString nationalId, QString contact, QString email);

    QString getPassengerId() const;
    QString getName() const;
    QString getNationalId() const;
    QString getContact() const;
    QString getEmail() const;

    void setPassengerId(QString passengerId);
    void setName(QString name);
    void setNationalId(QString nationalId);
    void setContact(QString contact);
    void setEmail(QString email);

    QString toCSV() const;
    static Passenger fromCSV(const QString &line);
};

#endif
