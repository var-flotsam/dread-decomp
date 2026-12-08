// CSwarmControllerComponent's unit: among the valid members of a list, finds the one whose ray test from the
// searcher hits within the billboard component's reach and farthest along, and returns it with its hit point.
// Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkOffsetObj_1159_l7452d0;
base::math::Vector3 fn_71007452d0(const UnkOffsetObj_1159_l7452d0* self);

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164aa08;

struct UnkBillboard_l74d654 {
    u8 pad_0x0[0x60];
    f32 radius;  // 0x60
};

struct UnkGroups_l74d654 {
    u8 pad_0x0[0x10];
    ReflectedObject* billboard;  // 0x10
};

struct UnkGroupsOwner_l74d654 {
    u8 pad_0x0[0x10];
    UnkGroups_l74d654* groups;  // 0x10
};

struct UnkSwarmController_l74d654 {
    u8 pad_0x0[0xe8];
    UnkGroupsOwner_l74d654* def;  // 0xe8
};

struct UnkTargetType_l74d654 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkTarget_l74d654 {
    UnkTargetType_l74d654* type;  // 0x0
};

struct UnkMember_l74d654 {
    u8 pad_0x0[0x58];
    UnkTarget_l74d654* target;  // 0x58
};

struct UnkMemberList_l74d654 {
    u8 pad_0x0[0xb8];
    UnkMember_l74d654** members;  // 0xb8
    u32 count;                    // 0xc0
};

struct UnkSearcher_l74d654 {
    u8 pad_0x0[0x6c];
    Vector3 position;  // 0x6c
    Vector3 offset;    // 0x78
    u8 pad_0x84[0x10];
    u8 flags;  // 0x94
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710074d654(UnkSwarmController_l74d654* self, f32 extra, UnkSearcher_l74d654* searcher,
                   UnkMemberList_l74d654* list, UnkMember_l74d654** outMember, Vector3* outHit) {
    ReflectedObject* object = self->def->groups->billboard;
    UnkBillboard_l74d654* billboard = fn_710009d50c(object->refl_GetDynamicClass(), fn_710072be34())
                                          ? reinterpret_cast<UnkBillboard_l74d654*>(object)
                                          : nullptr;
    const Vector3* offset = (searcher->flags & 0x20) ? &searcher->offset : &g_unk_710164aa08;
    f32 reach = billboard->radius + extra;
    f32 reach_sq = reach * reach;
    f32 best = -3.4028235e+38f;
    for (u64 i = 0; i < list->count; ++i) {
        UnkMember_l74d654* member = list->members[i];
        if (!fn_7100744e1c(reinterpret_cast<UnkSwarmMember_ovb6*>(member)))
            continue;
        if (member->target == nullptr || member->target->type->id == 0x7531238cb72381d8ull)
            continue;
        f32 dist;
        Vector3 target = fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(member));
        target.z = searcher->position.z;
        Vector3 hit(0.0f, 0.0f, 0.0f);
        Vector3 to(searcher->position.x + offset->x, searcher->position.y + offset->y, offset->z + target.z);
        f32 miss = fn_71000764d0(reinterpret_cast<const UnkPoint3f*>(&searcher->position),
                                 reinterpret_cast<const UnkPoint3f*>(&to), reinterpret_cast<const UnkPoint3f*>(&target),
                                 reinterpret_cast<UnkPoint3f*>(&hit), reinterpret_cast<const UnkPoint3f*>(offset), &dist);
        if (miss < reach_sq && dist > best) {
            *outHit = hit;
            best = dist;
            *outMember = member;
        }
    }
}
