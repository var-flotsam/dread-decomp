// CAutsniperAIComponent's unit: the component's start. Hands the default effect block and a state-change
// callback to the owner's enemy movement, clears the blend, restarts the animation and listens to it again.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsniperAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/animtree/CLayerNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkLayerNode;
struct UnkEffectSink;
struct UnkAutsniperAI_ovb0003;
struct UnkAutsniperAI_l3daa70;

void fn_71003daa70(UnkAutsniperAI_l3daa70* self, bool restart);
void fn_71003db6e0(UnkAutsniperAI_ovb0003* self, s32 from, s32 to);
u32 fn_71003db714(char* p0, char* p1);

// An object and the function to call on it.
struct UnkCallback_l3da7a4 {
    void* object;
    void* function;
};

struct UnkNodeMap_l3da7a4 {
    u8 pad_0x0[0x78];
    ReflectedObject** values;  // 0x78
    u64* keys;                 // 0x80
    u32 count;                 // 0x88
};

struct UnkAnimation_l3da7a4 {
    u8 pad_0x0[0x40];
    UnkNodeMap_l3da7a4* map;  // 0x40
};

struct UnkAutsniperMovement_l3da7a4 {
    u8 pad_0x0[0x19d0];
    UnkCallback_l3da7a4 on_state_change;  // 0x19d0
};

struct UnkAutsniperShape_l3da7a4 {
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
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual void vf_0x2a8();
    virtual void vf_0x2b0();
    virtual void vf_0x2b8();
    virtual void vf_0x2c0();
    virtual void vf_0x2c8();
    virtual void vf_0x2d0();
    virtual void vf_0x2d8();
    virtual void vf_0x2e0();
    virtual void vf_0x2e8();
    virtual void vf_0x2f0();
    virtual void vf_0x2f8();
    virtual void vf_0x300();
    virtual void vf_0x308();
    virtual void vf_0x310();
    virtual void vf_0x318();
    virtual void vf_0x320();
    virtual void vf_0x328();
    virtual void vf_0x330();
    virtual void vf_0x338();
    virtual void vf_0x340();
    virtual void vf_0x348();
    virtual void vf_0x350();
    virtual void vf_0x358();
    virtual base::math::Vector3 vf_0x360();
};

struct UnkAutsniperOwner_l3da7a4 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x218 - 0x1f8];
    UnkAutsniperShape_l3da7a4* shape;  // 0x218
    UnkActorTarget* animation;         // 0x220
};

struct UnkAutsniperBlend_l3da7a4 {
    void* params;                 // 0x0
    UnkCallback_l3da7a4 on_change;  // 0x8
    bool field_0x18;
    u8 pad_0x19[3];
    s32 state;    // 0x1c
    f32 weight;   // 0x20
    f32 elapsed;  // 0x24
};

// A callback registered with an animation, which it refers to weakly.
struct UnkAnimationLink_l3da7a4 {
    u8 pad_0x0[0x8];
    UnkCallback_l3da7a4 callback;  // 0x8
    UnkRefPtr track;               // 0x18

    void SetCallback(void* object, void* function) {
        callback.object = object;
        callback.function = function;
    }

    void Disconnect() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
    }

    void Connect(UnkWeakTarget* target) {
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_7100316018(target, ref);
        fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkAutsniperAI_l3da7a4 {
    u8 pad_0x0[0x30];
    UnkAutsniperOwner_l3da7a4* owner;  // 0x30
    u8 pad_0x38[0x62 - 0x38];
    bool field_0x62;
    u8 pad_0x63[0x27230 - 0x63];
    UnkAutsniperBlend_l3da7a4 blend;  // 0x27230
    u32 field_0x27258;
    u8 pad_0x2725c[4];
    UnkAnimationLink_l3da7a4 link;  // 0x27260
};
static_assert(__builtin_offsetof(UnkAutsniperAI_l3da7a4, link) == 0x27260, "layout");

static inline ReflectedObject** Find(UnkNodeMap_l3da7a4* map, const u64& key) {
    for (u64 i = 0; i != map->count; ++i) {
        if (map->keys[i] == key) {
            return &map->values[i];
        }
    }
    return map->values + map->count;
}

// Forwards the weight to the animation's layer node under the unit's key, when it is a CLayerNode.
static inline void ForwardToLayer(UnkAnimation_l3da7a4* animation, const f32& value) {
    UnkNodeMap_l3da7a4* map = animation->map;
    ReflectedObject** it = Find(map, g_unk_71726bfcb0);
    if (it == map->values + map->count)
        return;
    ReflectedObject* node = *it;
    if (!node)
        return;
    if (!fn_710009d50c(node->refl_GetDynamicClass(), fn_71002df4ec()))
        return;
    if (!fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4()))
        return;
    fn_71002e465c(reinterpret_cast<UnkLayerNode*>(node), value);
}

// CLEANUP(steering): fixed-store, untyped-store: the width and order of two groups of stores
void fn_71003da7a4(UnkAutsniperAI_l3da7a4* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    fn_71003daa70(reinterpret_cast<UnkAutsniperAI_l3daa70*>(self), true);
    // The shape's extent, asked for and not used.
    base::math::Vector3 extent = self->owner->shape->vf_0x360();

    ReflectedObject* movement = self->owner->movement;
    if (movement)
        movement = fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()) ? movement : nullptr;

    UnkEffectParams_b0117 effect;
    effect.field_0xc = 0;
    effect.field_0x14 = 0;
    __builtin_memset(effect.field_0x18, 0, 13);
    __builtin_memset(effect.field_0x28, 0, 13);
    effect.vtable = g_unk_7101a24db8 + 2;
    effect.field_0x3d = 0;
    effect.field_0x3f = 0;
    effect.field_0x41 = 0;
    effect.field_0x52 = 0;
    __builtin_memset(effect.field_0x44, 0, 13);
    effect.field_0x38 = 1;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &effect, 1);

    UnkCallback_l3da7a4 on_change = {self, reinterpret_cast<void*>(fn_71003db6e0)};
    self->blend.on_change = on_change;
    UnkAutsniperMovement_l3da7a4* mover = reinterpret_cast<UnkAutsniperMovement_l3da7a4*>(movement);
    mover->on_state_change.function = on_change.function;
    mover->on_state_change.object = on_change.object;
    self->field_0x62 = true;
    self->blend.elapsed = 0.0f;
    self->blend.weight = 0.0f;
    self->blend.state = 0;
    self->blend.field_0x18 = false;

    if (UnkActorTarget* animation = self->owner->animation) {
        fn_7101178e08(animation, 11, false, false, -1.0f);
        fn_710117662c(animation, 6, 0, true, true, -1.0f);
        ForwardToLayer(reinterpret_cast<UnkAnimation_l3da7a4*>(animation), self->blend.weight);

        self->link.SetCallback(self, reinterpret_cast<void*>(fn_71003db714));
        UnkWeakTarget* track = reinterpret_cast<UnkWeakTarget*>(self->owner->animation);
        self->link.Disconnect();
        if (track)
            self->link.Connect(track);
    }
    self->field_0x27258 = 0;
}
