// tools/tu_map.py unit 134: binds the link at +0x168 to what a source's virtual returns, once, and
// records a flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU32.h"
#include "types.h"

struct UnkLinkTarget127_b66a1;

struct UnkLinkSource134_l147454 {
    void** vtable;
};

struct UnkLinkOwner134_l147454 {
    u8 pad_0x0[0x168];
    UnkLinkTarget127_b66a1* bound;  // 0x168
    void* field_0x170;
    u8 pad_0x178[0x236 - 0x178];
    u8 flag;  // 0x236
};

void fn_7100147454(UnkLinkOwner134_l147454* self, UnkLinkSource134_l147454* source, void* extra, u8 flag, u32 mode) {
    if (self->bound == nullptr) {
        if (self->field_0x170 == nullptr && source != nullptr) {
            typedef UnkLinkTarget127_b66a1* (*Fn)(UnkLinkSource134_l147454*);
            UnkLinkTarget127_b66a1* target = reinterpret_cast<Fn>(source->vtable[0x20 / 8])(source);
            self->flag = flag & 1;
            fn_710002589c(&self->bound, target, mode, extra);
        }
    }
}
