#include "Schedule.h"
#include <QStringList>

Schedule::Schedule() : fare(0), availableSeats(0) {}

Schedule::Schedule(QString scheduleId, QString routeId, QString busId, QString date, QString departureTime, double fare, int availableSeats)
    : scheduleId(scheduleId), routeId(routeId), busId(busId), date(date), departureTime(departureTime), fare(fare), availableSeats(availableSeats) {}

QString Schedule::getScheduleId() const { return scheduleId; }
QString Schedule::getRouteId() const { return routeId; }
QString Schedule::getBusId() const { return busId; }
QString Schedule::getDate() const { return date; }
QString Schedule::getDepartureTime() const { return departureTime; }
double Schedule::getFare() const { return fare; }
int Schedule::getAvailableSeats() const { return availableSeats; }

void Schedule::setScheduleId(QString scheduleId) { this->scheduleId = scheduleId; }
void Schedule::setRouteId(QString routeId) { this->routeId = routeId; }
void Schedule::setBusId(QString busId) { this->busId = busId; }
void Schedule::setDate(QString date) { this->date = date; }
void Schedule::setDepartureTime(QString departureTime) { this->departureTime = departureTime; }
void Schedule::setFare(double fare) { this->fare = fare; }
void Schedule::setAvailableSeats(int availableSeats) { this->availableSeats = availableSeats; }

void Schedule::decreaseSeat() { if (availableSeats > 0) availableSeats--; }
void Schedule::increaseSeat() { availableSeats++; }

QString Schedule::toCSV() const {
    return scheduleId + "," + routeId + "," + busId + "," + date + "," + departureTime + "," + QString::number(fare) + "," + QString::number(availableSeats);
}

Schedule Schedule::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    return Schedule(parts[0], parts[1], parts[2], parts[3], parts[4], parts[5].toDouble(), parts[6].toInt());
}
