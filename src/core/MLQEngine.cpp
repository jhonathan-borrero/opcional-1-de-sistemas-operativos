#include "core/MLQEngine.h"
#include <algorithm>
#include <stdexcept>

// Inicializa el motor MLFQ con tiempos de quantum y colas de retroalimentación.
MLQEngine::MLQEngine()
    : highRR(1), mediumRR(3), lowSJF(), clock(0.0), nextArrivalIndex(0) {}

std::vector<Proceso*> MLQEngine::simulate(std::vector<Proceso>& processes) {
    std::sort(processes.begin(), processes.end(), [](const Proceso& left, const Proceso& right) {
        return left.arrivalTime < right.arrivalTime;
    });

    std::vector<Proceso*> finished;
    nextArrivalIndex = 0;
    clock = 0.0;

    while (nextArrivalIndex < processes.size() || hasReady()) {
        enqueueArrivals(processes);

        if (!hasReady()) {
            if (nextArrivalIndex < processes.size()) {
                clock = processes[nextArrivalIndex].arrivalTime;
                enqueueArrivals(processes);
            }
            continue;
        }

        Proceso* current = selectNextProcess();
        if (current == nullptr) {
            throw std::runtime_error("No se pudo seleccionar un proceso listo.");
        }

        if (!current->hasResponded) {
            current->markResponse(clock);
        }

        double slice = quantumFor(current);
        double targetTime = clock + std::min(slice, current->remainingTime);
        targetTime = std::min(targetTime, nextHigherQueueArrival(processes, current->queueNumber, targetTime));

        double elapsed = targetTime - clock;
        current->remainingTime -= elapsed;
        clock = targetTime;

        enqueueArrivals(processes);

        if (current->remainingTime <= 0.0) {
            current->complete(clock);
            finished.push_back(current);
        } else {
            bool usedFullQuantum = elapsed >= quantumFor(current);
            if (usedFullQuantum && current->queueNumber < 3) {
                current->queueNumber += 1;
            }
            requeueProcess(current);
        }
    }

    return finished;
}

void MLQEngine::enqueueArrivals(std::vector<Proceso>& processes) {
    while (nextArrivalIndex < processes.size() && processes[nextArrivalIndex].arrivalTime <= clock) {
        enqueueProcess(processes[nextArrivalIndex]);
        ++nextArrivalIndex;
    }
}

bool MLQEngine::hasReady() const {
    return !highRR.empty() || !mediumRR.empty() || !lowSJF.empty();
}

Proceso* MLQEngine::selectNextProcess() {
    if (!highRR.empty()) {
        return highRR.dequeue();
    }
    if (!mediumRR.empty()) {
        return mediumRR.dequeue();
    }
    return lowSJF.dequeue();
}

double MLQEngine::nextHigherQueueArrival(const std::vector<Proceso>& processes, int currentQueue, double endTime) const {
    double nextTime = endTime;
    for (size_t index = nextArrivalIndex; index < processes.size(); ++index) {
        const Proceso& process = processes[index];
        if (process.arrivalTime >= endTime) {
            break;
        }
        if (process.arrivalTime > clock && process.queueNumber < currentQueue) {
            nextTime = std::min(nextTime, process.arrivalTime);
        }
    }
    return nextTime;
}

void MLQEngine::enqueueProcess(Proceso& process) {
    if (process.queueNumber == 1) {
        highRR.enqueue(&process);
    } else if (process.queueNumber == 2) {
        mediumRR.enqueue(&process);
    } else {
        lowSJF.enqueue(&process);
    }
}

void MLQEngine::requeueProcess(Proceso* process) {
    if (process->queueNumber == 1) {
        highRR.requeue(process);
    } else if (process->queueNumber == 2) {
        mediumRR.requeue(process);
    } else {
        lowSJF.enqueue(process);
    }
}

double MLQEngine::quantumFor(const Proceso* process) const {
    if (process->queueNumber == 1) {
        return 1.0;
    }
    if (process->queueNumber == 2) {
        return 3.0;
    }
    return process->remainingTime;
}
