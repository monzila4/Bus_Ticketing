#ifndef ROUTE_H
#define ROUTE_H

#include <QString>

class Route {
private:
    QString routeId;
    QString fromCity;
    QString toCity;
    double distance;

public:
    Route();
    Route(QString routeId, QString fromCity, QString toCity, double distance);

    QString getRouteId() const;
    QString getFromCity() const;
    QString getToCity() const;
    double getDistance() const;

    void setRouteId(QString routeId);
    void setFromCity(QString fromCity);
    void setToCity(QString toCity);
    void setDistance(double distance);

    QString toCSV() const;
    static Route fromCSV(const QString &line);
};

#endif
