#ifndef ROUNDROBINSCHEDULER_H
#define ROUNDROBINSCHEDULER_H

#include <queue>
#include "core/Proceso.h"

// Planificador Round Robin que avanza los procesos por tiempo fijo.
class RoundRobinScheduler {
public:
    explicit RoundRobinScheduler(int quantum);

    // Agrega un proceso al final de la cola.
    void enqueue(Proceso* process);

    // Devuelve el siguiente proceso listo para ejecutarse.
    Proceso* dequeue();

    // Comprueba si la cola está vacía.
    bool empty() const;

    // Reingresa el proceso si no terminó su quantum.
    void requeue(Proceso* process);

private:
    int quantum;
    std::queue<Proceso*> queue;
};

#endif // ROUNDROBINSCHEDULER_H
