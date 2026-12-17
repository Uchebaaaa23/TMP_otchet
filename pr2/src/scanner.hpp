
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>
#include <miniz.h>

struct ScanResult {
    std::string path;
    std::vector<std::uint64_t> offsets;
};

struct ScanStats {
    std::size_t checkedFiles = 0;
    std::size_t infectedFiles = 0;
    std::size_t totalOccurrences = 0;
    std::size_t errors = 0;
};

class Scanner {
public:
    explicit Scanner(
        std::string signature,
        unsigned int maxDepth = 3,
        std::size_t maxEntrySize = 256ULL * 1024 * 1024
    );

    void scanPath(const std::filesystem::path& path);

    const ScanStats& getStats() const;
    const std::vector<ScanResult>& getResults() const;

private:
    std::string signature_;
    unsigned int maxDepth_;
    std::size_t maxEntrySize_;

    ScanStats stats_;
    std::vector<ScanResult> results_;

    void scanFile(const std::filesystem::path& path);
    void scanDirectory(const std::filesystem::path& path);

    void scanZipFile(
        const std::filesystem::path& archivePath,
        unsigned int depth = 1
    );

    void scanZipMemory(
        const void* data,
        std::size_t size,
        const std::string& archiveName,
        unsigned int depth
    );

    void processZip(
        mz_zip_archive& zip,
        const std::string& archiveName,
        unsigned int depth
    );

    void saveResult(
        const std::string& path,
        const std::vector<std::uint64_t>& offsets
    );
};
