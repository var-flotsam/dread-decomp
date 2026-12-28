// behaviortree::CFleeFromTargetAction's unit: updates the node. It keeps a flee position fresh, reports 6 while
// the owner is within the radius of it, and can send the owner an animation action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAnimationComponent.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CFleeFromTargetAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;

struct UnkFleeFromTarget_l3849ec {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    char* part;    // 0x30
    void* target;  // 0x38
    u8 pad_0x40[0x4];
    bool field_0x44;
    bool field_0x45;
    u8 pad_0x46[0xe];
    f32 radius;  // 0x54
    u8 pad_0x58[0x18];
    CVector3D pos;  // 0x70
    bool field_0x7c;
    u8 pad_0x7d[3];
    CStrId id;  // 0x80
    bool field_0x88;
    bool field_0x89;
    bool field_0x8a;
    bool field_0x8b;
};

// The block fn_71006f4b0c takes for kind 5, as this node fills it.
struct UnkFleeParams_l3849ec {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

bool fn_7100383b64(UnkFleeFromTarget_l3849ec* self);

inline bool UnkIsNear_l3849ec(f32 a, f32 b) {
    const f32 low = a - 0.001f;
    const f32 high = a + 0.001f;
    return low <= b && high >= b;
}

inline bool UnkShouldSend_l3849ec(UnkFleeFromTarget_l3849ec* self) {
    CRntString name(g_empty_text);
    self->id.Text();
    self->id.Text();
    return self->id.data->string.key != name.key && !self->field_0x88 && self->field_0x8b;
}

u32 fn_71003849ec(UnkFleeFromTarget_l3849ec* self) {
    if (self->field_0x89 && !self->field_0x88) {
        if (self->owner) {
            UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
            if (anim && fn_7101177ae8(anim, 0xf4061ff25a2163d6)->data == self->id.data &&
                !fn_71011782ec(anim, 0xf4061ff25a2163d6))
                return 2;
        }
        UnkFleeParams_l3849ec params;
        params.field_0x8 = {};
        params.field_0x14 = 0;
        params.field_0x20 = nullptr;
        params.field_0x28 = nullptr;
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x1c = 1;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x3b = 1;
        params.field_0x3a = 1;
        params.field_0x18 = 0;
        fn_71006f4b0c(self->target, &params, 1);
        return 5;
    }
    u32 result;
    CVector3D* current = &self->pos;
    const CVector3D old = *current;
    bool ok;
    if (self->field_0x45 || (self->part && fn_710035e53c(self->part + 0x68))) {
        ok = fn_7100383b64(self);
    } else {
        bool out = false;
        bool in = true;
        const bool found = fn_7100383c80(self, current, &out, &in);
        if (self->field_0x8a) {
            self->field_0x8a = false;
            self->field_0x8b = in;
        }
        ok = false;
        if (found) {
            self->field_0x7c = out;
            if (out)
                self->field_0x88 = true;
            ok = fn_71003845a8(self);
        }
    }
    if (!ok) {
        result = 6;
    } else if (self->radius > -1.0f &&
               !(UnkIsNear_l3849ec(current->x, old.x) && UnkIsNear_l3849ec(current->y, old.y) &&
                 UnkIsNear_l3849ec(current->z, old.z))) {
        const UnkActor* owner = self->owner;
        const f32 x = owner->field_0x44;
        const f32 y = owner->field_0x54;
        const f32 z = owner->field_0x64;
        const f32 dx = x - current->x;
        const f32 dy = y - current->y;
        const f32 dz = z - current->z;
        result = dx * dx + dy * dy + dz * dz < self->radius * self->radius ? 6 : 2;
    } else {
        result = 2;
    }
    if (self->field_0x7c) {
        if (self->field_0x44 && UnkShouldSend_l3849ec(self)) {
            if (!self->field_0x89 && self->id.data != &g_string_pool->empty && self->owner &&
                self->owner->field_0x220 &&
                UnkSendAction(self->owner->field_0x220, self->id.data->string.key, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits)) {
                self->field_0x89 = true;
                return 2;
            }
            return result;
        }
        if (self->field_0x7c)
            result = self->field_0x44 ? 5 : 2;
    }
    return result;
}
