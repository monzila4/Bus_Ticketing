#ifndef BOOKING_H
#define BOOKING_H

#include <QString>

class Booking {
private:
    QString bookingRef;
    QString passengerId;
    QString scheduleId;
    QString seatNumber;
    QString bookingDate;
    QString status;

public:
    Booking();
    Booking(QString bookingRef, QString passengerId, QString scheduleId, QString seatNumber, QString bookingDate, QString status);

    QString getBookingRef() const;
    QString getPassengerId() const;
    QString getScheduleId() const;
    QString getSeatNumber() const;
    QString getBookingDate() const;
    QString getStatus() const;

    void setBookingRef(QString bookingRef);
    void setPassengerId(QString passengerId);
    void setScheduleId(QString scheduleId);
    void setSeatNumber(QString seatNumber);
    void setBookingDate(QString bookingDate);
    void setStatus(QString status);

    void cancel();
    bool isCancelled() const;

    QString toCSV() const;
    static Booking fromCSV(const QString &line);
};

#endif
