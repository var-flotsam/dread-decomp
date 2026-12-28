// CKraidAcidBlobsAttack: two identical assignments of a reflected value (fn_71005f1b8c and
// fn_71005f1bc8, the descriptor's slots 0x48 and 0x50): unless it is the source, the base part's 0x20
// bytes at +0x8, the word at +0x28 and the 0x1c bytes at +0x30 are copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CKraidAcidBlobsAttack.h"
#include "types.h"

namespace {
inline void* Assign(CKraidAcidBlobsAttack* self, const CKraidAcidBlobsAttack* other) {
    if (self != other) {
        __builtin_memcpy(&self->owner, &other->owner, 0x20);
        self->kraid_char_class = other->kraid_char_class;
        __builtin_memcpy(&self->kraid_acid_blobs_char_class, &other->kraid_acid_blobs_char_class, 0x1c);
    }
    return self;
}
}  // namespace

void* fn_71005f1b8c(void* dst, const void* src) {
    return Assign(static_cast<CKraidAcidBlobsAttack*>(dst), static_cast<const CKraidAcidBlobsAttack*>(src));
}

void* fn_71005f1bc8(void* dst, const void* src) {
    return Assign(static_cast<CKraidAcidBlobsAttack*>(dst), static_cast<const CKraidAcidBlobsAttack*>(src));
}
