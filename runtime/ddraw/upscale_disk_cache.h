#pragma once
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <mutex>
#include <string_view>
#include <vector>

namespace sacred {
// Only used by the texture workers. A failed read or write must never invalidate a game texture.
class UpscaleDiskCache {
    using Path = std::filesystem::path;
    using Time = std::filesystem::file_time_type;
    std::mutex mutex_;
    Path dir_;
    std::map<Path, std::pair<Time, uintmax_t>> files_;
    uintmax_t bytes_ = 0;
    uintmax_t budget_;

    static uint64_t checksum(const std::vector<uint8_t>& data) {
        return std::hash<std::string_view>{}({reinterpret_cast<const char*>(data.data()), data.size()});
    }

    bool trim(uintmax_t extra) {
        while (bytes_ + extra > budget_) {
            if (files_.empty()) return false;
            auto oldest = files_.begin();
            for (auto it = files_.begin(); it != files_.end(); ++it) {
                if (it->second.first < oldest->second.first) oldest = it;
            }
            std::error_code ec;
            std::filesystem::remove(oldest->first, ec);
            if (ec) return false;
            bytes_ -= oldest->second.second;
            files_.erase(oldest);
        }
        return true;
    }

  public:
    explicit UpscaleDiskCache(const Path& root, uintmax_t budget = 2ull << 30) : budget_(budget) {
        // Bump the namespace when the upscaling algorithm changes.
        dir_ = root / "rgba-v1";
        std::filesystem::create_directories(dir_);
        for (const auto& entry : std::filesystem::directory_iterator(dir_)) {
            const auto& path = entry.path();
            if (path.extension() != ".rgba" || !std::filesystem::is_regular_file(entry.symlink_status())) continue;
            const auto size = entry.file_size();
            files_[path] = {entry.last_write_time(), size};
            bytes_ += size;
        }
        trim(0);
    }

    Path path(uint64_t hash, unsigned width, unsigned height, unsigned scale) const {
        return dir_ / (std::to_string(hash) + "-" + std::to_string(width) + "x" + std::to_string(height) + "-" +
                       std::to_string(scale) + ".rgba");
    }

    bool load(const Path& name, size_t size, std::vector<uint8_t>& data) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            auto it = files_.find(name);
            if (it == files_.end() || it->second.second != size + sizeof(uint64_t)) return false;
            it->second.first = Time::clock::now();
        }
        std::ifstream in(name, std::ios::binary);
        uint64_t expected;
        if (!in.read(reinterpret_cast<char*>(&expected), sizeof(expected))) return false;
        data.resize(size);
        if (!in.read(reinterpret_cast<char*>(data.data()), size) || checksum(data) != expected) return false;
        std::error_code ec;
        std::filesystem::last_write_time(name, Time::clock::now(), ec);
        return true;
    }

    bool save(const Path& name, const std::vector<uint8_t>& data) {
        const uint64_t sum = checksum(data);
        const auto size = data.size() + sizeof(sum);
        if (size > budget_) return false;
        std::lock_guard<std::mutex> lock(mutex_);
        const auto old = files_.find(name);
        if (old != files_.end()) {
            bytes_ -= old->second.second;
            files_.erase(old);
        }
        if (!trim(size)) return false;
        Path tmp = name;
        tmp += "." + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".tmp";
        std::ofstream out(tmp, std::ios::binary);
        if (!out) return false;
        out.write(reinterpret_cast<const char*>(&sum), sizeof(sum));
        out.write(reinterpret_cast<const char*>(data.data()), data.size());
        out.close();
        std::error_code ec;
        if (out) std::filesystem::rename(tmp, name, ec);
        if (!out || ec) {
            std::filesystem::remove(tmp, ec);
            return false;
        }
        files_[name] = {Time::clock::now(), size};
        bytes_ += size;
        return true;
    }
};
}
