// Unit 56 (tools/tu_map.py; base::global::CRntFile's neighbours): opens a file through the registry
// with a mode string ("w", "a", "b"); one opened for reading only reads the opened object's contents
// in place, any other is copied into a block of the file's own and the opened object released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/HeapBuffer.h"
#include "base/UnkFileReader.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFileOpener_l07c1ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool vf_0x28(const UnkStrPair_0x10* path, base::HeapBuffer** out, bool binary, u64 size, u32 align,
                         u32 tag);
};

// The file's allocator, taking the default one on first use.
static inline base::IAllocator* Allocator(base::global::CRntFile* file) {
    if (!file->allocator)
        file->allocator = GetDefaultAllocator();
    return file->allocator;
}

bool fn_710007c1ac(UnkFileReader* reader, const UnkStrPair_0x10* path, const base::global::CRntString* mode) {
    base::global::CRntFile* self = &reader->file;
    if (self->borrowed)
        return false;

    self->in_place = !CRntString_Contains(mode, "w") && !CRntString_Contains(mode, "a");
    self->binary = CRntString_Contains(mode, "b");

    UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
    if (!reg) {
        reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(reg);
        g_unk_7101d4b5a0 = reg;
    }
    if (!reinterpret_cast<UnkFileOpener_l07c1ac*>(reg)->vf_0x28(path, &self->buffer, self->binary, 0, 8, 3))
        return false;

    if (self->in_place) {
        self->data = static_cast<u8*>(self->buffer->Contents());
        self->size = self->buffer->Size();
    } else {
        u64 size = self->buffer->Size();
        u8* data;
        if (base::IAllocator* allocator = Allocator(self)) {
            data = static_cast<u8*>(allocator->Allocate(size, self->alloc_align, self->alloc_flags));
            self->data = data;
            if (data) {
                self->size = size;
                self->position = 0;
            }
        } else {
            data = nullptr;
            self->data = nullptr;
        }
        memcpy(data, self->buffer->Contents(), self->buffer->Size());
        if (self->buffer) {
            delete self->buffer;
            self->buffer = nullptr;
        }
        self->in_place = false;
    }
    return true;
}
