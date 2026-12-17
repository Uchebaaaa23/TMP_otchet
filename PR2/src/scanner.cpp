
#include "scanner.hpp"
#include "search.hpp"

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <string>
#include <utility>
#include <algorithm>

Scanner::Scanner(
    std::string signature,
    unsigned int maxDepth,
    std::size_t maxEntrySize
)
    : signature_(std::move(signature)),
      maxDepth_(maxDepth),
      maxEntrySize_(maxEntrySize)
{
}

void Scanner::saveResult(
    const std::string& path,
    const std::vector<std::uint64_t>& offsets
)
{
    if (offsets.empty()) {
        return;
    }

    results_.push_back({path, offsets});

    ++stats_.infectedFiles;
    stats_.totalOccurrences += offsets.size();
}

const ScanStats& Scanner::getStats() const
{
    return stats_;
}

const std::vector<ScanResult>& Scanner::getResults() const
{
    return results_;
}

void Scanner::scanPath(const std::filesystem::path& path)
{
    if (!std::filesystem::exists(path)) {
        std::cerr << "Path not found: " << path.string() << '\n';
        ++stats_.errors;
        return;
    }

    if (std::filesystem::is_directory(path)) {
        scanDirectory(path);
        return;
    }

    if (!std::filesystem::is_regular_file(path)) {
        std::cerr << "Unsupported path: " << path.string() << '\n';
        ++stats_.errors;
        return;
    }

    std::ifstream file(path, std::ios::binary);

    if (!file) {
        std::cerr << "Cannot open file: " << path.string() << '\n';
        ++stats_.errors;
        return;
    }

    unsigned char header[4] = {};
    file.read(reinterpret_cast<char*>(header), 4);
    std::streamsize bytesRead = file.gcount();
    file.close();

    const bool isZip =
        bytesRead >= 4 &&
        header[0] == 'P' &&
        header[1] == 'K' &&
        (
            (header[2] == 0x03 && header[3] == 0x04) ||
            (header[2] == 0x05 && header[3] == 0x06) ||
            (header[2] == 0x07 && header[3] == 0x08)
        );

    if (isZip) {
        scanZipFile(path);
    } else {
        scanFile(path);
    }
}

void Scanner::scanFile(const std::filesystem::path& path)
{
    try {
        auto offsets = findInFile(path, signature_);

        ++stats_.checkedFiles;
        saveResult(path.string(), offsets);
    }
    catch (const std::exception& e) {
        std::cerr << "Error reading file "
                  << path.string() << ": "
                  << e.what() << '\n';

        ++stats_.errors;
    }
}

void Scanner::scanDirectory(const std::filesystem::path& path)
{
    std::error_code ec;

    std::filesystem::recursive_directory_iterator it(
        path,
        std::filesystem::directory_options::skip_permission_denied,
        ec
    );

    std::filesystem::recursive_directory_iterator end;

    if (ec) {
        std::cerr << "Cannot open directory: "
                  << path.string() << '\n';
        ++stats_.errors;
        return;
    }

    while (it != end) {
        const auto currentPath = it->path();

        std::error_code typeError;

        if (it->is_regular_file(typeError)) {
            if (typeError) {
                std::cerr << "Cannot access: "
                          << currentPath.string() << '\n';
                ++stats_.errors;
            } else {
                scanPath(currentPath);
            }
        }

        it.increment(ec);

        if (ec) {
            std::cerr << "Directory iteration error: "
                      << ec.message() << '\n';
            ++stats_.errors;
            ec.clear();
        }
    }
}

void Scanner::scanZipFile(
    const std::filesystem::path& archivePath,
    unsigned int depth
)
{
    mz_zip_archive zip{};

    if (!mz_zip_reader_init_file(
        &zip,
        archivePath.string().c_str(),
        0
    )) {
        std::cerr << "Cannot open ZIP archive: "
                  << archivePath.string() << '\n';
        ++stats_.errors;
        return;
    }

    processZip(zip, archivePath.string(), depth);

    mz_zip_reader_end(&zip);
}

void Scanner::scanZipMemory(
    const void* data,
    std::size_t size,
    const std::string& archiveName,
    unsigned int depth
)
{
    mz_zip_archive zip{};

    if (!mz_zip_reader_init_mem(&zip, data, size, 0)) {
        std::cerr << "Cannot open nested archive: "
                  << archiveName << '\n';
        ++stats_.errors;
        return;
    }

    processZip(zip, archiveName, depth);

    mz_zip_reader_end(&zip);
}

void Scanner::processZip(
    mz_zip_archive& zip,
    const std::string& archiveName,
    unsigned int depth
)
{
    mz_uint count = mz_zip_reader_get_num_files(&zip);

    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat stat{};

        if (!mz_zip_reader_file_stat(&zip, i, &stat)) {
            std::cerr << "Cannot read archive entry: "
                      << archiveName << '\n';
            ++stats_.errors;
            continue;
        }

        if (stat.m_is_directory) {
            continue;
        }

        std::string entryName = stat.m_filename;
        std::string fullName = archiveName + "!" + entryName;

        if (stat.m_uncomp_size > maxEntrySize_) {
            std::cerr << "Entry is too large: "
                      << fullName << '\n';
            ++stats_.errors;
            continue;
        }

        std::size_t extractedSize = 0;

        void* extracted = mz_zip_reader_extract_to_heap(
            &zip,
            i,
            &extractedSize,
            0
        );

        if (!extracted && extractedSize != 0) {
            std::cerr << "Cannot extract: "
                      << fullName << '\n';
            ++stats_.errors;
            continue;
        }

        Bytes data;

        if (extractedSize > 0) {
            const auto* begin =
                static_cast<const unsigned char*>(extracted);

            data.assign(begin, begin + extractedSize);
        }

        if (extracted) {
            mz_free(extracted);
        }

        const bool isNestedZip =
            data.size() >= 4 &&
            data[0] == 'P' &&
            data[1] == 'K' &&
            (
                (data[2] == 0x03 && data[3] == 0x04) ||
                (data[2] == 0x05 && data[3] == 0x06) ||
                (data[2] == 0x07 && data[3] == 0x08)
            );

        if (isNestedZip) {
            if (depth < maxDepth_) {
                scanZipMemory(
                    data.data(),
                    data.size(),
                    fullName,
                    depth + 1
                );
            }

            continue;
        }

        ++stats_.checkedFiles;

        auto offsets = findAll(data, signature_);
        saveResult(fullName, offsets);
    }
}
