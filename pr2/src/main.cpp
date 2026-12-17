
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <stdexcept>

#include "scanner.hpp"

void printHelp()
{
    std::cout
        << "Usage: sigscan <path> [--sig STRING] "
        << "[--depth N] [--report FILE]\n\n"
        << "Options:\n"
        << "  --sig STRING   Signature to search (default: TMP{VIRUS})\n"
        << "  --depth N      Maximum nested archive depth (default: 3)\n"
        << "  --report FILE  Save results to CSV file\n"
        << "  -h, --help     Show this help\n";
}

int main(int argc, char* argv[])
{
    if (argc == 1) {
        printHelp();
        return 2;
    }

    std::filesystem::path scanPath;
    std::string signature = "TMP{VIRUS}";
    unsigned int maxDepth = 3;
    std::string reportFile;

    bool pathProvided = false;

    try {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];

            if (arg == "-h" || arg == "--help") {
                printHelp();
                return 0;
            }
            else if (arg == "--sig") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("Missing signature");
                }
                signature = argv[++i];
            }
            else if (arg == "--depth") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("Missing depth");
                }

                int depth = std::stoi(argv[++i]);

                if (depth < 0) {
                    throw std::invalid_argument("Depth cannot be negative");
                }

                maxDepth = static_cast<unsigned int>(depth);
            }
            else if (arg == "--report") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("Missing report filename");
                }
                reportFile = argv[++i];
            }
            else if (!pathProvided) {
                scanPath = arg;
                pathProvided = true;
            }
            else {
                throw std::invalid_argument("Unknown argument: " + arg);
            }
        }

        if (!pathProvided) {
            throw std::invalid_argument("Path is required");
        }

        if (!std::filesystem::exists(scanPath)) {
            std::cerr << "Path not found: "
                      << scanPath.string() << '\n';
            return 2;
        }

        Scanner scanner(signature, maxDepth);

        auto start = std::chrono::steady_clock::now();

        scanner.scanPath(scanPath);

        auto finish = std::chrono::steady_clock::now();

        auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                finish - start
            ).count();

        const ScanStats& stats = scanner.getStats();

        for (const ScanResult& result : scanner.getResults()) {
            std::cout << "Infected: " << result.path << '\n';
            std::cout << "Offsets:";

            for (std::uint64_t offset : result.offsets) {
                std::cout << " 0x" << std::hex << offset << std::dec;
            }

            std::cout << '\n';
        }

        std::cout << "\nStatistics:\n";
        std::cout << "Checked files: " << stats.checkedFiles << '\n';
        std::cout << "Infected files: " << stats.infectedFiles << '\n';
        std::cout << "Total occurrences: " << stats.totalOccurrences << '\n';
        std::cout << "Errors: " << stats.errors << '\n';
        std::cout << "Scan time: " << elapsed << " ms\n";

        if (!reportFile.empty()) {
            std::ofstream report(reportFile);

            if (!report) {
                std::cerr << "Cannot create report: "
                          << reportFile << '\n';
                return 2;
            }

            report << "path;offsets\n";

            for (const ScanResult& result : scanner.getResults()) {
                report << '"' << result.path << '"' << ';' << '"';

                for (std::size_t i = 0; i < result.offsets.size(); ++i) {
                    if (i > 0) {
                        report << ' ';
                    }

                    report << "0x" << std::hex
                           << result.offsets[i] << std::dec;
                }

                report << '"' << '\n';
            }
        }

        if (stats.infectedFiles > 0) {
            return 1;
        }

        if (stats.errors > 0) {
            return 2;
        }

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        printHelp();
        return 2;
    }
}
