// Runs the game's own code for a spawn group's two limits (docs/systems/spawning.md, "Check") on a PC, with no game
// files, and fails when the answers are no longer what that page says. The command is in that page.
#include <stdio.h>
#include <string.h>

#include "types.h"

struct UnkSpawnGroup_b48a3;
bool fn_710111f610(UnkSpawnGroup_b48a3* group);

int main() {
    static const struct {
        const char* name;
        bool infinite;
        s32 max_total, max_alive, total, alive;
        bool allowed;
    } cases[] = {
        {"both limits 0: none", false, 0, 0, 1000, 1000, true},
        {"both limits negative: none", false, -1, -1, 1000, 1000, true},
        {"total below its limit", false, 3, 0, 2, 2, true},
        {"total at its limit", false, 3, 0, 3, 0, false},
        {"alive below its limit", false, 0, 2, 9, 1, true},
        {"alive at its limit", false, 0, 2, 9, 2, false},
        {"alive has room, total has none", false, 3, 2, 3, 0, false},
        {"bIsInfinite: neither limit counts", true, 3, 2, 3, 2, true},
    };
    int failed = 0;
    for (const auto& c : cases) {
        alignas(8) u8 group[0x200] = {};
        group[0x13b] = c.infinite;
        memcpy(group + 0x18c, &c.max_total, 4);
        memcpy(group + 0x190, &c.max_alive, 4);
        memcpy(group + 0x194, &c.total, 4);
        memcpy(group + 0x198, &c.alive, 4);
        bool allowed = fn_710111f610(reinterpret_cast<UnkSpawnGroup_b48a3*>(group));
        bool ok = allowed == c.allowed;
        failed += !ok;
        printf("%s: %s: %s\n", c.name, allowed ? "allowed" : "refused", ok ? "ok" : "WRONG");
    }
    return failed != 0;
}
