#ifndef TICKETMANAGER_H
#define TICKETMANAGER_H

#include <QList>
#include <QString>
#include "Ticket.h"
#include "Booking.h"
#include "Passenger.h"
#include "Schedule.h"
#include "Route.h"
#include "Bus.h"

class TicketManager {
private:
    QList<Ticket> tickets;
    QString ticketFilePath;
    QString ticketFolderPath;

public:
    TicketManager();
    TicketManager(QString ticketFilePath, QString ticketFolderPath);

    void loadTickets();
    void saveTickets();

    Ticket createTicket(const Booking &booking, const Passenger &passenger,
                        const Schedule &schedule, const Route &route, const Bus &bus);

    bool saveTicketFile(const Ticket &ticket);
    QString reprintTicket(const QString &bookingRef) const;
    QList<Ticket> getAllTickets() const;
};

#endif
