#ifndef READSERIAL_H
#define READSERIAL_H

#include <QObject>
#include <qrunnable.h>
#include <iostream>
#include <windows.h>
#include <iomanip>
#include "threadsafequeue.h"

class ReadSerial : public QObject, public QRunnable {
    Q_OBJECT
public:
    explicit ReadSerial(ThreadSafeQueue& q, QObject *parent = nullptr);
    void run() override;

signals:
    void sampleRecv();
    void stop();
private:
    bool checkSum(QString& str);
    ThreadSafeQueue& threadSafeQueue;
    bool read = true;
};

#endif // READSERIAL_H
