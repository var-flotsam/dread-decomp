// GUI::CHUD unit (tools/tu_map.py, the name from reflection): a reflected function that takes an
// object (a pointer argument, null when it has no type) and looks its id (+0x30) up in the game
// manager (fn_7100debbc8, with the flags g_unk_71727bebb8); the result is unused. Returns an empty
// value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkWeakTarget;

UnkReflValue fn_71011e68e8(void*, char*, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* const* object;
    if (!a->type)
        object = nullptr;
    else if (a->by_reference == 1 || a->type->m_size > 8)
        object = static_cast<char* const*>(a->data);
    else
        object = reinterpret_cast<char* const*>(a);
    UnkGameManager* manager = g_unk_7101d47310;
    u32 flags_value = g_unk_71727bebb8;
    u64 key = *reinterpret_cast<const u64*>(*object + 0x30);
    alignas(8) u32 flags = flags_value;
    fn_7100debbc8(manager, &key, &flags);
    return base::reflection::refl_EmptyValue();
}
