
#ifndef PLAYER_H
#define PLAYER_H

#include "utils/macros.h"
#include "utils/minecrafttypes.h"
#include <string>
#include <string_view>

namespace Minecraft {

struct SimplePlayer {
    std::string_view name;
    std::string_view id;
};

/**
 * @brief Represents a Minecraft player.
 *
 * Stores player identification, name, display name and connection
 * information.
 */
class MINECRAFT_API Player {

public:

    // Cape & Skin Information
    struct MINECRAFT_API Properties {

    };

    /**
     * @brief Constructs a Player instance.
     *
     * @param uuid Reference to the player's UUID.
     * @param name Name of the player.
     */
    explicit Player(UUID& uuid, std::string name);

    /**
     * @brief Retrieves the player's UUID.
     *
     * @return Constant reference to the player's UUID.
     */
    const UUID& GetUUID() const;

    /**
     * @brief Retrieves the player's username.
     *
     * @return String view of the player's username.
     */
    std::string_view GetName() const;

    /**
     * @brief Retrieves the player's display name.
     *
     * @return String view of the player's display name.
     */
    std::string_view GetDisplayName() const;

    /**
     * @brief Updates the player's display name.
     *
     * @param displayName New display name to assign to the player.
     */
    void SetDisplayName(std::string_view displayName);

private:

    UUID m_uuid;
    std::string m_name, displayName;
    int m_fd;

};

inline std::string_view Player::GetName() const {
    return m_name;
}

}

#endif // PLAYER_H
