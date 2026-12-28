// CCutsceneComponent's unit: plays the loaded cutscene. Tells the cutscene manager, puts the actors in their
// state for the first scene, tells the listeners who the player is, gives the manager the scenario's blackboard
// section when asked, and starts the pack under a new id. A first call without a finished load only asks for it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCutsceneComponent.h"
#include "game/CScenario.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkCutsceneComponent_ovb0077;
struct UnkCutsceneComponent_l7a6e18;
struct UnkCutsceneOwner_A5_b69;
struct UnkPack_l199f08;
struct UnkStrIdRecord_b48a3;
struct UnkMaskedId;

void fn_71007a6e18(UnkCutsceneComponent_l7a6e18* self);
void fn_71007a9270(UnkCutsceneComponent_ovb0077* self);
void fn_71007a9728(UnkCutsceneComponent_ovb0077* self);
void fn_71007ae59c();
void fn_7100c93bfc(UnkStrIdRecord_b48a3* self, s32 a, const CStrId& id, bool flag, const u32& b, void* p, f32 f);
void fn_710106be24(UnkPack_l199f08* self, const UnkMaskedId& id);

// A mask as it is handed over: a word in an eight-byte slot.
struct alignas(8) UnkCutsceneMask_l7a8280 {
    u32 bits;
    explicit UnkCutsceneMask_l7a8280(u32 b) : bits(b) {}
};

// A masked id (UnkMaskedId), built with the mask handed over in its slot.
struct UnkMaskedId_l7a8280 {
    union {
        CStrId id;
    };
    u8 pad_0x8[0x18];
    UnkMaskedId_l7a8280(s32 a, const CStrId& id, bool flag, const UnkCutsceneMask_l7a8280& mask, void* p, f32 f);
    ~UnkMaskedId_l7a8280() { id.~CStrId(); }
    operator const UnkMaskedId&() const { return *reinterpret_cast<const UnkMaskedId*>(this); }
};
inline UnkMaskedId_l7a8280::UnkMaskedId_l7a8280(s32 a, const CStrId& id, bool flag,
                                                const UnkCutsceneMask_l7a8280& mask, void* p, f32 f) {
    fn_7100c93bfc(reinterpret_cast<UnkStrIdRecord_b48a3*>(this), a, id, flag, mask.bits, p, f);
}

// What this function reads of the cutscene manager.
struct UnkCutsceneManager_l7a8280 {
    u8 pad_0x0[0xb14];
    bool field_0xb14;
    CStrId section;  // 0xb18

    void SetSection(CStrId id) { section = static_cast<const CStrId&>(id); }
};
static_assert(__builtin_offsetof(UnkCutsceneManager_l7a8280, section) == 0xb18, "layout");

// An actor of the cutscene, with one flag per scene for whether it is shown.
struct UnkCutsceneActor_l7a8280 {
    void** vtable;
    CRntVector<bool> shown;  // 0x8
    u8 pad_0x30[0x52];
    bool field_0x82;
    u8 pad_0x83[0x5];
};
static_assert(sizeof(UnkCutsceneActor_l7a8280) == 0x88, "layout");

// A weak handle's view: the object it points at (null once it is gone).
struct UnkCutsceneActorHandle_l7a8280 {
    u8 pad_0x0[0x10];
    ReflectedObject* target;  // 0x10
};

struct UnkCutsceneListener_l7a8280 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkPlayer* player);
};

struct UnkCutsceneComponent_l7a8280 {
    u8 pad_0x0[0xd0];
    CRntVector<UnkElem_0x88> actors;  // 0xd0
    u8 listeners[0x8];                // 0xf8: fn_71007a804c gives an element
    u32 listener_count;               // 0x100
    u8 pad_0x104[0x54];
    UnkCutsceneActor_l7a8280 main;               // 0x158
    UnkCutsceneActorHandle_l7a8280* main_actor;  // 0x1e0
    u8 pad_0x1e8[0x18];
    UnkPack_l199f08* pack;  // 0x200
    u32 mask;               // 0x208
    bool playing;           // 0x20c
    u8 pad_0x20d[0x3];
    bool has_main_actor;  // 0x210
    u8 pad_0x211[0x1];
    bool field_0x212;
    bool sets_section;  // 0x213
    u8 pad_0x214[0x1];
    bool field_0x215;
};
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a8280, main) == 0x158, "layout");
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a8280, pack) == 0x200, "layout");

static inline UnkCutsceneActor_l7a8280& ActorAt(UnkCutsceneComponent_l7a8280* self, u32 index) {
    return reinterpret_cast<UnkCutsceneActor_l7a8280&>(fn_71007a6b58(&self->actors, index));
}

static inline ReflectedObject* Target(UnkCutsceneActorHandle_l7a8280* handle) {
    return handle ? handle->target : nullptr;
}

// Shows or hides an actor and tells the cutscene manager of its entity.
static inline void Show(ReflectedObject* actor, bool shown, bool alt) {
    if (!actor)
        return;
    fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(actor), shown);
    ReflectedObject* entity = fn_710009d50c(actor->refl_GetDynamicClass(), fn_7100d70c20()) ? actor : nullptr;
    if (alt)
        fn_71011991c4(g_unk_7101d47330, entity);
    else
        fn_7101198450(g_unk_7101d47330, entity);
}

// CLEANUP(steering): union: the masked id is built by a call, so its string id has no constructor of its own
void fn_71007a8280(void* object) {
    auto* self = static_cast<UnkCutsceneComponent_l7a8280*>(object);
    auto* actors = reinterpret_cast<UnkCutsceneComponent_ovb0077*>(self);
    auto* manager = static_cast<UnkCutsceneManager_l7a8280*>(g_unk_7101d47330);
    manager->field_0xb14 = true;
    if (!self->field_0x212) {
        self->field_0x212 = true;
        return;
    }
    self->field_0x212 = false;
    if (!self->pack)
        return;

    self->field_0x215 = false;
    fn_71011995c0(manager, UnkCallback_kr{self, fn_71007ae59c});
    fn_71007a9728(actors);
    fn_71007a6e18(reinterpret_cast<UnkCutsceneComponent_l7a6e18*>(self));
    if (ReflectedObject* actor = Target(self->main_actor))
        fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(actor), false);

    u32 actor_count = self->actors.count;
    for (u32 i = 0; i < actor_count; ++i)
        fn_71007a95f8(reinterpret_cast<UnkCutsceneOwner_A5_b69*>(self), i, ActorAt(self, i).shown.GrowAt(0),
                      ActorAt(self, i).field_0x82, false);
    if (self->has_main_actor)
        Show(Target(self->main_actor), self->main.shown.GrowAt(0), self->main.field_0x82);

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    u32 listener_count = self->listener_count;
    for (u32 i = 0; i < listener_count; ++i)
        reinterpret_cast<UnkCutsceneListener_l7a8280*>(*fn_71007a804c(self->listeners, i))->vf_0x20(player);

    if (self->sets_section) {
        auto* cutscenes = static_cast<UnkCutsceneManager_l7a8280*>(g_unk_7101d47330);
        cutscenes->SetSection(fn_71011a2fbc(g_unk_7101d47310->field_0x608));
    }

    fn_710106be24(self->pack,
                  UnkMaskedId_l7a8280(0, CStrId::Empty(), false, UnkCutsceneMask_l7a8280(self->mask), self, 0.0f));
    fn_71007a9270(actors);
    self->playing = true;
}
