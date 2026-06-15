#include "TicketManager.h"
#include <QFile>
#include <QTextStream>
#include <QDir>

TicketManager::TicketManager() {}

TicketManager::TicketManager(QString ticketFilePath, QString ticketFolderPath)
    : ticketFilePath(ticketFilePath), ticketFolderPath(ticketFolderPath) {
    QDir dir;
    if (!dir.exists(ticketFolderPath)) dir.mkpath(ticketFolderPath);
}

void TicketManager::loadTickets() {
    tickets.clear();
    QFile file(ticketFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList p = line.split(",");
        if (p.size() < 11) continue;
        Ticket t(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10].toDouble());
        tickets.append(t);
    }
    file.close();
}

void TicketManager::saveTickets() {
    QFile file(ticketFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&file);
    for (const Ticket &t : tickets) {
        out << t.getBookingRef() << "\n";
    }
    file.close();
}

Ticket TicketManager::createTicket(const Booking &booking, const Passenger &passenger,
                                    const Schedule &schedule, const Route &route, const Bus &bus) {
    Ticket t;
    t.setBookingRef(booking.getBookingRef());
    t.setPassengerName(passenger.getName());
    t.setNationalId(passenger.getNationalId());
    t.setContact(passenger.getContact());
    t.setFromCity(route.getFromCity());
    t.setToCity(route.getToCity());
    t.setBusNumber(bus.getBusNumber());
    t.setSeatNumber(booking.getSeatNumber());
    t.setDepartureTime(schedule.getDepartureTime());
    t.setBookingDate(booking.getBookingDate());
    t.setFare(schedule.getFare());
    tickets.append(t);
    saveTickets();
    return t;
}

bool TicketManager::saveTicketFile(const Ticket &ticket) {
    return ticket.saveToFile(ticketFolderPath);
}

QString TicketManager::reprintTicket(const QString &bookingRef) const {
    for (const Ticket &t : tickets)
        if (t.getBookingRef() == bookingRef) return t.generate();
    return "";
}

QList<Ticket> TicketManager::getAllTickets() const { return tickets; }
