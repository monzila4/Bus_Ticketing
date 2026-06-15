#ifndef FLEETMANAGER_H
#define FLEETMANAGER_H

#include <QList>
#include <QString>
#include "Bus.h"
#include "Route.h"

class FleetManager {
private:
    QList<Bus> buses;
    QList<Route> routes;
    QString busFilePath;
    QString routeFilePath;

public:
    FleetManager();
    FleetManager(QString busFilePath, QString routeFilePath);

    void loadBuses();
    void saveBuses();
    void addBus(const Bus &bus);
    void updateBus(const QString &busNumber, const Bus &updatedBus);
    void deleteBus(const QString &busNumber);
    Bus getBus(const QString &busNumber) const;
    QList<Bus> getAllBuses() const;

    void loadRoutes();
    void saveRoutes();
    void addRoute(const Route &route);
    void updateRoute(const QString &routeId, const Route &updatedRoute);
    void deleteRoute(const QString &routeId);
    Route getRoute(const QString &routeId) const;
    QList<Route> getAllRoutes() const;
};

#endif
