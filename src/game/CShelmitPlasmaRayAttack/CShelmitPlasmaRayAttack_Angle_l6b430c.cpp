// CShelmitPlasmaRayAttack's unit: writes the ray's angle to the owner's property bag (+0x220, the bag at +0x80):
// with a target, the signed angle in degrees between the aim direction (+0x84) and the direction to the target,
// else the angle the bag already holds; then keeps the target's position at +0x9c. Names and layouts are placeholders.
#include <algorithm>
#include <math.h>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

// The property id the angle goes under.
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172706940;

// As src/game/CShelmitPlasmaRayAttack/CShelmitPlasmaRayAttack_Message_ovb0126.cpp defines it.
struct UnkPlasmaRayAttack_ovb0126;

struct UnkAnglePropOwner_l6b430c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkAngleAttack_l6b430c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x74];
    CVector2D aim;  // 0x84
    u8 pad_0x8c[0x8];
    f32 side;  // 0x94
    u8 pad_0x98[0x4];
    CVector3D target_pos;  // 0x9c
};
static_assert(__builtin_offsetof(UnkAngleAttack_l6b430c, target_pos) == 0x9c, "layout");

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l6b430c(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the number stored under `key` (a float, or an integer made a float) into `out`; leaves `out` as it
// is when the bag holds no number under it.
inline void ReadNumber_l6b430c(PropertyBag& bag, const CStrId& key, f32* out) {
    PropertyRecord* it = FindRecord_l6b430c(bag, key.data->Key());
    if (it == &bag.records.data[bag.records.count])
        return;
    switch (it->kind) {
    case 'f':
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 4);
        break;
    case 'i': {
        s32 value;
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &value, 4);
        *out = value;
        break;
    }
    }
}

inline CVector3D Pos_l6b430c(const UnkActor* actor) {
    CVector3D pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return pos;
}

inline CVector3D operator-(const CVector3D& a, const CVector3D& b) {
    CVector3D r = {a.x - b.x, a.y - b.y, a.z - b.z};
    return r;
}

inline CVector3D operator*(const CVector3D& v, f32 s) {
    CVector3D r = {v.x * s, v.y * s, v.z * s};
    return r;
}

void fn_71006b430c(UnkPlasmaRayAttack_ovb0126* attack) {
    UnkAngleAttack_l6b430c* self = reinterpret_cast<UnkAngleAttack_l6b430c*>(attack);
    if (!self->owner || !self->owner->field_0x220)
        return;
    PropertyBag& bag = static_cast<UnkAnglePropOwner_l6b430c*>(self->owner->field_0x220)->bag;

    f32 angle = 0.0f;
    ReadNumber_l6b430c(bag, g_unk_7172706940, &angle);

    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    if (target) {
        CVector3D d = Pos_l6b430c(target) - Pos_l6b430c(self->owner);
        CVector3D dir = d * (1.0f / (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) + 0.0001f));
        f32 diff = atan2f(dir.y, dir.x) - atan2f(self->aim.y, self->aim.x);
        if (self->side < 0.0f)
            diff = -diff;
        if (diff < -3.1415927f)
            diff += 6.2831855f;
        else if (diff > 3.1415927f)
            diff -= 6.2831855f;
        angle = diff * 180.0f / 3.14159265358979323846;
    }
    fn_710033187c(&bag, g_unk_7172706940, angle);
    self->target_pos = Pos_l6b430c(target);
}
