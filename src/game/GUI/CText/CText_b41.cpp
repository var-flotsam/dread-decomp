// GUI::CText unit (tools/tu_map.py, the name from reflection): a reflected function of the text at 8
// (registered by fn_7100b863ec) that takes an int, formats it as decimal UTF-32 text and passes that
// text to fn_7100b868b0; returns an empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <wchar.h>

#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/GUI/CText.h"
#include "game/UnkNumberText_b41a3.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue fn_7100b874cc(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    s32 value = *base::reflection::refl_ArgValue<s32>(a);
    {
        wchar_t buf[16];
        swprintf(buf, 16, L"%d", value);
        UnkNumberText_b41a3 text;
        fn_7100066a50(&text, reinterpret_cast<const char32_t*>(buf));
        fn_7100b868b0(target, &text);
        fn_7100066e44(&text);
    }
    return base::reflection::refl_EmptyValue();
}
