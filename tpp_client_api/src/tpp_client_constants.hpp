#pragma once

#include <string>
#include <cstdint>

namespace TPPAPI
{
    const static inline std::string TPP_MAIN_URL = "https://mgstpp-game.konamionline.com/tppstm/main";
    const static inline std::string TPP_GATE_URL = "https://mgstpp-game.konamionline.com/tppstm/gate";
    static constexpr std::uint8_t TPP_STATIC_KEY[16] = {0xD8, 0x89, 0x0A, 0xF0, 0x66, 0xC9, 0x6B, 0x40, 0xD7, 0x01, 0xAE, 0xFC, 0x43, 0x6F, 0xF9, 0xFE};
    static constexpr std::size_t GET_STATIC_KEY_LENGTH() { return sizeof(TPP_STATIC_KEY); }
}