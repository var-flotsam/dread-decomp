// CCharClassWeaponMovement unit (tools/tu_map.py, the name from reflection): a reflected setter of
// the string id at +0xd8 of the object at 8; it bumps the new name's use count and caches the kind
// fn_7100d4bc00 finds for its text at +0xe0, and returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkStrIdText_b40a3.h"
#include "game/UnkTU2507.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::UnkReflValue;

struct UnkWeaponMovement_b40a3 {
    u8 pad_0x0[0xd8];
    CStrId name;
    u32 kind;
};

UnkReflValue fn_7100ab3bf8(void*, char* obj, UnkReflValue* const* args) {
    auto* target =
        static_cast<UnkWeaponMovement_b40a3*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    target->name = *base::reflection::refl_ArgValue<CStrId>(args[0]);
    ++reinterpret_cast<UnkStrIdText_b40a3*>(target->name.data)->field_0x44;
    target->kind = fn_7100d4bc00(&reinterpret_cast<UnkStrIdText_b40a3*>(target->name.data)->str);
    return base::reflection::refl_EmptyValue();
}
