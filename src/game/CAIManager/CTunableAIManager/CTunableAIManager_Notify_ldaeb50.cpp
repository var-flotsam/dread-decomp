// CTunableAIManager's unit: runs fn_71002334fc with the kind's low bit on the actor of every registry
// entry that is near a position and on the side of it a direction points to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkDoorList_b0193.h"
#include "game/UnkGrabVec_b58a3.h"
#include "game/UnkTU341.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

struct UnkEmmyActorLink_ldaeb50 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
};

struct UnkEmmyEntry_ldaeb50 : UnkRefObject {
    UnkEmmyActorLink_ldaeb50* link;  // 0x10
};

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_7100daeb50(UnkEmmyRegistry_b55* registry, u32 kind, const UnkGrabVec_b58a3* pos,
                   const UnkGrabVec_b58a3* dir) {
    UnkDoorList_b0193* list = fn_71007b5d90();
    UnkRefPtr* begin = reinterpret_cast<UnkRefPtr*>(list->items);
    for (UnkRefPtr* it = begin, *end = begin + list->count; it != end; ++it) {
        if (!it->ptr)
            continue;
        UnkRefPtr ref(*it);
        UnkEmmyActorLink_ldaeb50* link = static_cast<UnkEmmyEntry_ldaeb50*>(ref.ptr)->link;
        if (!link)
            continue;
        UnkActor* actor = link->actor;
        auto field_0x44 = actor->field_0x44;
        if (!actor)
            continue;
        auto field_0x54 = actor->field_0x54;
        auto y = pos->y;
        auto x = pos->x;
        f32 dx = field_0x44 - x;
        f32 side = Sign(dx);
        f32 wanted = Sign(dir->x);
        f32 height = __builtin_fabsf(field_0x54 - y);
        auto tmp = (200.0f >= height && 700.0f >= __builtin_fabsf(dx));
        if (side == wanted && tmp)
            fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(actor), kind & 1);
    }
}
