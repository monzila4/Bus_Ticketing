#ifndef SEAT_H
#define SEAT_H

#include <QString>

class Seat {
private:
    QString seatNumber;
    QString status;
    QString scheduleId;

public:
    Seat();
    Seat(QString seatNumber, QString status, QString scheduleId);

    QString getSeatNumber() const;
    QString getStatus() const;
    QString getScheduleId() const;

    void setSeatNumber(QString seatNumber);
    void setStatus(QString status);
    void setScheduleId(QString scheduleId);

    bool isAvailable() const;

    QString toCSV() const;
    static Seat fromCSV(const QString &line);
};

#endif
