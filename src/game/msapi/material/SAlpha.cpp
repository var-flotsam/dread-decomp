// From unit 229 of tools/tu_map.py (0x71001a12f4-0x71001a9f3c, msapi::material::SAlpha and the
// unit's other material types): reading an array of named value blocks from a file. Each element
// (vtable unk_7101a1e4d8, destructors fn_71001a98dc and fn_71001a9978 in
// src/base/file/nx/CDeviceNX/fn_710002ddc0.cpp) has a string id at 8, a byte at 0x10, a count at 0x14 and an
// allocator-owned block of that many 4-byte values at 0x30. Holds fn_71001a6f54.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/UnkNoArg.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/UnkMaterialValuesData.h"
#include "game/UnkTU56.h"
#include "game/msapi/material/SAlpha.h"
#include "types.h"
#include "game/UnkMaterialValuesVector.h"
#include "reflected/msapi/material/SAlpha.h"
#include "reflected/msapi/material/SBlend.h"
#include "reflected/msapi/material/SCull.h"
#include "reflected/msapi/material/SDepth.h"
#include "reflected/msapi/material/SFill.h"
#include "reflected/msapi/material/SStencil.h"

using base::global::CRntFile;
using base::global::CStrId;

// The element's vtable (reached through the GOT); its slot 1 is the complete destructor.

static_assert(sizeof(UnkMaterialValues) == 0x38, "UnkMaterialValues placeholder layout");

// A string id built in place to be moved into an element (so never destroyed).
struct UnkMovedId {
    union {
        CStrId id;
    };

    explicit UnkMovedId(const char* str) { new (&id) CStrId(str, true); }
    ~UnkMovedId() {}
};

// Reads `size` bytes (fn_710007c714 with one element).
// The next string, in place (src/game_s7/UnkPropS7.h).

// Reads the element count, then each element: its name, the byte, the count and the values.
void fn_71001a6f54(void*, CRntFile* file, void*, UnkMaterialValuesVector* values) {
    const char* name;
    s32 n = 0;
    fn_710007c70c(file, &n, 4);
    values->Reserve(n);
    for (s32 i = 0; i < n; ++i) {
        fn_71001a9bd0(values, values->count + 1);
        UnkMaterialValues* e = values->Back();
        CRntFile_ReadCString(file, &name);
        CRntFile_Read(file, &e->d.field_0x10, 1, 1);
        CRntFile_Read(file, &e->d.field_0x14, 4, 1);
        e->id = static_cast<CStrId&&>(UnkMovedId(name).id);
        u64 size = (u64)e->d.field_0x14 * 4;
        void* p = GetDefaultAllocator()->Allocate(size, 8, 0x35);
        e->d.field_0x30 = p;
        fn_710007c70c(file, p, size);
    }
}

// ---- fn_71001a6644: reading a material ----

// A pass of the material (0x60 bytes, vtable unk_7101a1e358 over the base fn_7100023838 builds): its
// named value blocks at 0x10 and a second array at 0x38.
struct UnkMaterialPass {
    char* vtable;
    u64 field_0x8;
    UnkMaterialValuesVector values;      // 0x10
    base::global::CRntVector<u64> field_0x38;
};
static_assert(sizeof(UnkMaterialPass) == 0x60, "UnkMaterialPass placeholder layout");
extern char unk_7101a1e358[];

// The material as this reads it: the header blocks read in place and their copies, the values at
// 0x330, the passes at 0x358 and the ids at 0x3a8 that are emptied after the read.
struct UnkMaterial {
    u8 pad_0x0[0x18];
    u32 field_0x18;
    u8 pad_0x1c[0xc];
    msapi::material::SBlend field_0x28;
    msapi::material::SCull field_0x40;
    msapi::material::SStencil field_0x50;
    msapi::material::SAlpha field_0x78;
    msapi::material::SFill field_0x90;
    msapi::material::SDepth field_0xa0;
    msapi::material::SBlend field_0xb8;
    msapi::material::SCull field_0xd0;
    msapi::material::SStencil field_0xe0;
    msapi::material::SAlpha field_0x108;
    msapi::material::SFill field_0x120;
    msapi::material::SDepth field_0x130;
    u32 field_0x148;
    u8 pad_0x14c[0xa4];
    UnkMaterialValues* field_0x1f0[10];
    u8 pad_0x240[0xa0];
    UnkMaterialValues* field_0x2e0[10];
    UnkMaterialValuesVector field_0x330;
    base::global::CRntVector<UnkMaterialPass> passes;
    u8 pad_0x380[0x28];
    base::global::CRntVector<CStrId> ids;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkMaterial, ids) == 0x3a8, "UnkMaterial placeholder layout");

