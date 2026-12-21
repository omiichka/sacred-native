#pragma once
#include <array>
#include <string>

namespace sacred {
// SDL keyboard events only. Controller events are delivered directly by WindowHost::deliver_pad.
class SlotHotkeys {
public:
    // Keep the mapping chosen at key-down for repeats and release, even if a menu opens meanwhile.
    int key(int vk, bool down, bool world) {
        pending_ = 0;
        if (vk < '0' || vk > '9') {
            return vk;
        }

        int& held = keys_[vk - '0'];
        if (!down) {
            const int release = held ? held : vk;
            held = 0;
            return release;
        }

        if (!held) {
            held = world ? '0' + (vk - '0' + 5) % 10 : vk;
        }
        if (held != vk && world) {
            pending_ = vk;
        }
        return held;
    }

    // Sacred also consumes WM_CHAR. Only translate a matching single character from the same press.
    void text(std::string& value, bool world) {
        if (world && pending_ && value.size() == 1 && value[0] == pending_) {
            value[0] = char(keys_[pending_ - '0']);
        }
        pending_ = 0;
    }

    void reset() {
        keys_.fill(0);
        pending_ = 0;
    }

private:
    std::array<int, 10> keys_{};
    int pending_ = 0;
};
}
