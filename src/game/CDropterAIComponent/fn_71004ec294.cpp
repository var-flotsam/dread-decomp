// Sets up a Dropter AI component's sub-components: runs the base initialiser (fn_7100369490), casts
// the owner's object to the component's definition class, registers the state block at +0x146c8 (added to
// the component's list and initialised from the definition's data), then creates the two effect objects
// at +0x14890 and +0x14898 when they are missing (looked up through the manager's pool at +0x218)
// and configures them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDropterAIComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU252.h"
#include "reflected/CCharClassDropterAIComponent.h"
#include "types.h"
#include "game/UnkBehaviorTree.h"

using base::reflection::CClass;

typedef u64 u64_a4 __attribute__((aligned(4)));

struct UnkActor_4ec294 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkActor_4ec294*)>(vtable[0])(this); }
};

// The definition and the two effect slots, at +0x14738, +0x14890 and +0x14898 of the component.
// The effects are scene objects (game/UnkSceneObject.h).
struct UnkActorBlock {
    CCharClassDropterAIComponent* actor;
    u8 pad_0x8[0x150];
    UnkSceneObject* effect_a;
    UnkSceneObject* effect_b;
};

struct __attribute__((packed)) UnkComponent_4ec294 {
    u8 pad_0x0[0x10];
    UnkActor_4ec294* field_0x10;
    u8 pad_0x18[0x1600];
    u32 field_0x1618;
    void* field_0x161c[0x1000];
    u8 pad_0x961c[0x146c8 - 0x961c];
    u8 field_0x146c8[0x70];
    UnkActorBlock field_0x14738;
};

void fn_71004e8ea0(void* state, char* data);

static inline void CreateEffect(UnkSceneObject*& slot, const u64* key) {
    UnkRenderManager* manager = g_unk_7101d47300;
    UnkSceneObject* effect = nullptr;
    fn_7100149930(manager->field_0x218, nullptr, &effect, &base::global::CStrId::Empty());
    fn_7100219ae0(manager, effect ? &effect->field_0x8 : nullptr, 0);
    slot = effect;
    if (effect) {
        fn_71001be020(effect->field_0x130, key);
        fn_7100149490(slot, false);
    }
}

bool CDropterAIComponent_InitDiveAttackAndCreateEffects(UnkComponent_4ec294* self, void* arg) {
    UnkActorBlock* ref = &self->field_0x14738;
    // `arg` (x1) reaches the base initialiser untouched in the original (tools/forwarded_args.py).
    // Read as a flag here, as a word by the other callers.
    bool result = reinterpret_cast<bool (*)(char*, void*)>(fn_7100369490)(reinterpret_cast<char*>(self), arg);
    UnkActor_4ec294* obj = self->field_0x10;
    CCharClassDropterAIComponent* actor = nullptr;
    if (obj && fn_710009d50c(obj->vf_0x0(), fn_71004eb2d0()))
        actor = reinterpret_cast<CCharClassDropterAIComponent*>(obj);
    ref->actor = actor;
    void* member = self->field_0x146c8;
    char* list = reinterpret_cast<char*>(&self->field_0x1618) + 4;
    u32 n = self->field_0x1618;
    *reinterpret_cast<u64_a4*>(list + ((u64)n << 3)) = (u64)member;
    self->field_0x1618 = n + 1;
    fn_71004e8ea0(member, reinterpret_cast<char*>(&ref->actor->oDropterDiveAttackDef));
    if (!ref->effect_a)
        CreateEffect(ref->effect_a, g_unk_71726db100);
    if (!ref->effect_b)
        CreateEffect(ref->effect_b, g_unk_71726db108);
    return result;
}
