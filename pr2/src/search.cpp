
#include "search.hpp"

#include <algorithm>
#include <functional>
#include <fstream>
#include <stdexcept>

std::vector<std::uint64_t> findAll(
    const Bytes& data,
    const std::string& sig
)
{
    std::vector<std::uint64_t> result;

    if (sig.empty() || data.size() < sig.size()) {
        return result;
    }

    std::boyer_moore_horspool_searcher searcher(
        sig.begin(),
        sig.end()
    );

    auto it = data.begin();

    while (it != data.end()) {
        auto found = std::search(it, data.end(), searcher);

        if (found == data.end()) {
            break;
        }

        result.push_back(
            static_cast<std::uint64_t>(found - data.begin())
        );

        it = found + 1;
    }

    return result;
}

std::vector<std::uint64_t> findInFile(
    const std::filesystem::path& file,
    const std::string& sig,
    std::size_t blockSize
)
{
    if (blockSize == 0) {
        throw std::invalid_argument(
            "Block size must be greater than zero"
        );
    }

    std::ifstream in(file, std::ios::binary);

    if (!in) {
        throw std::runtime_error("Cannot open file");
    }

    std::vector<std::uint64_t> result;

    if (sig.empty()) {
        return result;
    }

    Bytes buf;
    Bytes chunk(blockSize);

    std::uint64_t bufStart = 0;

    while (true) {
        in.read(
            reinterpret_cast<char*>(chunk.data()),
            static_cast<std::streamsize>(blockSize)
        );

        std::size_t bytesRead =
            static_cast<std::size_t>(in.gcount());

        if (bytesRead == 0) {
            break;
        }

        std::uint64_t oldEnd = bufStart + buf.size();

        buf.insert(
            buf.end(),
            chunk.begin(),
            chunk.begin() + bytesRead
        );

        std::uint64_t searchFrom =
            oldEnd >= sig.size() - 1
                ? oldEnd - (sig.size() - 1)
                : 0;

        auto offsets = findAll(buf, sig);

        for (std::uint64_t offset : offsets) {
            std::uint64_t absoluteOffset = bufStart + offset;

            if (absoluteOffset >= searchFrom) {
                result.push_back(absoluteOffset);
            }
        }

        if (buf.size() > sig.size() - 1) {
            std::size_t removeCount =
                buf.size() - (sig.size() - 1);

            buf.erase(
                buf.begin(),
                buf.begin() + removeCount
            );

            bufStart += removeCount;
        }
    }

    return result;
}
