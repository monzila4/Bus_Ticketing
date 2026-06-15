#include "FleetManager.h"
#include <QFile>
#include <QTextStream>

FleetManager::FleetManager() {}

FleetManager::FleetManager(QString busFilePath, QString routeFilePath)
    : busFilePath(busFilePath), routeFilePath(routeFilePath) {}

void FleetManager::loadBuses() {
    buses.clear();
    QFile file(busFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) buses.append(Bus::fromCSV(line));
    }
    file.close();
}

void FleetManager::saveBuses() {
    QFile file(busFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Bus &b : buses) out << b.toCSV() << "\n";
    file.close();
}

void FleetManager::addBus(const Bus &bus) {
    buses.append(bus);
    saveBuses();
}

void FleetManager::updateBus(const QString &busNumber, const Bus &updatedBus) {
    for (int i = 0; i < buses.size(); i++) {
        if (buses[i].getBusNumber() == busNumber) {
            buses[i] = updatedBus;
            break;
        }
    }
    saveBuses();
}

void FleetManager::deleteBus(const QString &busNumber) {
    for (int i = 0; i < buses.size(); i++) {
        if (buses[i].getBusNumber() == busNumber) {
            buses.removeAt(i);
            break;
        }
    }
    saveBuses();
}

Bus FleetManager::getBus(const QString &busNumber) const {
    for (const Bus &b : buses)
        if (b.getBusNumber() == busNumber) return b;
    return Bus();
}

QList<Bus> FleetManager::getAllBuses() const { return buses; }

void FleetManager::loadRoutes() {
    routes.clear();
    QFile file(routeFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) routes.append(Route::fromCSV(line));
    }
    file.close();
}

void FleetManager::saveRoutes() {
    QFile file(routeFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Route &r : routes) out << r.toCSV() << "\n";
    file.close();
}

void FleetManager::addRoute(const Route &route) {
    routes.append(route);
    saveRoutes();
}

void FleetManager::updateRoute(const QString &routeId, const Route &updatedRoute) {
    for (int i = 0; i < routes.size(); i++) {
        if (routes[i].getRouteId() == routeId) {
            routes[i] = updatedRoute;
            break;
        }
    }
    saveRoutes();
}

void FleetManager::deleteRoute(const QString &routeId) {
    for (int i = 0; i < routes.size(); i++) {
        if (routes[i].getRouteId() == routeId) {
            routes.removeAt(i);
            break;
        }
    }
    saveRoutes();
}

Route FleetManager::getRoute(const QString &routeId) const {
    for (const Route &r : routes)
        if (r.getRouteId() == routeId) return r;
    return Route();
}

QList<Route> FleetManager::getAllRoutes() const { return routes; }
