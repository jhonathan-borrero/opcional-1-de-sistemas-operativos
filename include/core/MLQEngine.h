#ifndef MLFQENGINE_H
#define MLFQENGINE_H

#include <string>
#include <vector>
#include "core/Proceso.h"
#include "schedulers/RoundRobinScheduler.h"
#include "schedulers/SJFScheduler.h"

// Motor de planificación MLFQ que gestiona tres colas de procesos.
// La cola alta y la media usan Round Robin, y la cola baja usa SJF.
class MLQEngine {
public:
    // Crea el motor MLFQ con los quantums definidos para cada cola.
    MLQEngine();

    // Simula la ejecución de los procesos y devuelve la lista de procesos terminados.
    std::vector<Proceso*> simulate(std::vector<Proceso>& processes);

private:
    RoundRobinScheduler highRR;
    RoundRobinScheduler mediumRR;
    SJFScheduler lowSJF;
    double clock;
    size_t nextArrivalIndex;

    // Coloca en las colas los procesos que ya han llegado.
    void enqueueArrivals(std::vector<Proceso>& processes);

    // Indica si existe algún proceso listo en las colas.
    bool hasReady() const;

    // Selecciona el siguiente proceso disponible según prioridad de colas.
    Proceso* selectNextProcess();

    // Calcula el próximo momento en el que un proceso de cola superior llegue.
    double nextHigherQueueArrival(const std::vector<Proceso>& processes, int currentQueue, double endTime) const;

    // Encola un proceso según su prioridad de cola.
    void enqueueProcess(Proceso& process);

    // Reencola un proceso después de una ejecución parcial.
    void requeueProcess(Proceso* process);

    // Devuelve el quantum asociado a la cola del proceso.
    double quantumFor(const Proceso* process) const;
};

#endif // MLFQENGINE_H
