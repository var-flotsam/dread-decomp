// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassAIComponent.h"

using base::reflection::UnkReflValue;

struct UnkOwner_710084dbc4 {
    u8 pad_0x0[0x2c];
    u32 field_0x2c;                   // 0x2c
    base::global::CStrId field_0x30;  // 0x30

    // Sets the id and the value fn_7100414070 reads from its text.
    void SetField0x30(const base::global::CStrId& id) {
        field_0x30 = id;
        field_0x2c = fn_7100414070(id.Text());
    }
};

struct UnkInstance_710084dbc4 {
    u8 pad_0x0[8];
    UnkOwner_710084dbc4* field_0x8;  // 0x8
};

// A reflected setter of the id at +0x30 of the object. It returns the empty value.
UnkReflValue fn_710084dbc4(void*, UnkInstance_710084dbc4* instance, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    instance->field_0x8->SetField0x30(
        *(arg->type ? base::reflection::refl_ArgValue<base::global::CStrId>(arg) : nullptr));
    return base::reflection::refl_EmptyValue();
}
