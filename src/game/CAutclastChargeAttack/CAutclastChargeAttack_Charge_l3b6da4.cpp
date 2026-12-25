// CAutclastChargeAttack (tools/tu_map.py): starts a charge on one side. Sets the attack's timeline key, takes
// the side's point (pushed out along the owner's facing in state 1), grows the charge entries to reach the
// side's slot and hands the slot to fn_71003b7000.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkChargeEntry_ovb0016.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutclastKey_l3b6da4;
extern UnkAutclastKey_l3b6da4 g_unk_7101649230;  // reached through the GOT

struct UnkAutclastTunable_l3b6da4 {
    u8 pad_0x0[0x24];
    u32 charge_count;  // 0x24
};

struct UnkAutclastOwner_l3b6da4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2e8 - 0x94];
    void* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkAutclastOwner_l3b6da4, timeline) == 0x2e8, "layout");

// A charge entry (as fn_71003b7000 fills it): its first word is -1 while it is unset.
struct UnkChargeEntry_l3b6da4 {
    f32 field_0x0 = -1.0f;
    f32 reach = 0.0f;
    u32 field_0x8;
    CVector2D origin = {0.0f, 0.0f};     // 0xc
    CVector2D direction = {0.0f, 0.0f};  // 0x14
    f32 angle;                           // 0x1c
    UnkRefObject* owner = nullptr;       // 0x20

    ~UnkChargeEntry_l3b6da4() {
        if (UnkRefObject* p = owner) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkChargeEntries_l3b6da4 : base::global::CRntVector<UnkChargeEntry_l3b6da4> {
    UnkChargeEntries_ovb0016* Raw() { return reinterpret_cast<UnkChargeEntries_ovb0016*>(this); }

    void GrowTo(u32 n) {
        fn_71003b78f8(Raw(), n);
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkChargeEntry_l3b6da4();
        count = n;
    }

    // The entry at `index`; a list that grows on access is first extended to hold it.
    UnkChargeEntry_l3b6da4& At(u32 index) {
        if (grow_on_access && count <= index) {
            u32 cap = capacity;
            if (cap <= index && step != 0)
                cap = GrownCapacity(index);
            fn_71003b78f8(Raw(), cap);
            GrowTo(index + 1);
        }
        return data[index];
    }
};

struct UnkAutclastChargeAttack_l3b6da4 {
    void** vtable;
    UnkAutclastOwner_l3b6da4* owner;  // 0x8
    u8 pad_0x10[0x50];
    s32 state;  // 0x60
    u8 pad_0x64[0xc];
    CVector2D points[2];  // 0x70
    u8 pad_0x80[0x10];
    UnkChargeEntries_l3b6da4 entries;  // 0x90
};
static_assert(__builtin_offsetof(UnkAutclastChargeAttack_l3b6da4, entries) == 0x90, "layout");

struct UnkChargeAttack_l3b7000;
void fn_71003b7000(UnkChargeAttack_l3b7000* self, const base::math::CVector2D* direction,
                   const base::math::CVector2D* origin, bool left, UnkWeakTarget* owner);

void fn_71003b6da4(UnkAutclastChargeAttack_l3b6da4* self, s32 side, const CVector2D* direction) {
    CVector2D point = {self->points[side].x, self->points[side].y};
    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->timeline)) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_7101649230), &mask.id, false, -1.0f);
    }

    s32 state = self->state;
    if (state == 1) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        const CVector3D facing = CVector3D{m.m[2], m.m[6], m.m[10]} * 20.0f;
        CVector2D offset;
        if (side == 1) {
            CVector3D v = facing;
            fn_710007b430(&offset, &v);
        } else {
            CVector2D back;
            CVector3D v = facing;
            fn_710007b430(&back, &v);
            offset.x = -back.x;
            offset.y = -back.y;
        }
        point = offset + point;
    }

    u32 charge_count = reinterpret_cast<UnkAutclastTunable_l3b6da4*>(&g_tunable_char_class_autclast_ai_component)->charge_count;
    u32 index = self->state + charge_count * side - 1;
    fn_71003b7000(reinterpret_cast<UnkChargeAttack_l3b7000*>(&self->entries.At(index)), direction, &point,
                  state == 1, reinterpret_cast<UnkWeakTarget*>(self->owner));
}
