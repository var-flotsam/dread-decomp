// Unit 40: drops the lookup table a holder keeps, loads the one at `path` and keeps its name.
// Names and layouts are placeholders.
#include "base/UnkResKey.h"
#include "base/reflection/UnkReflCast.h"
#include "base/res/CRes.h"  // g_unk_7101d67758: the lookup tables' resource type
#include "reflected/base/res/CRes.h"
#include "types.h"

using base::global::CFilePathStrId;

// The name a loaded table reports: its length (unaligned at +7) and its characters after it.
struct __attribute__((packed)) UnkLutName {
    u8 pad_0x0[0x7];
    u32 length;  // 0x7
    char text[1];  // 0xb
};

// The object a lookup table keeps at +0x58.
struct UnkLutData {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const UnkLutName* vf_0x28();  // the table's name
};

struct UnkLutHolder {
    const char* name;  // 0x0
    u32 name_length;  // 0x8
    UnkResRef lut;  // 0x10
};

// Makes `self` hold what `other` holds.
static inline void Assign(UnkResRef* self, const UnkResRef& other) {
    base::core::CAsset* p = other.ptr;
    if (self->ptr != p) {
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = self->ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        self->ptr = p;
    }
}

// The path id its caller builds (a CFilePathStrId).
struct UnkPathId_la721e0;

void fn_7100065fe8(void* handle, const UnkPathId_la721e0* path_id) {
    UnkLutHolder* self = static_cast<UnkLutHolder*>(handle);
    const CFilePathStrId& path = *reinterpret_cast<const CFilePathStrId*>(path_id);
    if (base::core::CAsset* old = self->lut.ptr) {
        if (--old->ref_count == 0)
            fn_710001737c(old);
        self->lut.ptr = nullptr;
        self->name = nullptr;
        self->name_length = 0;
    }
    UnkResKey key(g_unk_7101d67758.name, path);
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
        Assign(&self->lut, fn_71000ead80(g_unk_7101d472f8, &found, 1, nullptr));
        if (base::core::CAsset* asset = self->lut.ptr) {
            base::res::CRes* res =
                fn_710009d50c(&base::reflection::ClassOf(asset), base::res::CRes::refl_GetClass())
                    ? static_cast<base::res::CRes*>(asset)
                    : nullptr;
            UnkLutData* data = *reinterpret_cast<UnkLutData* const*>(res->pad_0x58);
            const UnkLutName* lut_name = data->vf_0x28();
            self->name_length = lut_name->length;
            self->name = lut_name->text;
        }
    }
}
