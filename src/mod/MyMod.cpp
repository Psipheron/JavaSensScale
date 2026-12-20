#define LL_MEMORY_OPERATORS

#include "ll/api/memory/MemoryOperators.h" // IWYU pragma: keep
#include "mod/MyMod.h"
#include "sens/JavaSensitivity.hpp"

#include "ll/api/mod/RegisterHelper.h"

namespace my_mod {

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
    // Next step: hook Bedrock client look/turn input and apply java_sens::degreesPerCountFromPercent(...)
    return true;
}

bool MyMod::disable() {
    getSelf().getLogger().info("Disabling JavaSensScale...");
    return true;
}

} // namespace my_mod

LL_REGISTER_MOD(my_mod::MyMod, my_mod::MyMod::getInstance());
