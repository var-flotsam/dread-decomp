// CTriggerComponent unit (tools/tu_map.py): a reflected setter of a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CTriggerComponent.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkTriggerRange_ovb0067 {
    s32 first;
    s32 second;
};

struct UnkTriggerTunable_ovb0067 {
    u8 pad_0x0[0x24];
    UnkTriggerRange_ovb0067 field_0x24;
    UnkTriggerRange_ovb0067 field_0x2c;
};

struct UnkTriggerRangeTarget_ovb0067 {
    u8 pad_0x0[0x40];
    UnkTriggerRange_ovb0067 range;  // 0x40
    u8 pad_0x48;
    bool has_range;  // 0x49
    u8 pad_0x4a[0x3d6];
    CStrId field_0x420;
};

struct UnkTriggerIdHash_ovb0067 {
    u8 pad_0x0[0x30];
    u64 hash;
};

static inline const UnkTriggerTunable_ovb0067* Tunable() {
    return reinterpret_cast<const UnkTriggerTunable_ovb0067*>(&g_tunable_trigger_component);
}

static inline void SetRange(UnkTriggerRangeTarget_ovb0067* target, const UnkTriggerRange_ovb0067& range) {
    s32 first = range.first;
    s32 second = range.second;
    target->range.first = first;
    target->range.second = second;
    target->has_range = first != -1 || second != -1;
}

// A reflected function of the unit: sets the string id at +0x420 of the object at 8 of the reflected
// object from the argument and, for two known ids (by their CRC64), takes one of two ranges of the
// unit's tunable (g_tunable_trigger_component) into +0x40, with +0x49 telling whether it is set. It returns an
// empty reflected value.
UnkReflValue fn_7100a647d4(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target = static_cast<UnkTriggerRangeTarget_ovb0067*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    const void* in = arg;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        in = arg->data;
    target->field_0x420 = *static_cast<const CStrId*>(in);
    base::global::StringPoolEntry* id = target->field_0x420.data;
    if (id != &g_string_pool->empty) {
        u64 hash = reinterpret_cast<UnkTriggerIdHash_ovb0067*>(id)->hash;
        if (hash == 0x56c03b185c54c35eull)
            SetRange(target, Tunable()->field_0x24);
        else if (hash == 0x7a70c1b8ca7d7c7aull)
            SetRange(target, Tunable()->field_0x2c);
    }
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
