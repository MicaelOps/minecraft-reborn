#ifndef COLOURS_H
#define COLOURS_H

#include <string_view>

namespace Minecraft {

// Minecraft colours.
constexpr std::string_view COLOR_BLACK          = "§0";
constexpr std::string_view COLOR_DARK_BLUE      = "§1";
constexpr std::string_view COLOR_DARK_GREEN     = "§2";
constexpr std::string_view COLOR_DARK_AQUA      = "§3";
constexpr std::string_view COLOR_DARK_RED       = "§4";
constexpr std::string_view COLOR_DARK_PURPLE    = "§5";
constexpr std::string_view COLOR_GOLD           = "§6";
constexpr std::string_view COLOR_GRAY           = "§7";
constexpr std::string_view COLOR_DARK_GRAY      = "§8";
constexpr std::string_view COLOR_BLUE           = "§9";
constexpr std::string_view COLOR_GREEN          = "§a";
constexpr std::string_view COLOR_AQUA           = "§b";
constexpr std::string_view COLOR_RED            = "§c";
constexpr std::string_view COLOR_LIGHT_PURPLE   = "§d";
constexpr std::string_view COLOR_YELLOW         = "§e";
constexpr std::string_view COLOR_WHITE          = "§f";

// Minecraft text formatting
constexpr std::string_view OBFUSCATED           = "§k";
constexpr std::string_view BOLD                 = "§l";
constexpr std::string_view STRIKETHROUGH        = "§m";
constexpr std::string_view UNDERLINE            = "§n";
constexpr std::string_view ITALIC               = "§o";

// Reset formatting
constexpr std::string_view RESET                = "r";

}

#endif