// Initialises the component built by fn_7100ac2c5c once it is attached: caches a position
// from the owner's transform, resolves two named targets (by the ids in its definition) into
// weak handles, resets its state, re-registers its id with the owner's table (fn_7100a2cddc)
// and binds its callback to a lazily created global dispatcher.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/UnkStrIdPathPair.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CTimelineComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkStaticZero_71726b5354.h"
#include "game/UnkSubAreaCallbackSets.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU883.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkVec3_7100ac3184 {
    u32 x, y, z;
};

struct UnkTransform {
    u8 unk_0x0[0x44];
    u32 field_0x44;
    u8 unk_0x48[0xc];
    u32 field_0x54;
    u8 unk_0x58[0xc];
    u32 field_0x64;
};

struct UnkTransformHolder {
    u8 unk_0x0[0x10];
    UnkTransform* transform;
};

struct UnkOwner_7100ac3184 {
    u8 unk_0x0[0x2a0];
    UnkCollisionContainer* field_0x2a0;
    u8 unk_0x2a8[0x40];
    void* field_0x2e8;
};

struct UnkDefinition {
    u8 unk_0x0[0x108];
    CStrId field_0x108;
    CStrId field_0x110;
};

struct UnkCallback_ac3184;

struct UnkCallback_ac3184 {
    void* dispatcher;
    void* object;
    void* function;

    // Moves the callback to the dispatcher at +0xa60 of `manager`.
    void Connect(void* manager) {
        if (dispatcher) {
            fn_71005c4828(dispatcher, reinterpret_cast<void**>(this));
            dispatcher = nullptr;
        }
        void* to = &static_cast<UnkSubAreaCallbackSets*>(manager)->field_0xa60;
        dispatcher = to;
        fn_71005c41bc(to, this);
    }
};

struct UnkComponent_0x5d0 {
    void** vtable;
    u8 unk_0x8[0x28];
    UnkOwner_7100ac3184* owner;
    u8 unk_0x38[0x44];
    f32 field_0x7c;
    u8 unk_0x80[0x88];
    f32 field_0x108;
    u8 unk_0x10c[0x124];
    UnkTransformHolder* field_0x230;
    u8 unk_0x238[0x24c];
    u32 field_0x484;
    u8 unk_0x488[0x20];
    WeakHandle* field_0x4a8;
    WeakHandle* field_0x4b0;
    u8 unk_0x4b8[0xc];
    UnkVec3_7100ac3184 field_0x4c4;
    u8 unk_0x4d0[0x1c];
    base::math::Vector3 cast_back_dir;        // 0x4ec
    base::math::Vector3 side_dir;             // 0x4f8
    f32 field_0x504;
    f32 side_speed;                           // 0x508
    f32 side_friction;                        // 0x50c
    base::math::Vector3 cast_back_limit_pos;  // 0x510
    f32 cast_back_dist;                       // 0x51c
    u32 field_0x520;
    u16 field_0x524;
    u8 unk_0x526[0x2];
    UnkRefObject* field_0x528;
    UnkRefObject* field_0x530;
    u8 unk_0x538[0x2c];
    u32 field_0x564;
    u8 unk_0x568[0x10];
    bool field_0x578;
    bool field_0x579;
    u8 unk_0x57a[0x6];
    u8 field_0x580[0x18];
    CStrId field_0x598;
    UnkCallback_ac3184 field_0x5a0;
    u8 unk_0x5b8[0x10];
    UnkDefinition* field_0x5c8;
};

struct UnkManager;
extern u8 g_unk_71727556f0 __attribute__((visibility("hidden")));
void fn_7100ac7628(UnkComponent_0x5d0* self);

// The global manager, created on first use.
static inline void* UnkGetManager() {
    if (!g_unk_7101d47360) {
        void* manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return g_unk_7101d47360;
}

__attribute__((always_inline)) static inline void ResolveTarget(UnkComponent_0x5d0* self, const CStrId& id, WeakHandle** out) {
    if (id.data == &g_string_pool->empty)
        return;
    UnkCollisionContainer* registry = self->owner->field_0x2a0;
    if (!registry)
        return;
    WeakHandle* handle = nullptr;
    if (UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(fn_71008640a4(registry, &id)))
        handle = GetWeakHandle(target);
    AssignRef(out, handle);
}

void fn_7100ac3184(UnkComponent_0x5d0* self) {
    fn_7100ac7628(self);
    UnkTransformHolder* holder = self->field_0x230;
    UnkTransform* t = holder ? holder->transform : nullptr;
    UnkVec3_7100ac3184 v;
    if (t)
        v = UnkVec3_7100ac3184{t->field_0x44, t->field_0x54, t->field_0x64};
    else
        v = UnkVec3_7100ac3184{0, 0, 0};
    self->field_0x4c4 = v;
    ResolveTarget(self, self->field_0x5c8->field_0x108, &self->field_0x4a8);
    ResolveTarget(self, self->field_0x5c8->field_0x110, &self->field_0x4b0);
    self->cast_back_dir = {0.0f, 0.0f, 0.0f};
    self->side_dir = {0.0f, 0.0f, 0.0f};
    self->field_0x504 = 0.0f;
    self->side_speed = 0.0f;
    self->side_friction = 0.0f;
    self->cast_back_limit_pos = {0.0f, 0.0f, 0.0f};
    self->cast_back_dist = 0.0f;
    self->field_0x520 = self->field_0x484;
    self->field_0x7c = 1.0f;
    self->field_0x108 = -1.0f;
    self->field_0x524 = 0;
    self->field_0x578 = false;
    self->field_0x598 = base::global::CStrId::Empty();
    ResetRef(&self->field_0x528);
    ResetRef(&self->field_0x530);
    self->field_0x564 = UnkGetStaticZero_71726b5354().value;
    if (void* table = self->owner->field_0x2e8) {
        void* key = reinterpret_cast<void* (*)(UnkComponent_0x5d0*)>(self->vtable[0x2e0 / 8])(self);
        fn_7100a2cddc(table, key, &self->field_0x598, -1.0f, false);
    }
    self->field_0x579 = false;
    fn_71000267f8(reinterpret_cast<base::core::CAssetLink*>(self->field_0x580),
                  reinterpret_cast<const base::core::AssetID&>(g_unk_71727556f0));
    self->field_0x5a0.Connect(UnkGetManager());
}
