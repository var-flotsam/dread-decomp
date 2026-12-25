// CEscapeSequenceExplosionComponent unit (tools/tu_map.py): after the base step, takes the component off the
// game manager's list for its explosion kind (+0x40, 0 to 2): each kind names one of the unit's three static
// ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CComponent.h"
#include "game/CEscapeSequenceExplosionComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

struct UnkSpawnGroupKey;

struct UnkEscapeExplosion_l7d5cb4 {
    u8 pad_0x0[0x40];
    s32 kind;  // 0x40
};

// CLEANUP(steering): __builtin_unreachable: the original has no range check, so a kind outside 0..2 is never
// reached; the default says so instead of returning an unset id.
static inline CStrId KindId(s32 kind) {
    switch (kind) {
    case 0:
        return g_unk_717271e2d0;
    case 1:
        return g_unk_717271e2d8;
    case 2:
        return g_unk_717271e2e0;
    default:
        __builtin_unreachable();
    }
}

void fn_71007d5cb4(UnkEscapeExplosion_l7d5cb4* self) {
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    UnkGameManager* manager = g_unk_7101d47310;
    CStrId id = KindId(self->kind);
    fn_7100de9730(manager, reinterpret_cast<UnkSpawnGroupKey*>(&id), self);
}
