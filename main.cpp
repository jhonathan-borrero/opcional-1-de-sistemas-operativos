#include <cmath>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include "include/io/InputReader.h"
#include "include/io/OutputWriter.h"
#include "include/core/MLQEngine.h"

static std::string formatValue(double value) {
    if (std::floor(value) == value) {
        return std::to_string(static_cast<long long>(value));
    }
    std::ostringstream buffer;
    buffer << std::fixed << std::setprecision(1) << value;
    return buffer.str();
}

static void printProcessesInput(const std::vector<Proceso>& processes) {
    std::cout << "Entrada:\n";
    std::cout << "Etiqueta; BT; AT; Q; Pr\n";
    for (const auto& process : processes) {
        std::cout << process.label << ";"
                  << formatValue(process.burstTime) << ";"
                  << formatValue(process.arrivalTime) << ";"
                  << process.initialQueue << ";"
                  << process.internalPriority << "\n";
    }
}

static void printProcessesResult(const std::vector<Proceso*>& finishedProcesses) {
    std::cout << "Resultados:\n";
    std::cout << "Etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";
    double totalWT = 0.0;
    double totalCT = 0.0;
    double totalRT = 0.0;
    double totalTAT = 0.0;
    for (const Proceso* process : finishedProcesses) {
        std::cout << process->label << ";"
                  << formatValue(process->burstTime) << ";"
                  << formatValue(process->arrivalTime) << ";"
                  << process->initialQueue << ";"
                  << process->internalPriority << ";"
                  << formatValue(process->waitingTime) << ";"
                  << formatValue(process->completionTime) << ";"
                  << formatValue(process->responseTime) << ";"
                  << formatValue(process->turnaroundTime) << "\n";
        totalWT += process->waitingTime;
        totalCT += process->completionTime;
        totalRT += process->responseTime;
        totalTAT += process->turnaroundTime;
    }
    double count = static_cast<double>(finishedProcesses.size());
    std::cout << "# WT=" << formatValue(totalWT / count)
              << "; CT=" << formatValue(totalCT / count)
              << "; RT=" << formatValue(totalRT / count)
              << "; TAT=" << formatValue(totalTAT / count) << ";\n";
}

// Programa principal que recorre los archivos de entrada,
// ejecuta la simulación MLFQ y guarda los resultados.
// Si se pasa un argumento, ese argumento puede ser un archivo .txt o una carpeta.
// Ejemplo de uso:
//   opcional1.exe input/mlq001.txt
// o
//   opcional1.exe input
int main(int argc, char* argv[]) {
    const std::string inputFolder = "input";
    const std::string outputFolder = "output";
    InputReader reader;
    OutputWriter writer;
    MLQEngine engine;

    std::filesystem::path inputPath;
    if (argc > 1) {
        inputPath = argv[1];
    } else {
        std::filesystem::path cwd = std::filesystem::current_path();
        inputPath = cwd / inputFolder;
    }

    if (std::filesystem::exists(inputPath) && std::filesystem::is_regular_file(inputPath)) {
        std::string fileName = inputPath.filename().string();
        std::string inputFile = inputPath.string();
        try {
            auto processes = reader.readProcesses(inputFile);
            std::cout << "\n=== Archivo: " << fileName << " ===\n";
            printProcessesInput(processes);
            auto finished = engine.simulate(processes);
            printProcessesResult(finished);
            writer.writeResults(outputFolder, fileName, finished);
        } catch (const std::exception& ex) {
            std::cerr << "Error en archivo " << fileName << ": " << ex.what() << std::endl;
        }
    } else if (std::filesystem::exists(inputPath) && std::filesystem::is_directory(inputPath)) {
        auto files = reader.listInputFiles(inputPath.string());
        for (const auto& fileName : files) {
            std::string inputFile = (inputPath / fileName).string();
            try {
                auto processes = reader.readProcesses(inputFile);
                std::cout << "\n=== Archivo: " << fileName << " ===\n";
                printProcessesInput(processes);
                auto finished = engine.simulate(processes);
                printProcessesResult(finished);
                writer.writeResults(outputFolder, fileName, finished);
            } catch (const std::exception& ex) {
                std::cerr << "Error en archivo " << fileName << ": " << ex.what() << std::endl;
            }
        }
    } else {
        std::cerr << "No se encontró la carpeta o el archivo de entrada: " << inputPath.string() << std::endl;
        return 1;
    }

    return 0;
}

