// CDrop (tools/tu_map.py unit 1222): spawns a drop through the dropped-item manager, first moving the
// position by the velocity turned by the actor's drop component, then tells the drop it was spawned.
// Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropLayout.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkDropEntity_b0105;

// Copied member by member (the original loads and stores each component).
struct UnkDropVec3_b44a2 {
    f32 x, y, z;
    UnkDropVec3_b44a2(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkDropVec3_b44a2(const UnkDropVec3_b44a2& o) : x(o.x), y(o.y), z(o.z) {}
};

// The actor's drop component (CCharClassDropComponent): the turn applied to the drop's velocity.
struct UnkDropComponent_7c02dc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x54];
    Vector3 field_0x5c;
};
static_assert(__builtin_offsetof(UnkDropComponent_7c02dc, field_0x5c) == 0x5c, "placeholder layout");

// The drop's owner and callback, handed on together by value (its copy is user-written, so it is passed
// through a temporary).
struct UnkDropOwner_7c02dc {
    void* owner;
    decltype(CDrop::callback) callback;

    explicit UnkDropOwner_7c02dc(const CDrop& drop) : owner(drop.owner), callback(drop.callback) {}
    UnkDropOwner_7c02dc(const UnkDropOwner_7c02dc& o) : owner(o.owner), callback(o.callback) {}
};

f32 CDrop_GetEasyModeScaledAmount(CDrop* self);
void* fn_71007c01a0(UnkNoArg, UnkDropEntity_b0105* entity);
void* fn_7100e2dad4(void* manager, CStrId* item, UnkDropVec3_b44a2* pos, void* d, UnkDropOwner_7c02dc owner,
                    UnkDropTable* table, f32 g, f32 h, f32 field_0x490, f32 field_0x494, f32 amount,
                    f32 field_0x48c, void* linked, const void* tag, bool a, bool b, bool e, u8 mode,
                    bool field_0x4e8, u32 field_0x498, void* none, const CStrId* empty, bool f,
                    base::core::CAssetLink* link0, base::core::CAssetLink* link1, base::core::CAssetLink* link2);
__attribute__((visibility("hidden"))) extern const char g_unk_710164aaec[];

// The header types these as words; here they are passed on as floats.
inline f32 AsFloat(const u32& bits) {
    return *reinterpret_cast<const f32*>(&bits);
}

void fn_71007c02dc(void* a, void* b, const UnkDropVec3_b44a2* pos, const UnkDropVec3_b44a2* velocity, void* d,
                   f32 g, bool e, bool f, f32 h) {
    CDrop* self = static_cast<CDrop*>(a);
    UnkActor* actor = static_cast<UnkActor*>(b);
    UnkDropVec3_b44a2* position = const_cast<UnkDropVec3_b44a2*>(pos);
    if (char* entry = fn_71004dad10(actor)) {
        auto* object = *reinterpret_cast<base::reflection::ReflectedObject**>(entry + 0x10);
        UnkDropComponent_7c02dc* component = nullptr;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71007be344()))
            component = static_cast<UnkDropComponent_7c02dc*>(object);
        Vector3 turn = component->field_0x5c;
        const Vector3 offset = fn_710007a450(&turn, reinterpret_cast<const Vector3*>(velocity));
        const f32 x = offset.x;
        const f32 y = offset.y;
        const f32 z = offset.z;
        position->x = x + position->x;
        position->y = y + position->y;
        position->z = z + position->z;
    }

    void* manager = g_unk_71726eb3e8;
    if (!manager) {
        manager = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(manager);
        g_unk_71726eb3e8 = manager;
    }

    const f32 low = AsFloat(self->field_0x490);
    const f32 high = AsFloat(self->field_0x494);
    fn_7100e2dad4(manager, &self->item, position, d, UnkDropOwner_7c02dc(*self), &self->table, g, h,
                  low, high, CDrop_GetEasyModeScaledAmount(self),
                  AsFloat(self->field_0x48c),
                  fn_71007c01a0(UnkNoArg(), reinterpret_cast<UnkDropEntity_b0105*>(actor)), g_unk_710164aaec,
                  false, false, e, u8(self->mode | self->field_0x49c_2 << 2), self->field_0x4e8,
                  self->field_0x498, nullptr, &g_empty_str_id, f, &self->field_0x4a0,
                  &self->field_0x4b8, &self->field_0x4d0);

    reinterpret_cast<void (*)(CDrop*, UnkActor*, void*)>(self->vtable[0x30 / 8])(self, actor, nullptr);
}
