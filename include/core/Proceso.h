#ifndef PROCESO_H
#define PROCESO_H

#include <string>

// Estructura que representa un proceso con sus tiempos y métricas.
class Proceso {
public:
    Proceso(std::string label, double burstTime, double arrivalTime, int queueNumber, int internalPriority);

    std::string label;
    double burstTime;
    double arrivalTime;
    int initialQueue;
    int queueNumber;
    int internalPriority;
    double remainingTime;
    bool hasResponded;
    double responseTime;
    double completionTime;
    double turnaroundTime;
    double waitingTime;

    // Marca cuando el proceso recibe CPU por primera vez.
    void markResponse(double time);

    // Calcula tiempos de finalización y espera.
    void complete(double time);
};

#endif // PROCESO_H
