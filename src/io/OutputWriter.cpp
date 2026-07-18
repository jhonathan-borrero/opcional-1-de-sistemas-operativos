#include "io/OutputWriter.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <sstream>

static std::string formatValue(double value) {
    // Formatea valores para que se escriban sin decimales cuando son enteros.
    if (std::floor(value) == value) {
        return std::to_string(static_cast<long long>(value));
    }
    std::ostringstream buffer;
    buffer << std::fixed << std::setprecision(1) << value;
    return buffer.str();
}

void OutputWriter::writeResults(const std::string& folder, const std::string& fileName, const std::vector<Proceso*>& finishedProcesses) const {
    // Escribe los resultados de los procesos finalizados en el archivo de salida.
    std::filesystem::path directory(folder);
    if (!std::filesystem::exists(directory)) {
        std::filesystem::create_directories(directory);
    }
    std::filesystem::path outputPath = directory / fileName;
    std::ofstream output(outputPath);
    if (!output.is_open()) {
        throw std::runtime_error("No se pudo crear el archivo de salida: " + outputPath.string());
    }
    double totalWT = 0.0;
    double totalCT = 0.0;
    double totalRT = 0.0;
    double totalTAT = 0.0;
    for (const Proceso* process : finishedProcesses) {
        // Escribe la fila del proceso con cada valor formateado.
        output << process->label << ";"
               << formatValue(process->burstTime) << ";"
               << formatValue(process->arrivalTime) << ";"
               << process->initialQueue << ";"
               << process->internalPriority << ";"
               << formatValue(process->waitingTime) << ";"
               << formatValue(process->completionTime) << ";"
               << formatValue(process->responseTime) << ";"
               << formatValue(process->turnaroundTime) << "\n";

        // Acumula las métricas para calcular el promedio después.
        totalWT += process->waitingTime;
        totalCT += process->completionTime;
        totalRT += process->responseTime;
        totalTAT += process->turnaroundTime;
    }
    double count = static_cast<double>(finishedProcesses.size());
    output << "# WT=" << formatValue(totalWT / count) << "; CT=" << formatValue(totalCT / count) << "; RT=" << formatValue(totalRT / count) << "; TAT=" << formatValue(totalTAT / count) << ";\n";
}
