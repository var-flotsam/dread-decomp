// CBillboardCollisionComponent's unit: sweeps a moving point against a circle around each live key of
// the billboard the query names and keeps the contact nearest to the given one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBillboardComponent_7100724408.h"
#include "game/UnkContact2D.h"
#include "game/UnkHolder_1161_b43a2.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3Result.h"
#include "game/malloc.h"
#include "reflected/CCharClassBillboardComponent.h"
#include "types.h"

struct UnkStruct_71007455dc;
struct UnkSweep2D;
struct UnkCircle2D;

// Whether a contact was found: 1 found, 0 not.
struct UnkQueryResult_l724408 {
    s32 value;
    UnkQueryResult_l724408(s32 v) : value(v) {}
    UnkQueryResult_l724408(const UnkQueryResult_l724408& o) : value(o.value) {}
};

struct UnkCircle_l724408 {
    f32 x;
    f32 y;
    f32 radius;
};

// The billboard at `index`, or null past the end.
static inline UnkHolder_1161_b43a2* GetItem(UnkBillboardComponent_7100724408* data, s32 index) {
    if (data->iNumGroups > index)
        return data->field_0x50 ? &data->field_0x50[index] : nullptr;
    return nullptr;
}

struct UnkBillboardCollision_l724408 {
    u8 pad_0x0[0x130];
    UnkBillboardComponentRef_7100724408* billboards;  // 0x130
};

struct UnkQuery_l724408 {
    u8 pad_0x0[0x8c];
    s32 billboard;  // 0x8c
};

// A contact copied field by field.
static inline void Copy(UnkContact2D& to, const UnkContact2D& from) {
    to.point.x = from.point.x;
    to.point.y = from.point.y;
    to.point.z = from.point.z;
    to.normal_a.x = from.normal_a.x;
    to.normal_a.y = from.normal_a.y;
    to.normal_a.z = from.normal_a.z;
    to.normal_b.x = from.normal_b.x;
    to.normal_b.y = from.normal_b.y;
    to.normal_b.z = from.normal_b.z;
    to.param = from.param;
    to.flags = from.flags;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkQueryResult_l724408 fn_7100724408(UnkBillboardCollision_l724408* self, const UnkSweep2D* sweep,
                                     UnkQuery_l724408* query, const void*, UnkContact2D* contact) {
    s32 index = query->billboard;
    if (index == -1)
        return 0;

    UnkBillboardComponentRef_7100724408* set = self->billboards;
    UnkHolder_1161_b43a2* item = GetItem(set ? set->field_0x10 : nullptr, index);

    UnkCircle_l724408 circle = {};
    base::reflection::ReflectedObject* def = set->field_0x10->field_0x10;
    auto* billboard = reinterpret_cast<CCharClassBillboardComponent*>(
        fn_710009d50c(def->refl_GetDynamicClass(), fn_710072be34()) ? def : nullptr);
    circle.radius = billboard->fBillboardRadius;

    f32 best = 3.4028235e+38f;
    UnkContact2D nearest = {};
    for (u64 i = 0; i < item->items.count; ++i) {
        auto* key = static_cast<UnkUnit2560Element*>(item->items.data[i]);
        if (key && !fn_7100744e1c(key))
            continue;
        {
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
            fn_710007b444(&circle, reinterpret_cast<const UnkVec3*>(&pos));
        }
        UnkContact2D hit = {};
        if (!fn_710012c840(sweep, reinterpret_cast<const UnkCircle2D*>(&circle), &hit, 2))
            continue;
        f32 dx = hit.point.x - contact->point.x;
        f32 dy = hit.point.y - contact->point.y;
        f32 dz = hit.point.z - contact->point.z;
        f32 dist = dx * dx + dy * dy + dz * dz;
        if (dist < best) {
            best = dist;
            Copy(nearest, hit);
        }
    }
    bool found = best < 3.4028235e+38f;
    if (found)
        Copy(*contact, nearest);
    return found;
}
