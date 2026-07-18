#include "schedulers/RoundRobinScheduler.h"

// Crea un planificador Round Robin con el quantum especificado.
RoundRobinScheduler::RoundRobinScheduler(int quantum) : quantum(quantum) {}

void RoundRobinScheduler::enqueue(Proceso* process) {
    // Insertar el proceso al final de la cola de Round Robin.
    queue.push(process);
}

Proceso* RoundRobinScheduler::dequeue() {
    if (queue.empty()) {
        return nullptr;
    }
    // Toma el proceso que lleva esperando más tiempo.
    Proceso* process = queue.front();
    queue.pop();
    return process;
}

bool RoundRobinScheduler::empty() const {
    // Indica si la cola contiene procesos o está vacía.
    return queue.empty();
}

// Reingresa el proceso al final de la cola para continuar su ejecución luego.
void RoundRobinScheduler::requeue(Proceso* process) {
    enqueue(process);
}
