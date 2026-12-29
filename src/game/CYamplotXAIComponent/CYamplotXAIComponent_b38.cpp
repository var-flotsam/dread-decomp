// Initialisation of the Yamplot X AI component: runs the base step, keeps the owner's object at +0x14728 when
// it is a Yamplot X AI component (null otherwise), registers two embedded entries in the list at 0x1618 (the
// count, then the entries; each initialised from a fixed offset into that component) and installs a callback
// with its context. Returns bit 0 of the base step's result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkComponent.h"
#include "game/UnkYamplotXAI_l6efc80.h"
#include "reflected/CCharClassYamplotXAIComponent.h"

using base::reflection::CClass;

namespace {
struct UnkYamplotObject {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkYamplotObject*)>(vtable[0])(this); }
};
}  // namespace

struct UnkComponent;
void fn_71006eca24(void* entry, u64 source);
void fn_71006ed63c(void* entry, u64 source);
void fn_71006f3258();

static inline void Register(char* self, char* entry) {
    auto* list = &reinterpret_cast<UnkYamplotXAI_l6efc80*>(self)->field_0x1618;
    base::reflection::UnkCastRegisterList::Entry* items = list->items;
    u32 index = list->count;
    items[index].p = entry;
    list->count = index + 1;
}

u32 fn_71006ef458(char* self, void* arg) {
    // `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
    u32 result = fn_7100369490(reinterpret_cast<char*>(self), arg);
    UnkYamplotObject* object = static_cast<UnkYamplotObject*>(reinterpret_cast<UnkBaseComponent*>(self)->field_0x10);
    UnkYamplotObject* component = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_71006ee6b0()))
        component = object;
    auto* ai = reinterpret_cast<UnkYamplotXAI_l6efc80*>(self);
    CCharClassYamplotXAIComponent** slot = &ai->field_0x14728;
    *slot = reinterpret_cast<CCharClassYamplotXAIComponent*>(component);
    Register(self, reinterpret_cast<char*>(&ai->bite));
    fn_71006eca24(&ai->bite, reinterpret_cast<u64>(&(*slot)->oYamplotXBiteAttackDef));
    Register(self, reinterpret_cast<char*>(&ai->step));
    fn_71006ed63c(&ai->step, reinterpret_cast<u64>(&(*slot)->oYamplotXStepAttackDef));
    ai->field_0x15a0 = self;
    ai->field_0x15a8 = fn_71006f3258;
    return result & 1;
}
