/*! @file statistics_storage.cpp
Чтение и сохранение общей статистики игроков. */

#include "server/statistics_storage.hpp"

#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unistd.h>


namespace rps {

bool validPlayerName(std::string_view player) {
    if (player.empty() || player.size() > 64 || player.front() == ' ' || player.back() == ' ') {
        return false;
    }
    for (unsigned char symbol : player) {
        if (symbol < 32 || symbol == 127) {
            return false;
        }
    }
    return true;
}

namespace {

bool readCount(std::istringstream& record, std::uint64_t& count) {
    std::string field;
    if (!std::getline(record, field, '\t')) {
        return false;
    }
    const char* end = field.data() + field.size();
    const auto parsed = std::from_chars(field.data(), end, count);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

} // namespace

StatisticsStorage::StatisticsStorage(const std::string& path) : _path(path) {
    std::ifstream input(_path);
    if (!input) {
        if (std::filesystem::exists(_path)) {
            throw std::runtime_error("Cannot open statistics file: " + _path);
        }
        return;
    }

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream record(line);
        Score score;
        std::string player;
        if (!readCount(record, score.wins) || !readCount(record, score.losses) ||
            !readCount(record, score.draws) || !std::getline(record, player) ||
            !validPlayerName(player) || !_players.emplace(player, score).second) {
            throw std::runtime_error("Invalid record in statistics file: " + _path);
        }
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Cannot read statistics file: " + _path);
    }
}

Score StatisticsStorage::get(const std::string& player) const {
    const auto found = _players.find(player);
    if (found == _players.end()) {
        return Score{};
    }
    return found->second;
}

void StatisticsStorage::record(const std::string& player, Outcome outcome) {
    if (!validPlayerName(player)) {
        throw std::invalid_argument("Invalid player name");
    }
    Score updated = get(player);
    updated.record(outcome);
    const auto entry = _players.try_emplace(player);
    const Score previous = entry.first->second;
    entry.first->second = updated;
    try {
        save();
    } catch (...) {
        if (entry.second) {
            _players.erase(entry.first);
        } else {
            entry.first->second = previous;
        }
        throw;
    }
}

void StatisticsStorage::save() const {
    // Временный файл находится в том же каталоге, чтобы заменить исходный через rename.
    std::string temporary = _path + ".XXXXXX";
    const int descriptor = mkstemp(temporary.data());
    if (descriptor == -1) {
        throw std::runtime_error("Cannot create temporary statistics file: " + _path);
    }
    std::FILE* output = fdopen(descriptor, "w");
    if (output == nullptr) {
        close(descriptor);
        std::remove(temporary.c_str());
        throw std::runtime_error("Cannot open temporary statistics file: " + _path);
    }

    bool written = true;
    for (const auto& entry : _players) {
        const Score& score = entry.second;
        if (std::fprintf(output, "%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%s\n",
                score.wins, score.losses, score.draws, entry.first.c_str()) < 0) {
            written = false;
            break;
        }
    }
    const int closeResult = std::fclose(output);
    if (!written || closeResult != 0 || std::rename(temporary.c_str(), _path.c_str()) != 0) {
        std::remove(temporary.c_str());
        throw std::runtime_error("Cannot save statistics file: " + _path);
    }
}

} // namespace rps
