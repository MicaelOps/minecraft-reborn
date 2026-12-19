
#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include "statuscode.h"
#include "utils.h"

#include <fstream>
#include <span>
#include <utility>
#include <variant>

/**
 * @brief Resolves a file schema entry into a LineEntry initializer.
 *
 * Converts the supplied entry definition into an initializer containing
 * its name, type and default value.
 *
 * @param identifier Schema entry identifier.
 * @param name Name of the configuration entry.
 * @param type LineEntry type.
 * @param value Default value of the entry.
 */
#define FILE_SCHEMA_ENTRY_RESOLVER(identifier, name, type, value) \
    {name, Minecraft::Utils::LineEntry::Type::type, value}

/**
 * @brief Removes a schema entry declaration and retains its identifier.
 *
 * Used during schema macro expansion.
 *
 * @param identifier Schema entry identifier.
 * @param name Name of the configuration entry.
 * @param type LineEntry type.
 * @param value Default value of the entry.
 */
#define FILE_SCHEMA_ENTRY_ERASER(identifier, name, type, value) identifier

/**
 * @brief Declares the schema entry count.
 *
 * Expands the supplied declarations followed by a schema count identifier.
 *
 * @param decl Schema entry declarations.
 * @param prefix Prefix used to identify the schema.
 */
#define FILE_SCHEMA_SCHEMA_COUNT(decl, prefix) decl, prefix##_SCHEMA_COUNT

/**
 * @brief Generates an enum containing schema entry identifiers and count.
 *
 * @param declarations Schema entry declarations.
 * @param prefix Prefix used to identify the schema.
 */
#define FILE_SCHEMA_ENTRY_IDENTIFIER_SETUP(declarations, prefix) \
    enum { declarations, prefix##_SCHEMA_COUNT};

namespace Minecraft {
namespace Utils {

/**
 * @brief Represents an individual configuration file entry.
 *
 * Stores the entry name, expected value type and associated value.
 * Values can be either textual strings or integers.
 */
struct LineEntry {

    /**
     * @brief Specifies the expected data type of a configuration entry.
     */
    enum class Type {
        /** @brief Entry contains textual data. */
        TEXT,

        /** @brief Entry contains an integer value. */
        NUMBER
    };

    /** @brief Name identifying the configuration entry. */
    std::string_view name;

    /** @brief Expected data type of the configuration entry. */
    Type type;

    /** @brief Current value or default value of the entry. */
    std::variant<std::string, int> value;
};

/**
 * @brief Parses a textual value into its corresponding LineEntry value.
 *
 * Converts the supplied text according to the specified entry type
 * and stores the resulting value in the provided variant.
 *
 * @param value Textual representation of the value to parse.
 * @param type Expected data type of the value.
 * @param entry Variant that receives the parsed value.
 *
 * @return Boolean indicating whether parsing failed.
 * @retval false Value was processed successfully.
 * @retval true Unsupported entry type.
 */
inline bool ParseValue(
    std::string_view value,
    LineEntry::Type type,
    std::variant<std::string, int>& entry
) {

    int integerValue = -1;

    switch (type) {
        case LineEntry::Type::NUMBER:
            std::from_chars(value.begin(), value.end(), integerValue);
            entry = integerValue;
            return false;

        case LineEntry::Type::TEXT:
            std::get<std::string>(entry).assign(value);
            return false;

        default:
            return true;
    }

    std::unreachable();
}

/**
 * @brief Provides functionality for parsing configuration files.
 *
 * FileParser processes configuration files using predefined schemas.
 * It supports textual and integer values and can serialize schemas
 * back into a textual representation.
 *
 * This class is non-instantiable and exposes its functionality
 * through static methods.
 */
class FileParser {

    /** @brief Span representing the configuration file schema. */
    using FileSchema = std::span<LineEntry>;

    /** @brief Prevents construction of FileParser instances. */
    FileParser() = delete;

    /** @brief Prevents copying of FileParser instances. */
    FileParser(FileParser&) = delete;

public:

    /**
     * @brief Converts a configuration schema into a string.
     *
     * Serializes each schema entry into the following format:
     *
     * @code
     * name=value
     * @endcode
     *
     * Each entry is written on a separate line.
     *
     * @param schema Schema containing the entries to serialize.
     * @param schemaSize Number of entries to serialize.
     *
     * @return String containing the serialized configuration schema.
     */
    static std::string SchemaToString(
        const FileSchema schema,
        int schemaSize
    ) {
        std::string text;

        text.reserve(schemaSize * 20);

        for (auto i = 0; i < schemaSize; ++i) {
            text.append(schema[i].name);
            text.append("=");

            std::visit([&](const auto& v) {
                using T = std::decay_t<decltype(v)>;

                if constexpr (std::is_same_v<T, std::string>) {
                    text.append(v);
                }
                else if constexpr (std::is_same_v<T, int>) {
                    text.append(std::to_string(v));
                }
            }, schema[i].value);

            text.append("\n");
        }

        return text;
    }

    /**
     * @brief Processes a configuration file using a predefined schema.
     *
     * Reads the supplied stream line by line, identifies configuration
     * entries and parses their values according to the schema.
     *
     * Lines beginning with '#' are ignored.
     *
     * @param stream Input file stream containing configuration data.
     * @param schema Schema defining the expected configuration entries.
     * @param schemaSize Number of entries expected in the schema.
     *
     * @return Status code indicating whether processing succeeded.
     * @retval STATUS_CODE_SUCCESS All expected entries were processed.
     *
     * @note The stream must be open and readable before calling this method.
     */
    static StatusCode Process(
        std::ifstream& stream,
        FileSchema schema,
        int schemaSize
    ) {

        std::string line;
        int count = 0;

        while (std::getline(stream, line)) {

            const std::string_view lineView(line);

            if (line.starts_with('#'))
                continue;

            const auto index = lineView.find_first_of('=');

            RETURN_IF_MESSAGE(
                index == std::string::npos,
                std::format("Unable to parse line: {}", lineView)
            );

            const auto key = lineView.subview(0, index);

            for (auto i = 0; i < schemaSize; ++i) {
                if (key == schema[i].name) {
                    RETURN_IF_MESSAGE(
                        ParseValue(
                            lineView.subview(index + 1),
                            schema[i].type,
                            schema[i].value
                        ),
                        "Unable to parse value"
                    );

                    ++count;
                }
            }
        }

        // Checking if we parsed all the lines we expected
        RETURN_IF_MESSAGE(count != schemaSize, "Unable to parse all values");

        return STATUS_CODE_SUCCESS;
    }
};

}
}

#endif // FILE_PARSER_H
