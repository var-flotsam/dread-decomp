// msapi::material::SAlpha: loads the texture of each entry whose path ends with the texture
// extension, and gives the other entries an index into a list of ids. Names and layouts are placeholders.
#include "base/UnkCloneRecords.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBuiltId.h"
#include "game/UnkTU239.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

bool CRntString_EndsWith(const base::global::CRntString* self, const char* suffix);
struct UnkGraphicsSystem;
void* fn_71001d086c(UnkGraphicsSystem* self, const CStrId* key);
struct UnkGlobal_710b372a98;
extern UnkGlobal_710b372a98* g_unk_710b372a98;

struct UnkAlphaEntry {
    u8 pad_0x0[0x28];
    CFilePathStrId path;  // 0x28
    u8 pad_0x30[0x48];
    u64 field_0x78;  // the texture's address, or an index into the owner's ids
    UnkResRef texture;  // 0x80
};
static_assert(sizeof(UnkAlphaEntry) == 0x88, "UnkAlphaEntry layout");

struct UnkAlphaEntries {
    UnkAlphaEntry* data;
    u32 count;
};

struct UnkAlphaOwner {
    u8 pad_0x0[0x3a8];
    base::UnkStrIdVec ids;  // 0x3a8
};

struct UnkMovedId {
    union {
        CStrId id;
    };
    explicit UnkMovedId(const base::global::CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkMovedId() {}
};

static inline const CStrId& ErrorId() {
    static CStrId id("ERROR", true);
    return id;
}

void fn_71001a836c(UnkAlphaOwner* self, UnkAlphaEntries* entries) {
    for (UnkAlphaEntry* e = entries->data; e != entries->data + entries->count; ++e) {
        if (e->texture.ptr || e->field_0x78 || e->path.data == &g_file_path_pool->empty)
            continue;
        ++e->path.data->reads;
        if (CRntString_EndsWith(&e->path.data->string, g_unk_716e4540f8.extensions.data[0].Text())) {
            UnkResRegistry* registry = g_unk_7101d472f8;
            UnkResKey key(g_unk_716e4540f8.name, e->path);
            UnkResKey found = fn_71000ea448(registry, &key, nullptr);
            if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
                e->texture = fn_71000ead80(registry, &found, 0x35, nullptr);
                if (e->texture.ptr)
                    e->field_0x78 = reinterpret_cast<u64>(fn_71001b363c(reinterpret_cast<UnkCountedObject259*>(e->texture.ptr)));
            }
        } else {
            ++e->path.data->reads;
            // Built out of line and moved into the list, so nothing is left to release.
            UnkMovedId moved(e->path.data->string);
            CStrId& built = moved.id;
            base::UnkStrIdVec& ids = self->ids;
            u32 n = ids.count;
            u32 capacity = ids.capacity;
            if (capacity <= n && ids.step != 0)
                capacity = (n / ids.step + 1) * ids.step;
            if ((s32)n >= (s32)capacity)
                for (;;) {
                }
            ids.Reserve(capacity);
            ids.data[ids.count].data = built.data;
            built.data = &g_string_pool->empty;
            n = ++ids.count;
            e->field_0x78 = n;
            if (n == 0)
                e->field_0x78 = reinterpret_cast<u64>(
                    fn_71001d086c(reinterpret_cast<UnkGraphicsSystem*>(g_unk_710b372a98), &ErrorId()));
        }
    }
}
