#ifndef BOOKINGMANAGER_H
#define BOOKINGMANAGER_H

#include <QList>
#include <QString>
#include "Booking.h"
#include "Seat.h"
#include "Schedule.h"

class BookingManager {
private:
    QList<Booking> bookings;
    QList<Seat> seats;
    QString bookingFilePath;
    QString seatFilePath;

public:
    BookingManager();
    BookingManager(QString bookingFilePath, QString seatFilePath);

    void loadBookings();
    void saveBookings();
    void addBooking(const Booking &booking);
    void cancelBooking(const QString &bookingRef, Schedule &schedule);
    Booking getBooking(const QString &bookingRef) const;
    QList<Booking> getAllBookings() const;
    QList<Booking> getBookingsByPassenger(const QString &passengerId) const;

    void loadSeats();
    void saveSeats();
    void generateSeats(const QString &scheduleId, int capacity);
    bool isSeatAvailable(const QString &scheduleId, const QString &seatNumber) const;
    void reserveSeat(const QString &scheduleId, const QString &seatNumber);
    void releaseSeat(const QString &scheduleId, const QString &seatNumber);
    QList<Seat> getSeatsBySchedule(const QString &scheduleId) const;

    QString generateBookingRef() const;
};

#endif
