QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    Booking.cpp \
    BookingManager.cpp \
    Bus.cpp \
    FleetManager.cpp \
    Passenger.cpp \
    Route.cpp \
    Schedule.cpp \
    Seat.cpp \
    Ticket.cpp \
    TicketManager.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Booking.h \
    BookingManager.h \
    Bus.h \
    FleetManager.h \
    Passenger.h \
    Route.h \
    Schedule.h \
    Seat.h \
    Ticket.h \
    TicketManager.h \
    mainwindow.h

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
