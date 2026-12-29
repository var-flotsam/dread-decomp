// CCutsceneComponent's unit (tools/tu_map.py unit 1208): a reflected function's invoker (fn_71007ae4e8) that passes
// two u32 arguments and a bool with the object at +8 to fn_71007a8724 and answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCutsceneComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

void CCutsceneComponent_SetEntryFlagAtCurrentListIndex(void* self, u32 a, u32 b, bool flag);

static inline void* ArgPtr_A5_b69(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue CCutsceneComponent_InvokeOnExtraActorVisibilityPerTakeChanged(void* data, void* object,
                                                                           base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    void* self = static_cast<UnkReflTypedPtr*>(object)->ptr;
    u32 x = *static_cast<const u32*>(ArgPtr_A5_b69(&a[0]));
    u32 y = *static_cast<const u32*>(ArgPtr_A5_b69(&a[1]));
    bool flag = *static_cast<const bool*>(ArgPtr_A5_b69(&a[2]));
    CCutsceneComponent_SetEntryFlagAtCurrentListIndex(self, x, y, flag);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// fn_71007ae2bc: finds the 0x88-byte entry (array at +0xd0 of the object at +8) whose id at +0x30 is the first
// argument's and passes its index and the two flag arguments (normalised) to fn_71007a95f8.
struct UnkElem_0x88;

struct UnkCutsceneOwner_A5_b69 {
    u8 pad_0x0[0xd0];
    base::global::CRntVector<UnkElem_0x88> entries;
};

static inline void* ArgPtrOrNull_A5_b69(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

struct UnkElemView_A5_b69 {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // 0x30
};

UnkReflValue CCutsceneComponent_InvokeSetExtraActorStatus(void* data, void* object,
                                                         base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    UnkCutsceneOwner_A5_b69* self = static_cast<UnkCutsceneOwner_A5_b69*>(static_cast<UnkReflTypedPtr*>(object)->ptr);
    const u64* id = static_cast<const u64*>(ArgPtrOrNull_A5_b69(&a[0]));
    u8 first = *static_cast<const u8*>(ArgPtr_A5_b69(&a[1]));
    u8 second = *static_cast<const u8*>(ArgPtr_A5_b69(&a[2]));
    for (u32 i = 0; i < self->entries.count; ++i) {
        UnkElemView_A5_b69& e = reinterpret_cast<UnkElemView_A5_b69&>(fn_71007a6b58(&self->entries, i));
        if (e.field_0x30 == *id) {
            bool b = second;
            bool a = first;
            fn_71007a95f8(self, i, a, a, b);
            break;
        }
    }
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
