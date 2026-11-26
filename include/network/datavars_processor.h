#ifndef DATAVARS_HEADER_H
#define DATAVARS_HEADER_H

#include <cstddef>
#include <string>

namespace Minecraft {

namespace Network {

struct PacketEncoder {

    char* GetData();

    size_t GetSize();
};


struct PacketDecoder {

public:

    explicit PacketDecoder(char* buf, std::size_t length);

    int readVarInt();

    long long int readVarLong();

    std::string readString();

private:
    char* m_buffer;                     //! Buffer
    size_t m_length;                    //! Length of the buffer.
    size_t m_position;                  //! Current buffer position.
};

}

}
#endif