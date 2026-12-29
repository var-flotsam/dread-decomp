// CObsydomithonAIComponent: initialisation. Runs the base step, keeps the owner's object at
// +0x14730 when it is a CCharClassObsydomithonAIComponent (null otherwise), registers the embedded
// entry at +0x146c8 in the list at 0x161c (initialised from +0x510 of that object) and clamps the
// angle at g_unk_71726f9404 to [0, 90]. Returns bit 0 of the base step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CObsydomithonAIComponent.h"
#include "reflected/CActorComponent.h"
#include "reflected/CCharClassObsydomithonAIComponent.h"
#include "types.h"
#include "game/UnkBehaviorTree.h"

using base::reflection::CClass;

struct UnkObsydomithonObject {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkObsydomithonObject*)>(vtable[0])(this); }
};

struct UnkObsydomithonAI_b38 {
    u8 pad_0x0[0x1618];
    base::reflection::UnkCastRegisterList field_0x1618;
    u8 pad_0x1624[0x146c8 - 0x1624];
    u8 field_0x146c8[0x68];
    CCharClassObsydomithonAIComponent* field_0x14730;
};
static_assert(__builtin_offsetof(UnkObsydomithonAI_b38, field_0x14730) == 0x14730, "layout");

struct UnkComponent;
void fn_71006286c0(void* entry, u64 source);

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
u32 CObsydomithonAIComponent_InitAttackFromCharClassDef(char* self, void* arg) {
    u32 result = fn_7100369490(reinterpret_cast<char*>(self), arg);
    auto* object = reinterpret_cast<UnkObsydomithonObject*>(reinterpret_cast<CActorComponent*>(self)->definition);
    UnkObsydomithonObject* component = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_710062bcd4()))
        component = object;
    auto* ai = reinterpret_cast<UnkObsydomithonAI_b38*>(self);
    ai->field_0x14730 = reinterpret_cast<CCharClassObsydomithonAIComponent*>(component);
    char* entry = reinterpret_cast<char*>(ai->field_0x146c8);
    ai->field_0x1618.Push(entry);
    fn_71006286c0(entry, reinterpret_cast<u64>(&ai->field_0x14730->oObsydomithonAttackDef));
    f32 angle = g_unk_71726f9404;
    if (!(angle >= 0.0f && angle <= 90.0f)) {
        f32 low = 0.0f;
        f32 high = angle >= 90.0f ? 90.0f : angle;
        g_unk_71726f9404 = angle > low || angle != angle ? high : low;
    }
    return result & 1;
}