// The unit's readers: a block at `dst` (the first argument is not read), the material's own fields,
// a pass's second array, and the steps after the passes.
void fn_71001a6b5c(UnkMaterial* self);
void fn_71001a71b8(base::global::CRntVector<UnkMaterialPass>* passes, u32 n);  // Reserve
void fn_71001a7310(UnkMaterial* self, CRntFile* file, base::global::CRntVector<u64>* list);
void fn_71001a7410(UnkMaterial* self);

// Adds a pass and returns it.
static inline UnkMaterialPass& AddPass(base::global::CRntVector<UnkMaterialPass>* passes) {
    const u32 n = passes->count + 1;
    fn_71001a71b8(passes, n);
    for (u32 k = passes->count; k < n; ++k) {
        UnkMaterialPass* p = &passes->data[k];
        fn_7100023838(p);
        p->vtable = unk_7101a1e358 + 0x10;
        new (&p->values) base::global::CRntVector<UnkMaterialValues>(0x35);
        new (&p->field_0x38) base::global::CRntVector<u64>(0x35);
    }
    passes->count = n;
    UnkMaterialPass* end = &passes->data[n];
    return n ? end[-1] : *end;
}

// The steps after the read: empties the ids, then runs fn_71001a836c over each pass's second array
// (as fn_71001a76cc does).
static inline void Finish(UnkMaterial* self) {
    for (u64 i = 0; i < self->ids.count; ++i)
        self->ids.data[i].Reset();
    self->ids.count = 0;
    for (UnkMaterialPass* p = self->passes.data; p != self->passes.data + self->passes.count; ++p)
        fn_71001a836c(self, &p->field_0x38);
}

// Reads the material from `file`: its header blocks (copied to their places), its values, then
// each pass with its blocks, values and second array; then empties the ids.
void fn_71001a6644(UnkMaterial* self, CRntFile* file) {
    for (UnkMaterialValues*& block : self->field_0x2e0)
        block = nullptr;
    for (UnkMaterialValues*& block : self->field_0x1f0)
        block = nullptr;
    CRntFile_Seek(file, 8, 0);
    fn_71001a69a0(UnkNoArg(), file, self);
    fn_71001a6b5c(self);
    self->field_0x148 = self->field_0x18;
    fn_71001a69a0(UnkNoArg(), file, &self->field_0xb8);
    fn_71001a69a0(UnkNoArg(), file, &self->field_0xd0);
    fn_71001a69a0(UnkNoArg(), file, &self->field_0xe0);
    fn_71001a69a0(UnkNoArg(), file, &self->field_0x108);
    fn_71001a69a0(UnkNoArg(), file, &self->field_0x120);
    fn_71001a69a0(UnkNoArg(), file, &self->field_0x130);
    self->field_0x28 = self->field_0xb8;
    self->field_0x40 = self->field_0xd0;
    self->field_0x50 = self->field_0xe0;
    self->field_0x78 = self->field_0x108;
    self->field_0x90 = self->field_0x120;
    self->field_0xa0 = self->field_0x130;
    self->field_0x18 = self->field_0x148;
    fn_71001a6f54(nullptr, file, nullptr, &self->field_0x330);
    s32 count = 0;
    CRntFile_Read(file, &count, 4, 1);
    fn_71001a71b8(&self->passes, count);
    for (s32 i = 0; i < count; ++i) {
        UnkMaterialPass* pass = &AddPass(&self->passes);
        fn_71001a69a0(UnkNoArg(), file, pass);
        fn_71001a6f54(nullptr, file, nullptr, &pass->values);
        fn_71001a7310(self, file, &pass->field_0x38);
    }
    fn_71001a7410(self);
    Finish(self);
}
