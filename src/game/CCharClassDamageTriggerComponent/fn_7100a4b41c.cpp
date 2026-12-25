// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassAIComponent.h"

using base::reflection::UnkReflValue;

struct UnkDamageTrigger_7100a4b41c {
    u8 pad_0x0[0x98];
    base::global::CStrId field_0x98;  // 0x98
    u32 field_0xa0;                   // 0xa0

    // Sets the id and the value fn_7100414070 reads from its text.
    void SetField0x98(const base::global::CStrId& id) {
        field_0x98 = id;
        field_0xa0 = fn_7100414070(id.Text());
    }
};

struct UnkInstance_7100a4b41c {
    u8 pad_0x0[8];
    UnkDamageTrigger_7100a4b41c* field_0x8;  // 0x8
};

// A reflected setter of the id at +0x98 of the object. It returns the empty value.
UnkReflValue fn_7100a4b41c(void*, UnkInstance_7100a4b41c* instance, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    instance->field_0x8->SetField0x98(
        *(arg->type ? base::reflection::refl_ArgValue<base::global::CStrId>(arg) : nullptr));
    return base::reflection::refl_EmptyValue();
}
