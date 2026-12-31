// CUsableComponent's unit (tools/tu_map.py): unless the usable is already marked used (+0xf8), reads
// the flag stored under the unit's property g_unk_7172753198 in the blackboard section its vf_0x2d8
// names; when found, copies it to +0xf8 and +0x538, and while it is clear sends the owner's (+0x30)
// sub-object at +0x220 the hash at +0x30 of the record +0x150 of +0x500.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CUsableComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

struct UnkUsableOwner_la9eff4 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkUsableIdRecord_la9eff4 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkUsableIdHolder_la9eff4 {
    u8 pad_0x0[0x150];
    UnkUsableIdRecord_la9eff4* record;
};

struct UnkUsable_la9eff4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkUsableOwner_la9eff4* owner;  // 0x30
    u8 pad_0x38[0xc0];
    bool field_0xf8;
    u8 pad_0xf9[0x3d7];
    UnkStrIdTable properties;  // 0x4d0
    u8 pad_0x4f8[8];
    UnkUsableIdHolder_la9eff4* field_0x500;
    u8 pad_0x508[0x30];
    bool field_0x538;

    // The blackboard section the usable's flags are stored in.
    CStrId SectionId() { return reinterpret_cast<CStrId (*)(UnkUsable_la9eff4*)>(vtable[0x2d8 / 8])(this); }
};

static_assert(__builtin_offsetof(UnkUsable_la9eff4, properties) == 0x4d0, "UnkUsable_la9eff4 layout");
static_assert(__builtin_offsetof(UnkUsable_la9eff4, field_0x500) == 0x500, "UnkUsable_la9eff4 layout");
static_assert(__builtin_offsetof(UnkUsable_la9eff4, field_0x538) == 0x538, "UnkUsable_la9eff4 layout");

// The value table's entry for `name` (the slot past the last one when it has none).
static inline UnkStrIdTableValue* FindValue(UnkStrIdTable* table, const UnkPropertyName& name) {
    u64 index = 0;
    u32 count = table->count;
    if (count) {
        CStrId* keys = table->keys;
        for (; index != count; ++index) {
            if (keys[index].data == name.data)
                break;
        }
    }
    // An empty barrier: with it the index outlives the send's target when registers are given out, as in the original.
    asm("" : "+r"(index));
    return &table->values[index];
}

// Reads the flag `name` of the section `section_id` into `out`; false when either is missing.
static inline bool ReadFlag(CBlackboard* blackboard, const CStrId& section_id, const CStrId* name, bool* out) {
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
        return fn_710006d11c(section, name, out);
    return false;
}

// CLEANUP(steering): barrier: keeps the target of the action send in a register across the layer mask's guard calls
void fn_7100a9eff4(UnkMapAcquisition_la8593c* usable, CBlackboard* blackboard) {
    UnkUsable_la9eff4* self = reinterpret_cast<UnkUsable_la9eff4*>(usable);
    if (self->field_0xf8)
        return;
    bool flag = false;
    UnkProperty* property = reinterpret_cast<UnkProperty*>(g_unk_7172753198);
    if (ReadFlag(blackboard, self->SectionId(), &FindValue(&self->properties, property->name)->id, &flag)) {
        self->field_0xf8 = flag;
        self->field_0x538 = flag;
    }
    if (!flag) {
        void* target = self->owner->field_0x220;
        u64 hash = self->field_0x500->record->hash;
        UnkSendAction(target, hash, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    }
}
