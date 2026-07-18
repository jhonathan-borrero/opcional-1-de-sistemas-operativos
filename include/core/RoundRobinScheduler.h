#ifndef ROUNDROBINSCHEDULER_H
#define ROUNDROBINSCHEDULER_H

#include <queue>
#include "core/Proceso.h"

class RoundRobinScheduler {
public:
    explicit RoundRobinScheduler(int quantum);

    void enqueue(Proceso* process);
    Proceso* dequeue();
    bool empty() const;
    void requeue(Proceso* process);

private:
    int quantum;
    std::queue<Proceso*> queue;
};

#endif // ROUNDROBINSCHEDULER_H
