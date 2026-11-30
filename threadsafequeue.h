#ifndef THREADSAFEQUEUE_H
#define THREADSAFEQUEUE_H

#include <QQueue>
#include <QMutex>
#include <QString>

class ThreadSafeQueue
{
public:
    ThreadSafeQueue();

    void push(const QString& item);
    bool pop(QString& result);
    bool isEmpty();

private:
    QQueue<QString> queue;
    QMutex mutex;
};

#endif // THREADSAFEQUEUE_H
