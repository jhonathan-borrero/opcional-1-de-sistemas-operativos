#ifndef OUTPUTWRITER_H
#define OUTPUTWRITER_H

#include <string>
#include <vector>
#include "core/Proceso.h"

// Escribe los resultados de la simulación en archivos de salida.
class OutputWriter {
public:
    // Escribe los procesos finalizados y sus métricas en un archivo de salida.
    void writeResults(const std::string& folder, const std::string& fileName, const std::vector<Proceso*>& finishedProcesses) const;
};

#endif // OUTPUTWRITER_H
