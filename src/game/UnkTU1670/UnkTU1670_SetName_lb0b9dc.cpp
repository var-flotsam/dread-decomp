// Unit 1670: sets the object's name (at +0x8) to `name` lower-cased (ASCII).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

#include "../../game_aca57c/UnkBufferString.h"

using base::global::CRntString;

struct UnkNamed_lb0b9dc {
    u8 pad_0x0[0x8];
    CRntString name;  // 0x8
};

using UnkName_lb0b9dc = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// Copies `src` lower-cased (ASCII) into `dst`.
static inline void ToLower(char* dst, const char* src) {
    dst[0] = '\0';
    u32 length = __builtin_strlen(src);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            dst[i] = (u8)(c - 'A') < 26 ? c + ('a' - 'A') : c;
        }
        dst[length] = '\0';
    }
}

void fn_7100b0b9dc(UnkNamed_lb0b9dc* self, CRntString* name) {
    char buffer[0x100];
    ToLower(buffer, name->data);
    UnkName_lb0b9dc lowered(buffer);
    CRntString_Assign(&self->name, lowered.Str());
}
