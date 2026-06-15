#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <QString>

class Schedule {
private:
    QString scheduleId;
    QString routeId;
    QString busId;
    QString date;
    QString departureTime;
    double fare;
    int availableSeats;

public:
    Schedule();
    Schedule(QString scheduleId, QString routeId, QString busId, QString date, QString departureTime, double fare, int availableSeats);

    QString getScheduleId() const;
    QString getRouteId() const;
    QString getBusId() const;
    QString getDate() const;
    QString getDepartureTime() const;
    double getFare() const;
    int getAvailableSeats() const;

    void setScheduleId(QString scheduleId);
    void setRouteId(QString routeId);
    void setBusId(QString busId);
    void setDate(QString date);
    void setDepartureTime(QString departureTime);
    void setFare(double fare);
    void setAvailableSeats(int availableSeats);

    void decreaseSeat();
    void increaseSeat();

    QString toCSV() const;
    static Schedule fromCSV(const QString &line);
};

#endif
