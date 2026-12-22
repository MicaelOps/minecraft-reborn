#include "network/codecs.h"

#include <cstring>

namespace Minecraft {

namespace Network {

// ---------------------------------------------------------------------------
// PacketDecoder
// ---------------------------------------------------------------------------

int32_t PacketDecoder::readVarInt() noexcept {
    uint32_t result = 0;
    for (size_t i = 0; i < MAX_VARINT_BYTES; ++i) {
        const uint8_t byte = readBE<uint8_t>();
        if (m_failed) return 0;

        result |= static_cast<uint32_t>(byte & 0x7F) << (7 * i);   // unsigned: no UB
        if ((byte & 0x80) == 0) {
            if (i == MAX_VARINT_BYTES - 1 && byte > 0x0F) break;   // overflows 32 bits
            return static_cast<int32_t>(result);
        }
    }
    fail();                                                        // too long or truncated
    return 0;
}

int64_t PacketDecoder::readVarLong() noexcept {
    uint64_t result = 0;
    for (size_t i = 0; i < MAX_VARLONG_BYTES; ++i) {
        const uint8_t byte = readBE<uint8_t>();
        if (m_failed) return 0;

        result |= static_cast<uint64_t>(byte & 0x7F) << (7 * i);
        if ((byte & 0x80) == 0) {
            if (i == MAX_VARLONG_BYTES - 1 && byte > 0x01) break;
            return static_cast<int64_t>(result);
        }
    }

    fail();
    return 0;
}

std::string_view PacketDecoder::readStringView(size_t maxChars) noexcept {
    
    const int32_t length = readVarInt();
    if (m_failed) return {};

    
    if (length < 0 ||
        static_cast<size_t>(length) > detail::MaxStringBytes(maxChars) ||
        static_cast<size_t>(length) > remaining()) {
        fail();
        return {};
    }

    std::string_view result(m_buffer + m_position, static_cast<size_t>(length));
    m_position += static_cast<size_t>(length);
    return result;
}

std::string PacketDecoder::readString(size_t maxChars) {
    return std::string(readStringView(maxChars));
}

std::array<uint8_t, UUID_SIZE> PacketDecoder::readUUID() noexcept {
    std::array<uint8_t, UUID_SIZE> uuid{};
    if (remaining() < UUID_SIZE) { fail(); return uuid; }
    std::memcpy(uuid.data(), m_buffer + m_position, UUID_SIZE);
    m_position += UUID_SIZE;                                       // the old readUUID never advanced
    return uuid;
}

std::span<const std::byte> PacketDecoder::readBytes(size_t count) noexcept {
    if (remaining() < count) { fail(); return {}; }
    auto* start = reinterpret_cast<const std::byte*>(m_buffer + m_position);
    m_position += count;
    return {start, count};
}

// ---------------------------------------------------------------------------
// PacketEncoder
// ---------------------------------------------------------------------------

void PacketEncoder::EncodeVarInt(int32_t number) noexcept {
    uint32_t value = static_cast<uint32_t>(number);                // unsigned: negatives terminate
    do {
        uint8_t byte = value & 0x7F;
        value >>= 7;
        if (value != 0) byte |= 0x80;
        put(byte);
    } while (value != 0);
}

void PacketEncoder::EncodeVarLong(int64_t number) noexcept {
    uint64_t value = static_cast<uint64_t>(number);
    do {
        uint8_t byte = value & 0x7F;
        value >>= 7;
        if (value != 0) byte |= 0x80;
        put(byte);
    } while (value != 0);
}

void PacketEncoder::EncodeString(std::string_view string) noexcept {

    if (string.size() > detail::MaxStringBytes(MAX_STRING_CHARS)) { fail(); return; }
    EncodeVarInt(static_cast<int32_t>(string.size()));
    EncodeBytes({reinterpret_cast<const std::byte*>(string.data()), string.size()});
}

void PacketEncoder::EncodeUUID(const std::array<uint8_t, UUID_SIZE>& uuid) noexcept {
    EncodeBytes({reinterpret_cast<const std::byte*>(uuid.data()), uuid.size()});
}

void PacketEncoder::EncodeBytes(std::span<const std::byte> bytes) noexcept {
    if (!reserveBytes(bytes.size())) return;
    if (!bytes.empty()) std::memcpy(m_buffer + m_position, bytes.data(), bytes.size());
    m_position += bytes.size();
}

bool PacketEncoder::FinishFrame() noexcept {
    if (m_failed) return false;
    if (m_framed) return true;

    uint32_t bodyLength = static_cast<uint32_t>(m_position - HEADROOM);
    char prefix[MAX_VARINT_BYTES];
    size_t n = 0;
    do {
        uint8_t byte = bodyLength & 0x7F;
        bodyLength >>= 7;
        if (bodyLength != 0) byte |= 0x80;
        prefix[n++] = static_cast<char>(byte);
    } while (bodyLength != 0);

    m_start = HEADROOM - n;
    std::memcpy(m_buffer + m_start, prefix, n);
    m_framed = true;
    return true;
}

}

}