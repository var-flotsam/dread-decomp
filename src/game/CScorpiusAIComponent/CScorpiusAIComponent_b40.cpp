// CScorpiusAIComponent unit: initialisation (fn_7100691dc8). Runs the base step, keeps the owner's object
// at 0x149a0 when it is a CCharClassScorpiusAIComponent (null otherwise), and registers eight embedded
// entries in the list at 0x1618 (the count, then the entries), each initialised from its part of that
// object. Returns bit 0 of the base step's result. The same shape as fn_71005fbdb0 in
// src/game/CKraidAIComponent/CKraidAIComponent_b40.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkComponent.h"

struct UnkSelf;
void fn_710068c850(void* entry, u64 source);
void fn_710068b828(void* entry, u64 source);
void fn_710068ada0(void* entry, u64 source);
void fn_7100686f04(void* entry, u64 source);
void fn_710068c220(void* entry, u64 source);
void fn_7100689ac8(void* entry, u64 source);
void fn_71006883c0(void* entry, u64 source);
void fn_7100687d60(void* entry, u64 source);

struct UnkScorpiusAI_b40 {
    u8 pad_0x0[0x1618];
    base::reflection::UnkCastRegisterList field_0x1618;
    u8 pad_0x1624[0x149a0 - 0x1624];
    base::reflection::ReflectedObject* field_0x149a0;
};
static_assert(__builtin_offsetof(UnkScorpiusAI_b40, field_0x149a0) == 0x149a0, "layout");

static inline void Register_sc(char* self, u32 offset, void (*init)(void*, u64),
                               u32 from) {
    char* entry = self + offset;
    auto* ai = reinterpret_cast<UnkScorpiusAI_b40*>(self);
    base::reflection::UnkCastRegisterList* list = &ai->field_0x1618;
    base::reflection::UnkCastRegisterList::Entry* items = list->items;
    u32 index = list->count;
    items[index].p = entry;
    list->count = index + 1;
    init(entry, reinterpret_cast<u64>(ai->field_0x149a0) + from);
}

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
u32 CScorpiusAIComponent_RegisterAttacksFromCharClass(char* self, void* arg) {
    u32 result = fn_71003ac8f4(reinterpret_cast<UnkBossAIComponent*>(self), arg);
    base::reflection::ReflectedObject* object = static_cast<base::reflection::ReflectedObject*>(
        reinterpret_cast<UnkBaseComponent*>(self)->field_0x10);
    base::reflection::ReflectedObject* component = nullptr;
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710068f63c()))
        component = object;
    reinterpret_cast<UnkScorpiusAI_b40*>(self)->field_0x149a0 = component;
    Register_sc(self, 0x149a8, fn_710068c850, 0x628);
    Register_sc(self, 0x149e0, fn_710068b828, 0x720);
    Register_sc(self, 0x14a28, fn_710068ada0, 0x820);
    Register_sc(self, 0x14a60, fn_7100686f04, 0x918);
    Register_sc(self, 0x14ab8, fn_710068c220, 0xa10);
    Register_sc(self, 0x14af0, fn_7100689ac8, 0xb08);
    Register_sc(self, 0x14b58, fn_71006883c0, 0xc10);
    Register_sc(self, 0x14bf0, fn_7100687d60, 0xd18);
    return result & 1;
}
