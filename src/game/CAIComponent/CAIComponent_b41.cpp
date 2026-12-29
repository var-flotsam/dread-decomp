// CAIComponent unit (tools/tu_map.py, the name from reflection): reflected functions that add a
// string id to the id lists of the object at 8. The lists are 0x44-byte records from +0x13e4 (a
// count, then up to eight ids, 4-byte aligned), their number at +0x13e0. fn_7101115758 takes a list
// index and an id: when the object at +0x1610 has more than that many entries (fn_7100413fe0) and
// fn_7100912674 accepts the id, the lists up to the index are created empty and the id is appended to
// that list. fn_71011158f8 appends its id to the fourth list. Both return an empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassAIComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

typedef CStrId __attribute__((aligned(4))) UnkStrIdA4_b41a3;

struct UnkIdList_b41a3 {
    u32 count;
    UnkStrIdA4_b41a3 ids[8];
};
static_assert(sizeof(UnkIdList_b41a3) == 0x44, "UnkIdList_b41a3 layout");

struct UnkAIIdLists_b41a3 {
    u8 pad_0x0[0x13e0];
    u32 list_count;
    UnkIdList_b41a3 lists[8];
    u8 pad_0x1604[0xc];
    void* field_0x1610;
};

void* CLogicPathComponent_FindById(const CStrId* id);

static inline void Append_b41a3(UnkIdList_b41a3* list, const CStrId* id) {
    new (&list->ids[list->count]) CStrId(*id);
    ++list->count;
}

UnkReflValue CAIComponent_InvokeAddPresetLogicPath(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    auto* target = static_cast<UnkAIIdLists_b41a3*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    u32 index = *base::reflection::refl_ArgValue<u32>(&a[0]);
    const CStrId* id;
    if (!a[1].type)
        id = nullptr;
    else if (a[1].by_reference == 1 || a[1].type->m_size > 8)
        id = static_cast<const CStrId*>(a[1].data);
    else
        id = reinterpret_cast<const CStrId*>(&a[1]);
    void* entries = target->field_0x1610;
    if (entries && fn_7100413fe0(entries) > static_cast<s32>(index) && CLogicPathComponent_FindById(id)) {
        u32 n = index + 1;
        if (n > target->list_count) {
            for (u64 i = target->list_count; i < n; ++i)
                target->lists[i].count = 0;
            target->list_count = n;
        }
        Append_b41a3(&target->lists[index], id);
    }
    return base::reflection::refl_EmptyValue();
}

UnkReflValue fn_71011158f8(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    auto* target = static_cast<UnkAIIdLists_b41a3*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    const CStrId* id;
    if (!a->type)
        id = nullptr;
    else if (a->by_reference == 1 || a->type->m_size > 8)
        id = static_cast<const CStrId*>(a->data);
    else
        id = reinterpret_cast<const CStrId*>(a);
    if (CLogicPathComponent_FindById(id))
        Append_b41a3(&target->lists[3], id);
    return base::reflection::refl_EmptyValue();
}
