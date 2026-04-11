#pragma once
#include <cstdint>

// ─── Offsets (Minecraft 1.8.9 obfuscated fields via JVM) ─────────────────────
// These are JNI field names — fill in the obfuscated names for your mappings.
namespace MCFields {
    // net.minecraft.client.Minecraft
    constexpr const char* MC_CLASS         = "net/minecraft/client/Minecraft";
    constexpr const char* MC_INSTANCE      = "theMinecraft";   // static field
    constexpr const char* MC_THE_PLAYER    = "thePlayer";
    constexpr const char* MC_THE_WORLD     = "theWorld";
    constexpr const char* MC_GAME_SETTINGS = "gameSettings";

    // net.minecraft.entity.player.EntityPlayerSP
    constexpr const char* PLAYER_CLASS     = "net/minecraft/entity/player/EntityPlayerSP";
    constexpr const char* PLAYER_POS_X     = "posX";
    constexpr const char* PLAYER_POS_Y     = "posY";
    constexpr const char* PLAYER_POS_Z     = "posZ";
    constexpr const char* PLAYER_MOTION_X  = "motionX";
    constexpr const char* PLAYER_MOTION_Y  = "motionY";
    constexpr const char* PLAYER_MOTION_Z  = "motionZ";
    constexpr const char* PLAYER_YAW       = "rotationYaw";
    constexpr const char* PLAYER_PITCH     = "rotationPitch";
    constexpr const char* PLAYER_ON_GROUND = "onGround";
    constexpr const char* PLAYER_HEALTH    = "health";
    constexpr const char* PLAYER_SPRINTING = "isSprinting";
    constexpr const char* PLAYER_FOOD      = "foodLevel";
}

// ─── Vec3 ─────────────────────────────────────────────────────────────────────
struct Vec3 {
    double x, y, z;
};
