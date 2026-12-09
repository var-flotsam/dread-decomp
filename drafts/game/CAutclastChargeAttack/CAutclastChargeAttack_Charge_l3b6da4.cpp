// CAutclastChargeAttack (tools/tu_map.py): starts a charge on one side. Sets the attack's timeline key, takes
// the side's point (pushed out along the owner's facing in state 1), grows the charge entries to reach the
// side's slot and hands the slot to fn_71003b7000. Names and layouts are placeholders.
#include <new>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkChargeEntry_ovb0016.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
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

// A charge entry: a point (x -1 while unset), six words and a counted reference.
struct UnkChargeEntry_l3b6da4 {
    CVector2D pos = {-1.0f, 0.0f};
    u32 field_0x8;
    u32 field_0xc = 0;
    u32 field_0x10 = 0;
    u32 field_0x14 = 0;
    u32 field_0x18 = 0;
    u32 field_0x1c;
    UnkRefObject* ref = nullptr;

    ~UnkChargeEntry_l3b6da4() {
        if (UnkRefObject* p = ref) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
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
    base::global::CRntVector<UnkChargeEntry_l3b6da4> entries;  // 0x90
};
static_assert(__builtin_offsetof(UnkAutclastChargeAttack_l3b6da4, entries) == 0x90, "layout");

void fn_71003b7000(UnkChargeEntry_l3b6da4* entry, void* target, const CVector2D* point, bool pushed,
                   UnkAutclastOwner_l3b6da4* owner);

void fn_71003b6da4(UnkAutclastChargeAttack_l3b6da4* self, s32 side, void* target) {
    CVector2D point = {self->points[side].x, self->points[side].y};
    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->timeline)) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_7101649230), &mask.id, false, -1.0f);
    }

    s32 state = self->state;
    if (state == 1) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        f32 x = m.m[2] * 20.0f;
        f32 y = m.m[6] * 20.0f;
        f32 z = m.m[10] * 20.0f;
        CVector2D offset;
        if (side == 1) {
            CVector3D facing = {x, y, z};
            fn_710007b430(&offset, &facing);
        } else {
            CVector3D facing = {x, y, z};
            CVector2D back;
            fn_710007b430(&back, &facing);
            offset.x = -back.x;
            offset.y = -back.y;
        }
        point.x = offset.x + point.x;
        point.y = offset.y + point.y;
    }

    u32 index = self->state + reinterpret_cast<UnkAutclastTunable_l3b6da4*>(&g_unk_71726bd2c8)->charge_count * side - 1;
    base::global::CRntVector<UnkChargeEntry_l3b6da4>& entries = self->entries;
    if (entries.grow_on_access && entries.count <= index) {
        u32 cap = entries.capacity;
        if (cap <= index && entries.step != 0)
            cap = (index / entries.step + 1) * entries.step;
        auto* raw = reinterpret_cast<base::global::CRntVector<UnkChargeEntry_ovb0016>*>(&entries);
        fn_71003b78f8(raw, cap);
        u32 n = index + 1;
        fn_71003b78f8(raw, n);
        for (u32 i = entries.count; i < n; ++i)
            new (&entries.data[i]) UnkChargeEntry_l3b6da4();
        entries.count = n;
    }
    fn_71003b7000(&entries.data[index], target, &point, state == 1, self->owner);
}
