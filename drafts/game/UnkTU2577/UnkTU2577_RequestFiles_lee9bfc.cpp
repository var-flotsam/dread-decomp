// Unit 2577 (CSubAreaManager): requests the files of the sub-area named `id` that are not loaded yet
// and, when any were, queues the manager's path handler on the file device.
// Names and layouts are placeholders.

#include <new>

#include "base/UnkResPathVec.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkFileRequestArgs.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

bool fn_7100089668(base::file::UnkFileDevice* self, const base::file::UnkPathRequestArgs& args);
u32 fn_7100089a90(char* p0);
void fn_7100ee48ec(struct CSubAreaManager* self);
void fn_7100ee7e74(void* source, UnkResPathVec* out);
struct UnkSubAreaPaths_b49a6;
void fn_7100ef1580(UnkSubAreaPaths_b49a6* self);

// A sub-area's record (0x188 bytes): its name and, at 0x38, what lists its files.
struct UnkSubAreaFileRecord {
    CStrId name;
    u8 pad_0x8[0x30];
    u8 files[0x150];  // 0x38
};
static_assert(sizeof(UnkSubAreaFileRecord) == 0x188, "UnkSubAreaFileRecord placeholder layout");

struct UnkNamedSubArea {
    CStrId name;
};

struct CSubAreaManager {
    u8 pad_0x0[0x388];
    UnkResPathVec loaded;     // 0x388
    bool field_0x3b0;
    u8 pad_0x3b1[7];
    UnkResPathVec requested;  // 0x3b8
    u8 pad_0x3e0[0x10];
    UnkNamedSubArea* current;  // 0x3f0
    u8 pad_0x3f8[0x468];
    UnkSubAreaFileRecord* records;  // 0x860
    u32 record_count;               // 0x868
};
static_assert(__builtin_offsetof(CSubAreaManager, current) == 0x3f0, "CSubAreaManager placeholder layout");
static_assert(__builtin_offsetof(CSubAreaManager, records) == 0x860, "CSubAreaManager placeholder layout");

static inline const CFilePathStrId* Find(const UnkResPathVec& v, const CFilePathStrId& id) {
    const CFilePathStrId* p = v.data;
    for (u64 n = v.count; n != 0; --n, ++p)
        if (p->data == id.data)
            return p;
    return v.data + v.count;
}

// The record of the sub-area named `id` (by its key), or the end of the records.
static inline UnkSubAreaFileRecord* FindRecord(CSubAreaManager* self, const CStrId& id) {
    for (UnkSubAreaFileRecord *r = self->records, *end = r + self->record_count; r != end; ++r)
        if (r->name.data->Key() == id.data->Key())
            return r;
    return &self->records[self->record_count];
}

// Appends a counted copy of `id` (PushBack's growth, including its hang).
static inline void Append(UnkResPathVec* v, const CFilePathStrId& id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)c <= (s32)n)
        for (;;) {
        }
    fn_7100018450(v, c);
    new (&v->data[v->count]) CFilePathStrId(id);
    ++v->count;
}

static inline void Release(UnkResPathVec* v) {
    if (v->data) {
        for (u64 i = 0; i < v->count; ++i)
            v->data[i].~CFilePathStrId();
        v->count = 0;
        v->allocator->Free(v->data);
        v->capacity = 0;
    }
}

void fn_7100ee9bfc(void* self_, const CStrId* id) {
    CSubAreaManager* self = static_cast<CSubAreaManager*>(self_);
    if (self->current && self->current->name.data == id->data)
        return;
    fn_7100ee48ec(self);

    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }

    UnkSubAreaFileRecord* rec = FindRecord(self, *id);
    if (rec == &self->records[self->record_count])
        return;

    UnkResPathVec files(0xf);
    fn_7100ee7e74(rec->files, &files);
    bool any = false;
    for (CFilePathStrId *path = files.data, *end = files.data + files.count; path != end; ++path) {
        if (Find(self->loaded, *path) != self->loaded.data + self->loaded.count)
            continue;
        UnkFileRequestArgs args = {};
        fn_7100089754(device, path, 0, 9, &args);
        Append(&self->requested, *path);
        any = true;
    }
    if (any) {
        self->field_0x3b0 = true;
        base::file::UnkPathRequestArgs args;
        args.field_0x0 = reinterpret_cast<u64>(self);
        args.field_0x8 = reinterpret_cast<u64>(&fn_7100ef1580);
        fn_7100089668(device, args);
        fn_7100089a90(reinterpret_cast<char*>(device));
    }
    Release(&files);
}
