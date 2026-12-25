// Destructor of an unidentified class: releases its string ids, file-path ids and a
// reference-counted object, destroys a member at 0x158, then the subobject at 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// A string id's destructor on the pool `global` points to, inlined (decrement and test in two
// steps).
static inline void ReleaseId(StringPoolEntry*& data, StringPool*& global) {
    if (StringPool* pool = global) {
        if (data && data != &pool->empty) {
            --data->ref_count;
            if (data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = global;
            }
        }
        data = &pool->empty;
    }
}

struct UnkRefCounted_71003cc474 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // destroys the object when the count drops to zero
    s32 ref_count;
};

struct UnkMember_71003cc474 {
    u8 unk_0x0[0x30];
};

struct UnkBase_71003cc474 {
    u8 unk_0x0[0x138];
};

struct UnkStruct_71003cc474 {
    void** vtable;
    UnkBase_71003cc474 base;  // 0x8
    StringPoolEntry* field_0x140;  // CStrId
    u8 unk_0x148[8];
    StringPoolEntry* field_0x150;  // CFilePathStrId
    UnkMember_71003cc474 field_0x158;
    UnkRefCounted_71003cc474* field_0x188;
    u8 unk_0x190[0x20];
    StringPoolEntry* field_0x1b0;  // CStrId
    u8 unk_0x1b8[0x20];
    StringPoolEntry* field_0x1d8;  // CFilePathStrId
};

void fn_71003cc474(UnkStruct_71003cc474* self) {
    self->vtable = &g_unk_7101a2e1e8[2];
    ReleaseId(self->field_0x1d8, g_file_path_pool);
    ReleaseId(self->field_0x1b0, g_string_pool);
    if (UnkRefCounted_71003cc474* p = self->field_0x188) {
        if (--p->ref_count == 0)
            p->vf_0x10();
    }
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(&self->field_0x158));
    ReleaseId(self->field_0x150, g_file_path_pool);
    ReleaseId(self->field_0x140, g_string_pool);
    fn_71008c1558(&self->base);
}
