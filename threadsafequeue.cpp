#include "ThreadSafeQueue.h"
#include <QMutexLocker>

ThreadSafeQueue::ThreadSafeQueue() {
    // Optional: Initialization
}

void ThreadSafeQueue::push(const QString& item) {
    QMutexLocker locker(&mutex);
    queue.enqueue(item);
}

bool ThreadSafeQueue::pop(QString& result) {
    QMutexLocker locker(&mutex);
    if (queue.isEmpty()){
        return false;
    }
    result = queue.dequeue();
    return true;
}

bool ThreadSafeQueue::isEmpty() {
    QMutexLocker locker(&mutex);
    return queue.isEmpty();
}
