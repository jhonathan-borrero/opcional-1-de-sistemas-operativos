#include "core/Proceso.h"

// Crea el proceso con sus tiempos y métricas iniciales.
Proceso::Proceso(std::string label, double burstTime, double arrivalTime, int queueNumber, int internalPriority)
    : label(std::move(label)), burstTime(burstTime), arrivalTime(arrivalTime), initialQueue(queueNumber), queueNumber(queueNumber), internalPriority(internalPriority), remainingTime(burstTime), hasResponded(false), responseTime(0.0), completionTime(0.0), turnaroundTime(0.0), waitingTime(0.0) {}

void Proceso::markResponse(double time) {
    if (!hasResponded) {
        hasResponded = true;
        responseTime = time - arrivalTime;
    }
}

void Proceso::complete(double time) {
    completionTime = time;
    turnaroundTime = completionTime - arrivalTime;
    waitingTime = turnaroundTime - burstTime;
}
