#ifndef CODECS_H
#define CODECS_H

#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace Minecraft {

namespace Network {

inline constexpr size_t MAX_VARINT_BYTES  = 5;
inline constexpr size_t MAX_VARLONG_BYTES = 10;
inline constexpr size_t MAX_STRING_CHARS  = 32767;   // protocol limit for most strings
inline constexpr size_t UUID_SIZE         = 16;

namespace detail {
    // A UTF-8 string of N characters takes at most 3N+3 bytes on the wire.
    constexpr size_t MaxStringBytes(size_t maxChars) { return maxChars * 3 + 3; }
}

// ---------------------------------------------------------------------------
// PacketDecoder: reads from a buffer it does NOT own. Never reads out of
// bounds. The first failure sets a sticky flag, every later read returns 0,
// and the caller checks ok() once after decoding.
//
// The fixed-width readers and state accessors are inline (they are tiny and
// sit on the hot path). The loops, strings and raw reads are in datavars.cpp.
// ---------------------------------------------------------------------------
struct PacketDecoder {

public:

    PacketDecoder(const char* buf, size_t length) noexcept
        : m_buffer(buf), m_length(length), m_position(0), m_failed(false) {}

    explicit PacketDecoder(std::span<const std::byte> data) noexcept
        : PacketDecoder(reinterpret_cast<const char*>(data.data()), data.size()) {}

    // ---- variable length ----

    int32_t readVarInt() noexcept;
    int64_t readVarLong() noexcept;

    // ---- fixed width, big endian ----

    uint8_t  readUByte()  noexcept { return readBE<uint8_t>(); }
    int8_t   readByte()   noexcept { return static_cast<int8_t>(readBE<uint8_t>()); }
    bool     readBool()   noexcept { return readBE<uint8_t>() != 0; }
    uint16_t readUShort() noexcept { return readBE<uint16_t>(); }
    int16_t  readShort()  noexcept { return static_cast<int16_t>(readBE<uint16_t>()); }
    int32_t  readInt()    noexcept { return static_cast<int32_t>(readBE<uint32_t>()); }
    int64_t  readLong()   noexcept { return static_cast<int64_t>(readBE<uint64_t>()); }
    float    readFloat()  noexcept { return std::bit_cast<float>(readBE<uint32_t>()); }
    double   readDouble() noexcept { return std::bit_cast<double>(readBE<uint64_t>()); }

    // ---- strings ----

    // Zero-copy: the view points into the receive buffer and is only valid
    // while that buffer is. Copy it if you need it after Handle() returns.
    std::string_view readStringView(size_t maxChars = MAX_STRING_CHARS) noexcept;

    // Owning version, for when the value must outlive the buffer.
    std::string readString(size_t maxChars = MAX_STRING_CHARS);

    // ---- raw ----

    std::array<uint8_t, UUID_SIZE> readUUID() noexcept;
    std::span<const std::byte> readBytes(size_t count) noexcept;

    // ---- state ----

    bool   ok()        const noexcept { return !m_failed; }
    size_t remaining() const noexcept { return m_length - m_position; }
    size_t position()  const noexcept { return m_position; }

private:
    void fail() noexcept { m_failed = true; }

    template <std::unsigned_integral T>
    T readBE() noexcept {
        if (m_failed || remaining() < sizeof(T)) { fail(); return 0; }
        T value = 0;
        for (size_t i = 0; i < sizeof(T); ++i)
            value = static_cast<T>((value << 8) | static_cast<uint8_t>(m_buffer[m_position + i]));
        m_position += sizeof(T);
        return value;
    }

    const char* m_buffer;               //! Buffer (not owned)
    size_t m_length;                    //! Length of the buffer.
    size_t m_position;                  //! Current buffer position.
    bool   m_failed;                    //! Sticky error flag.
};


// ---------------------------------------------------------------------------
// PacketEncoder: writes into a caller-supplied buffer (e.g. a pooled
// connection buffer). It never allocates and never writes out of bounds;
// running out of space sets a sticky flag, checked via ok().
//
// The first MAX_VARINT_BYTES of the buffer are reserved as headroom for the
// length prefix. Encode the body, then call FinishFrame(), which writes the
// length VarInt just in front of the body. This replaces the old
// writeVarIntAtTheFront memmove. After FinishFrame, GetData()/GetSize()
// cover the complete frame (length + body), ready to send.
// ---------------------------------------------------------------------------
struct PacketEncoder {

public:

    static constexpr size_t HEADROOM = MAX_VARINT_BYTES;

    PacketEncoder(char* buffer, size_t size) noexcept
        : m_buffer(buffer), m_length(size), m_start(HEADROOM), m_position(HEADROOM),
          m_failed(false), m_framed(false)
    {
        if (size < HEADROOM) { m_failed = true; m_start = m_position = size; }
    }

    // ---- variable length ----

    void EncodeVarInt(int32_t number) noexcept;
    void EncodeVarLong(int64_t number) noexcept;

    // ---- fixed width, big endian ----

    void EncodeUByte(uint8_t v)   noexcept { put(v); }
    void EncodeByte(int8_t v)     noexcept { put(static_cast<uint8_t>(v)); }
    void EncodeBool(bool v)       noexcept { put(v ? 1 : 0); }
    void EncodeUShort(uint16_t v) noexcept { writeBE(v); }
    void EncodeShort(int16_t v)   noexcept { writeBE(static_cast<uint16_t>(v)); }
    void EncodeInt(int32_t v)     noexcept { writeBE(static_cast<uint32_t>(v)); }
    void EncodeLong(int64_t v)    noexcept { writeBE(static_cast<uint64_t>(v)); }   // the old writeLong wrote native order
    void EncodeFloat(float v)     noexcept { writeBE(std::bit_cast<uint32_t>(v)); }
    void EncodeDouble(double v)   noexcept { writeBE(std::bit_cast<uint64_t>(v)); }

    // ---- strings and raw ----

    void EncodeString(std::string_view string) noexcept;
    void EncodeUUID(const std::array<uint8_t, UUID_SIZE>& uuid) noexcept;
    void EncodeBytes(std::span<const std::byte> bytes) noexcept;      // one memcpy, not byte by byte

    // ---- framing ----

    // Writes the length prefix in the headroom. Idempotent.
    bool FinishFrame() noexcept;

    // ---- state ----

    // Before FinishFrame: the body only. After: length prefix + body.
    inline char*  GetData() noexcept { return m_buffer + m_start; }
    inline size_t GetSize() const noexcept { return m_position - m_start; }

    bool ok()     const noexcept { return !m_failed; }
    bool framed() const noexcept { return m_framed; }

private:
    void fail() noexcept { m_failed = true; }

    bool reserveBytes(size_t n) noexcept {
        if (m_failed || m_framed || m_length - m_position < n) { fail(); return false; }
        return true;
    }

    void put(uint8_t byte) noexcept {
        if (!reserveBytes(1)) return;
        m_buffer[m_position++] = static_cast<char>(byte);
    }

    template <std::unsigned_integral T>
    void writeBE(T value) noexcept {
        if (!reserveBytes(sizeof(T))) return;
        for (size_t i = sizeof(T); i-- > 0;)
            m_buffer[m_position++] = static_cast<char>(static_cast<uint8_t>(value >> (8 * i)));
    }

    char*  m_buffer;                    //! Buffer (not owned)
    size_t m_length;                    //! Length of the buffer.
    size_t m_start;                     //! First byte to send (moves back when framed).
    size_t m_position;                  //! Current write position.
    bool   m_failed;                    //! Sticky error flag (overflow).
    bool   m_framed;                    //! Length prefix written; no more writes.
};

}

}
#endif