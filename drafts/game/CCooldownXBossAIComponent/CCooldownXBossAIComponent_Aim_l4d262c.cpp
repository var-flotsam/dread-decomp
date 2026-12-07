// CCooldownXBossAIComponent unit: turns a position inside the boss's area into a -1..1 aim, moves the
// current aim towards it by a step of the lava drops attack's speed, and writes it as hFactor/vFactor.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::reflection::CType;

__attribute__((visibility("hidden"))) extern u8 g_unk_71726d8858[];

struct UnkReflObject {
    void** vtable;
    const CType* vf_0x0() { return reinterpret_cast<const CType* (*)(UnkReflObject*)>(vtable[0])(this); }
};

struct UnkLavaDropsAttack {
    u8 pad_0x0[0x118];
    f32 field_0x118;  // speed of the aim
};

struct UnkCooldownXBoss {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x15118];
    UnkReflObject* field_0x15150;
    u8 pad_0x15158[0x4e8];
    f32 field_0x15640[4];  // area: min x, min y, max x, max y
    u8 pad_0x15650[0x1dc];
    UnkVec3 field_0x1582c;  // current aim
};
static_assert(__builtin_offsetof(UnkCooldownXBoss, field_0x15640) == 0x15640, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBoss, field_0x1582c) == 0x1582c, "layout");

static inline UnkCooldownXBoss* AsBoss(UnkReflObject* object) {
    if (!object)
        return nullptr;
    const CType* type = object->vf_0x0();
    fn_71004cf318();
    return fn_710009d50c(type, reinterpret_cast<const CType*>(g_unk_71726d8858))
               ? reinterpret_cast<UnkCooldownXBoss*>(object)
               : nullptr;
}

static inline UnkLavaDropsAttack* AsLavaDrops(UnkReflObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->vf_0x0(), fn_71004add20()) ? reinterpret_cast<UnkLavaDropsAttack*>(object)
                                                             : nullptr;
}

// 0 and below give -1, 1 and above give 1.
static inline f32 ToAim(f32 t) {
    f32 c = !(t >= 1.0f) ? t : 1.0f;
    f32 aim = c * 2.0f - 1.0f;
    return t > 0.0f ? aim : -1.0f;
}

static inline f32 Approach(f32 current, f32 target, f32 step) {
    f32 low = current - step;
    f32 high = current + step;
    f32 up = target < high ? target : high;
    f32 down = target > low ? target : low;
    return target > current ? up : down;
}

void fn_71004d262c(UnkCooldownXBoss* self, const CVector2D* position, f32 dt) {
    UnkCooldownXBoss* boss = AsBoss(reinterpret_cast<UnkReflObject*>(self->field_0x30->field_0x240));
    void* charClass = self->field_0x30->field_0x220;
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    if (!boss || !charClass || !target)
        return;

    const f32* area = boss->field_0x15640;
    f32 h = ToAim((position->x - area[0]) / (area[2] - area[0]));
    f32 v = ToAim((position->y - area[1]) / (area[3] - area[1]));

    UnkVec3* aim = &self->field_0x1582c;
    UnkLavaDropsAttack* attack = AsLavaDrops(self->field_0x15150);
    {
        UnkVec3 next;
        f32 step = attack->field_0x118 * dt;
        next.x = Approach(aim->x, h, step);
        next.y = Approach(aim->y, v, step);
        next.z = Approach(0.0f, 0.0f, step);
        fn_710007b444(aim, &next);
    }

    PropertyBag* bag = reinterpret_cast<PropertyBag*>(reinterpret_cast<u8*>(charClass) + 0x80);
    fn_710033187c(bag, CStrId("hFactor", true), aim->x);
    fn_710033187c(bag, CStrId("vFactor", true), aim->y);
}
