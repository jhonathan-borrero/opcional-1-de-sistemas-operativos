#ifndef SJFSCHEDULER_H
#define SJFSCHEDULER_H

#include <vector>
#include "core/Proceso.h"

// Planificador SJF que siempre selecciona el proceso con menor tiempo restante.
class SJFScheduler {
public:
    // Añade el proceso y mantiene la cola ordenada por tiempo restante.
    void enqueue(Proceso* process);

    // Extrae el proceso más corto de la cola.
    Proceso* dequeue();

    // Comprueba si no quedan procesos en la cola.
    bool empty() const;

private:
    std::vector<Proceso*> queue;
    void sortQueue();
};

#endif // SJFSCHEDULER_H
