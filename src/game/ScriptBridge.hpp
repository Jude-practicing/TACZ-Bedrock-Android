#pragma once

#include <array>
#include <string>
#include <cstdint>
#include <optional>
#include <string_view>

#include <nlohmann/json_fwd.hpp>

namespace tacz::android::scriptBridge {

struct GunState {
    uint64_t session = 0;
    std::string instance;
    std::array<std::string, 6> installed{};
    std::string offhand;
    bool rejected = false;
};

std::optional<GunState> takeGunState();

using SignalHandler = bool (*)(std::string_view);

bool install(uintptr_t engineBase, void* evalTarget, SignalHandler handler);
void remove();
[[nodiscard]] bool hasWorldScript();
void setLocalPlayer(const void* player, std::optional<int64_t> uniqueId);
[[nodiscard]] bool queueAction(nlohmann::json action);

}
