// Runs the game's own code for the next height of Corpius's head or tail (docs/systems/corpius.md, "Check") on a PC,
// with no game files, and fails when that table is no longer what the code gives. The command is in that page.
#include <stdio.h>
#include <stdlib.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CScorpiusAIComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassScorpiusAvoidMediumHeadPositionTrack.h"

// What the source takes from elsewhere: whether the action avoids medium, and the coin. No attack is running here, so
// the two that recognize the spit aren't reached.
static bool avoids;
static int coin;
bool fn_710117b348(UnkAnimationComponent*, const base::reflection::CClass*) { return avoids; }
const base::reflection::CClass* CCharClassScorpiusAvoidMediumHeadPositionTrack::refl_GetClass() { return nullptr; }
const base::reflection::CClass* fn_710068aaf4() { abort(); }
bool fn_710009d50c(const base::reflection::CType*, const base::reflection::CType*) { abort(); }
extern "C" int rand() noexcept { return coin; }

s32 fn_71006966d0(CScorpiusAIComponent* self, u8* history);

struct Entry {
    s32 height;
    Entry* next;
};
struct History {
    void* allocator;
    u32 count;
    Entry* head;
};

int main() {
    // The last heights, newest first, and the heights that may follow, a bit each: 1 low, 2 medium, 4 high.
    static const struct {
        const char* heights;
        int next, avoiding;
    } rows[] = {
        {"", 3, 1},    {"333", 3, 1}, {"111", 6, 4}, {"222", 5, 5}, {"121", 4, 4}, {"212", 4, 4}, {"131", 2, 1},
        {"313", 2, 1}, {"232", 1, 1}, {"323", 1, 1}, {"123", 6, 4}, {"213", 5, 5}, {"321", 3, 1}, {"1213", 4, 4},
    };
    alignas(16) static char component[0x14ec0], actor[0x1000], animation[0x10];
    auto* self = reinterpret_cast<CScorpiusAIComponent*>(component);
    self->entity = reinterpret_cast<UnkActor*>(actor);
    self->entity->field_0x220 = reinterpret_cast<decltype(self->entity->field_0x220)>(animation);
    int failures = 0;
    for (const auto& row : rows) {
        Entry entries[4] = {};
        History history = {};
        for (const char* h = row.heights; *h; ++h) {
            entries[history.count] = {*h - '0', h[1] ? &entries[history.count + 1] : nullptr};
            history.head = entries;
            ++history.count;
        }
        int seen[2] = {};
        for (int avoid = 0; avoid < 2; ++avoid) {
            avoids = avoid;
            for (int side = 0; side <= 0x7fff; side += 0x7fff) {
                coin = side;
                seen[avoid] |= 1 << (fn_71006966d0(self, reinterpret_cast<u8*>(&history)) - 1);
            }
        }
        const bool ok = seen[0] == row.next && seen[1] == row.avoiding;
        failures += !ok;
        printf("%-4s after \"%s\": %d, avoiding medium %d\n", ok ? "ok" : "FAIL", row.heights, seen[0], seen[1]);
    }
    return failures != 0;
}
