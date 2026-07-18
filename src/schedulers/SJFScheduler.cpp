#include "schedulers/SJFScheduler.h"
#include <algorithm>

void SJFScheduler::enqueue(Proceso* process) {
    // Inserta el proceso y mantiene el orden por tiempo restante.
    queue.push_back(process);
    sortQueue();
}

Proceso* SJFScheduler::dequeue() {
    if (queue.empty()) {
        return nullptr;
    }
    // Toma el proceso más corto que está primero en la lista.
    Proceso* process = queue.front();
    queue.erase(queue.begin());
    return process;
}

bool SJFScheduler::empty() const {
    return queue.empty();
}

void SJFScheduler::sortQueue() {
    std::sort(queue.begin(), queue.end(), [](Proceso* a, Proceso* b) {
        if (a->remainingTime != b->remainingTime) {
            return a->remainingTime < b->remainingTime;
        }
        if (a->internalPriority != b->internalPriority) {
            return a->internalPriority > b->internalPriority;
        }
        return a->arrivalTime < b->arrivalTime;
    });
}
