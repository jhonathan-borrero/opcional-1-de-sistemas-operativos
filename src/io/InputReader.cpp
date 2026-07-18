#include "io/InputReader.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<std::string> InputReader::listInputFiles(const std::string& folder) const {
    std::vector<std::string> files;
    std::filesystem::path directory(folder);
    if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
        return files;
    }

    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path().filename().string());
        }
    }
    return files;
}

std::vector<Proceso> InputReader::readProcesses(const std::string& filePath) const {
    // Lee cada línea del archivo y convierte los valores separados por punto y coma en procesos.
    std::vector<Proceso> processes;
    std::ifstream input(filePath);
    if (!input.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo de entrada: " + filePath);
    }
    std::string line;
    size_t lineNumber = 0;
    while (std::getline(input, line)) {
        lineNumber += 1;
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Divide la línea por punto y coma en cinco partes.
        std::stringstream stream(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(stream, token, ';')) {
            parts.push_back(token);
        }

        if (parts.size() != 5) {
            throw std::runtime_error("Formato inválido en línea " + std::to_string(lineNumber) + " de " + filePath);
        }

        // Extrae los valores de cada campo y los convierte al tipo correcto.
        std::string label = parts[0];
        double burstTime = std::stod(parts[1]);
        double arrivalTime = std::stod(parts[2]);
        int queueNumber = std::stoi(parts[3]);
        int internalPriority = std::stoi(parts[4]);

        if (queueNumber < 1 || queueNumber > 3) {
            throw std::runtime_error("Cola inválida en línea " + std::to_string(lineNumber));
        }
        if (internalPriority < 1 || internalPriority > 5) {
            throw std::runtime_error("Prioridad interna inválida en línea " + std::to_string(lineNumber));
        }

        // Agrega el proceso valido a la lista de procesos.
        processes.emplace_back(label, burstTime, arrivalTime, queueNumber, internalPriority);
    }
    return processes;
}
