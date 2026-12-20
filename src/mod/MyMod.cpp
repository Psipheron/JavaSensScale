#include "mod/MyMod.h"
#include "sens/JavaSensitivity.hpp"

#include "ll/api/memory/Hook.h"
#include "ll/api/mod/RegisterHelper.h"
#include "mc/client/player/LocalPlayer.h"

namespace my_mod {

static double sensitivityScale(double percent = 100.0) {
    constexpr double kBaselineDegPerCount = java_sens::degreesPerCountFromPercent(100.0);
    return java_sens::degreesPerCountFromPercent(percent) / kBaselineDegPerCount;
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    JavaSensTurnHook,
    ll::memory::HookPriority::Normal,
    LocalPlayer,
    &LocalPlayer::localPlayerTurn,
    void,
    ::Vec2 const& deltaRot
) {
    const float scale = static_cast<float>(sensitivityScale(100.0));
    ::Vec2 scaled{
        static_cast<float>(deltaRot.x * scale),
        static_cast<float>(deltaRot.y * scale)
    };
    return origin(scaled);
}

MyMod& MyMod::getInstance() {
    static MyMod instance;
    return instance;
}

bool MyMod::load() {
    constexpr double kDefaultPercent = 100.0;
    const double degPerCount = java_sens::degreesPerCountFromPercent(kDefaultPercent);
    const double counts360 = java_sens::countsFor360FromPercent(kDefaultPercent);
    getSelf().getLogger().info(
        "Loading JavaSensScale ({}% -> {:.4f} deg/count, {:.1f} counts/360)...",
        kDefaultPercent,
        degPerCount,
        counts360
    );
    return true;
}

bool MyMod::enable() {
    getSelf().getLogger().info("Enabling JavaSensScale...");
    return true;
}

bool MyMod::disable() {
    getSelf().getLogger().info("Disabling JavaSensScale...");
    return true;
}

} // namespace my_mod

LL_REGISTER_MOD(my_mod::MyMod, my_mod::MyMod::getInstance());
