#ifndef BUS_H
#define BUS_H

#include <QString>

class Bus {
private:
    QString busNumber;
    QString type;
    int capacity;
    QString status;

public:
    Bus();
    Bus(QString busNumber, QString type, int capacity, QString status);

    QString getBusNumber() const;
    QString getType() const;
    int getCapacity() const;
    QString getStatus() const;

    void setBusNumber(QString busNumber);
    void setType(QString type);
    void setCapacity(int capacity);
    void setStatus(QString status);

    QString toCSV() const;
    static Bus fromCSV(const QString &line);
};

#endif
