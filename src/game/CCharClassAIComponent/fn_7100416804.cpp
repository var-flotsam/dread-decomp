// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassAIComponent.h"

using base::reflection::UnkReflValue;

struct UnkComponent_7100416804 {
    u8 pad_0x0[0x448];
    base::global::CStrId field_0x448;  // 0x448
    u8 pad_0x450[4];
    u32 field_0x454;  // 0x454

    // Sets the id and the value fn_7100414070 reads from its text.
    void SetField0x448(const base::global::CStrId& id) {
        field_0x448 = id;
        field_0x454 = fn_7100414070(id.Text());
    }
};

struct UnkObject_7100416804 {
    u8 pad_0x0[8];
    UnkComponent_7100416804* field_0x8;  // 0x8
};

// A reflected setter of the id at +0x448 of the object. It returns the empty value.
UnkReflValue fn_7100416804(void*, UnkObject_7100416804* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    obj->field_0x8->SetField0x448(
        *(arg->type ? base::reflection::refl_ArgValue<base::global::CStrId>(arg) : nullptr));
    return base::reflection::refl_EmptyValue();
}
