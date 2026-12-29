// CAccessPointComponent's unit (tools/tu_map.py, unit 1581): when the owner (+0x30) is enabled (+0x1b4),
// keeps a counted reference to the player's weak handle at +0xe8, hands the player's movement target
// (+0x208) a transition of the vtable-0x7101a874c0 kind, then runs fn_7100aa01a4 and its own virtual at
// 0x2b0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkGameManager.h"
#include "game/UnkInteractRequest.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkUsable_b0101;
void fn_7100aa01a4(UnkUsable_b0101* self);

struct UnkAccessTarget_la70e48;

struct UnkAccessPlayer_la70e48 {
    u8 pad_0x0[0x208];
    UnkAccessTarget_la70e48* movement;  // 0x208
};

struct UnkAccessOwner_la70e48 {
    u8 pad_0x0[0x1b4];
    bool enabled;  // 0x1b4
};

struct UnkAccessPoint_la70e48;
struct UnkAccessPointVtable_la70e48 {
    void* pad_0x0[0x2b0 / 8];
    void (*vf_0x2b0)(UnkAccessPoint_la70e48* self);
};

struct UnkAccessPoint_la70e48 {
    UnkAccessPointVtable_la70e48* vtable;
    u8 pad_0x8[0x28];
    UnkAccessOwner_la70e48* owner;  // 0x30
    u8 pad_0x38[0xb0];
    WeakHandle* player_handle;  // 0xe8
};

void fn_7100a70e48(UnkAccessPoint_la70e48* self) {
    if (!self->owner->enabled)
        return;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    AssignRef(&self->player_handle, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(player)));
    if (UnkAccessTarget_la70e48* movement = reinterpret_cast<UnkAccessPlayer_la70e48*>(player)->movement) {
        // CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the access point's vtable.
        UnkInteractParams params;
        fn_710031433c(movement, &params);
    }
    fn_7100aa01a4(reinterpret_cast<UnkUsable_b0101*>(self));
    self->vtable->vf_0x2b0(self);
}
