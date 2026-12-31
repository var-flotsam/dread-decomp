// Runs the game's own code for the E.M.M.I.'s vision cone (docs/systems/emmi.md, "Check") on a PC, with no game files,
// and fails when the rays are no longer what that page says. The command is in that page.
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"

struct UnkWatch_b0258w;
struct UnkWatchArg_b0258w;
bool fn_7100573a60(UnkWatch_b0258w* cone, UnkWatchArg_b0258w* target, f32 scale, f32 spread);

// What the source takes from elsewhere: whether the target is in range, and the ray test, which only notes the ray here
// and hits nothing.
static bool in_range;
static int rays;
static u32 mask;
static UnkHitSegment2D cast({0.0f, 0.0f}, {0.0f, 0.0f});
static f32 ends[64][2];
bool fn_7100d57ca0(UnkLavaDropsShape_A2_b71*, void*, void*, void*, u32) { return in_range; }
bool fn_7100d5c518(UnkTree*, u32 kinds, const UnkBox* segment, void*, u32) {
    memcpy(&cast, segment, sizeof(cast));
    mask = kinds;
    if (rays < 64) {
        ends[rays][0] = cast.end.x - cast.start.x;
        ends[rays][1] = cast.end.y - cast.start.y;
    }
    ++rays;
    return false;
}
void fn_7100d6169c(UnkLavaDropsShape_A2_b71*, const void*, f32) {}
void fn_7100d61750(UnkLavaDropsShape_A2_b71*) {}
bool fn_7100df5c38(UnkGameManager*, const void*) { return false; }
const base::reflection::CClass* fn_710051e010() { return nullptr; }
const base::reflection::CClass* fn_710085fc44() { return nullptr; }
bool fn_710009d50c(const base::reflection::CType*, const base::reflection::CType*) { return true; }
base::IAllocator* GetDefaultAllocator() { return nullptr; }
void* g_unk_7101a20ed8[4];
void* g_unk_7101a20fa8[4];
alignas(16) static u8 manager[sizeof(UnkGameManager)];
UnkGameManager* g_unk_7101d47310 = reinterpret_cast<UnkGameManager*>(manager);

// The E.M.M.I.'s definition: slot 0xd8 gives its configuration, with bVisionConeThroughScenario at +0x1fc.
static u8 configuration[0x200];
static void* Class(void*) { return nullptr; }
static void* Configuration(void*) { return configuration; }
static void* slots[0xe0 / 8];

int main() {
    alignas(8) u8 cone[0x100] = {};
    slots[0] = reinterpret_cast<void*>(Class);
    slots[0xd8 / 8] = reinterpret_cast<void*>(Configuration);
    void* definition = slots;
    void* owner[3] = {nullptr, nullptr, &definition};
    void* owner_pointer = owner;
    memcpy(cone + 0x20, &owner_pointer, 8);

    static const struct {
        const char* name;
        bool on, near, through;
        f32 dir_x, dir_y, scale, spread;
        int rays;
        u32 mask;
        f32 first, step, length;  // angles from +Y towards +X, in radians
    } cases[] = {
        {"looking right", true, true, false, 1, 0, 1, -1, 41, 0x23, 1.1780972f, 0.01963495f, 800},
        {"looking up", true, true, false, 0, 1, 1, -1, 41, 0x23, -0.3926991f, 0.01963495f, 800},
        {"through walls", true, true, true, 1, 0, 1, -1, 41, 0x20, 1.1780972f, 0.01963495f, 800},
        {"all round", true, true, false, 1, 0, 0.5f, 220, 41, 0x23, 1.5707964f - 110, 5.5f, 400},
        {"cone off", false, true, false, 1, 0, 1, -1, 0, 0, 0, 0, 0},
        {"out of range", true, false, false, 1, 0, 1, -1, 0, 0, 0, 0, 0},
    };
    int failed = 0;
    for (const auto& c : cases) {
        const f32 values[] = {800.0f, 0.78539819f};      // radius and aperture, as in "Sight"
        const f32 place[] = {100, 200, c.dir_x, c.dir_y};  // centre and direction
        memcpy(cone + 0x3c, values, sizeof(values));
        memcpy(cone + 0x48, place, sizeof(place));
        cone[0x78] = c.on;
        configuration[0x1fc] = c.through;
        in_range = c.near;
        rays = 0;
        mask = 0;
        bool ok = !fn_7100573a60(reinterpret_cast<UnkWatch_b0258w*>(cone), nullptr, c.scale, c.spread);
        ok = ok && rays == c.rays && mask == c.mask;
        for (int i = 0; ok && i < rays; ++i) {
            const f32 angle = c.first + c.step * i;
            ok = fabsf(ends[i][0] - c.length * sinf(angle)) < 0.05f;
            ok = ok && fabsf(ends[i][1] - c.length * cosf(angle)) < 0.05f;
        }
        printf("%s: %d rays, mask 0x%x: %s\n", c.name, rays, mask, ok ? "ok" : "WRONG");
        failed += !ok;
    }
    return failed != 0;
}
