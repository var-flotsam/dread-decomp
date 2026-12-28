// CChozoRobotSoldierAIComponent unit: whether the owner's target is blocked by one of the entries
// fn_7100479420 lists: an entry closer to the owner than 150 units (flat), or one not in front of the
// owner as seen towards the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkEntryHolder_l474b20 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
};

struct UnkEntry_l474b20 {
    u8 pad_0x0[0x10];
    UnkEntryHolder_l474b20* holder;  // 0x10
};

struct UnkEntryList_l474b20 {
    UnkEntry_l474b20** data;
    u32 count;
};

UnkEntryList_l474b20* fn_7100479420();

struct UnkChozoRobotSoldierAI_l474b20 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// An actor's position (its transform's translation column).
inline CVector3D Pos_l474b20(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The vector without its height.
inline void Flatten_l474b20(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

struct UnkRobotSoldierAI_ovb0002;

bool fn_7100474b20(UnkRobotSoldierAI_ovb0002* component) {
    auto* self = reinterpret_cast<UnkChozoRobotSoldierAI_l474b20*>(component);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;
    CVector2D to_target;
    Flatten_l474b20(&to_target, Pos_l474b20(target) - Pos_l474b20(self->owner));
    UnkEntryList_l474b20* list = fn_7100479420();
    UnkEntry_l474b20** end = list->data + list->count;
    for (UnkEntry_l474b20** it = list->data; it != end; ++it) {
        UnkEntry_l474b20* entry = *it;
        UnkEntryHolder_l474b20* holder = nullptr;
        if (entry)
            holder = entry->holder;
        CVector2D to_entry;
        Flatten_l474b20(&to_entry, Pos_l474b20(holder->actor) - Pos_l474b20(self->owner));
        f32 distance = Length(to_entry);
        f32 ahead = Dot(to_target, to_entry);
        if (distance < 150.0f || ahead <= 0.0f)
            return true;
    }
    return false;
}
