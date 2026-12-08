// CWaterPlatformUsableComponent unit (tools/tu_map.py): sinks the platform's bone-control entry by the
// fraction `t` of its full depth, raises the owner's collider to follow the water line when it lags behind,
// and reports how deep it went to the owner's nav-mesh item. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CWaterPlatformUsableComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU372.h"
#include "game/UnkTU399.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71727537e8[2] __attribute__((visibility("hidden")));

struct UnkLegNode;
struct UnkWaterPlatform2_b0105;
void fn_71002d60c4(UnkLegNode* self, f32 weight);
char* fn_71002e28d0(char* p0, char* p1);
UnkMatrix44_7100078c9c fn_7100078c9c(f32 x, f32 y, f32 z);

struct UnkWaterShape_laa6a2c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual base::math::Vector3 GetPosition();  // 0x68
    virtual void SetPosition(const base::math::Vector3& pos);  // 0x70
};

struct UnkWaterCollider_laa6a2c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Refresh();  // 0x48
    u8 pad_0x8[0x150];
    UnkWaterShape_laa6a2c* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkWaterCollider_laa6a2c, shape) == 0x158, "layout");

struct UnkWaterOwner_laa6a2c {
    u8 pad_0x0[0x220];
    UnkWaterSub_b57* field_0x220;
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkWaterOwner_laa6a2c, collision) == 0x2a0, "layout");

struct UnkWaterPlatformSink_laa6a2c {
    u8 pad_0x0[0x30];
    UnkWaterOwner_laa6a2c* owner;
    u8 pad_0x38[0x548 - 0x38];
    f32 base_level;  // 0x548
    f32 full_level;  // 0x54c
    u8 pad_0x550[0x4];
    f32 step;  // 0x554
};
static_assert(__builtin_offsetof(UnkWaterPlatformSink_laa6a2c, step) == 0x554, "layout");

static inline UnkWaterEntry_b57* FindEntry_laa6a2c(UnkWaterPlatformSink_laa6a2c* self) {
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71727537e0));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

void fn_7100aa6a2c(UnkWaterPlatform2_b0105* platform, f32 t) {
    UnkWaterPlatformSink_laa6a2c* self = reinterpret_cast<UnkWaterPlatformSink_laa6a2c*>(platform);
    f32 depth = self->full_level * t * 100.0f;
    char* entry = reinterpret_cast<char*>(FindEntry_laa6a2c(self));
    fn_71002d60c4(reinterpret_cast<UnkLegNode*>(entry), 1.0f);
    {
        UnkMatrix44_7100078c9c offset = fn_7100078c9c(0.0f, depth, 0.0f);
        fn_71002e28d0(entry, reinterpret_cast<char*>(&offset));
    }

    UnkWaterCollider_laa6a2c* collider =
        reinterpret_cast<UnkWaterCollider_laa6a2c*>(fn_71008640a4(self->owner->collision, &g_unk_71727537e8[0]));
    UnkWaterShape_laa6a2c* shape = collider->shape;
    if (shape->GetPosition().y - self->base_level < depth) {
        f32 step = self->step * 100.0f;
        f32 height = step + step * (f32)(s32)(depth / step);
        f32 full = self->full_level * 100.0f;
        height = height < full ? height : full;
        f32 y = self->base_level + (height - 0.1f);
        shape->SetPosition(base::math::Vector3(y * 0.0f, y, y * 0.0f));
        collider->Refresh();
    }

    if (void* nav = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner))) {
        u64 id;
        if (depth > 200.0f)
            id = 0xbc8016e749167192;
        else if (depth > 100.0f)
            id = 0x80c6d533702ab834;
        else if (depth > 0.0f)
            id = 0xd42faca12cfa4939;
        else
            return;
        fn_71009c0f1c(nav, id);
    }
}
