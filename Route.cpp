#include "Route.h"
#include <QStringList>

Route::Route() : distance(0) {}

Route::Route(QString routeId, QString fromCity, QString toCity, double distance)
    : routeId(routeId), fromCity(fromCity), toCity(toCity), distance(distance) {}

QString Route::getRouteId() const { return routeId; }
QString Route::getFromCity() const { return fromCity; }
QString Route::getToCity() const { return toCity; }
double Route::getDistance() const { return distance; }

void Route::setRouteId(QString routeId) { this->routeId = routeId; }
void Route::setFromCity(QString fromCity) { this->fromCity = fromCity; }
void Route::setToCity(QString toCity) { this->toCity = toCity; }
void Route::setDistance(double distance) { this->distance = distance; }

QString Route::toCSV() const {
    return routeId + "," + fromCity + "," + toCity + "," + QString::number(distance);
}

Route Route::fromCSV(const QString &line) {
    QStringList parts = line.split(",");
    if (parts.size() < 4) return Route();
    return Route(parts[0].trimmed(), parts[1].trimmed(), parts[2].trimmed(), parts[3].trimmed().toDouble());
}
