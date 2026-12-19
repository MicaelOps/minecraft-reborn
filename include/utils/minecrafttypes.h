#ifndef MINECRAFT_TYPES_H
#define MINECRAFT_TYPES_H

#include <cstdint>
#include <array>
#include <functional>

namespace Minecraft {

struct Player;

using PlayerList = std::vector<Player>;
using UUID = std::array<uint8_t, 16>;

struct UUIDHash {
    std::size_t operator()(const UUID& id) const noexcept {
        const auto p = std::bit_cast<std::array<std::uint64_t, 2>>(id);
        return std::hash<std::uint64_t>{}(p[0] ^ (p[1] * 0x9E3779B97F4A7C15ULL));
    }
};

}

#endif