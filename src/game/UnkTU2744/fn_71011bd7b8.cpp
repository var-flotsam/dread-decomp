// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU138.h"
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/UnkPooledStrId.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkHolder_b0187a;

void fn_7100147d9c(UnkTaggedWidgetObject* self, UnkWidgetArg* arg);
bool fn_71011bd900(UnkResHolder2* self, const base::global::CFilePathStrId& path);

struct Unk1_71011bd7b8 {
    UnkTaggedWidgetObject* field_0x0;  // 0x0
    UnkTaggedWidgetObject* field_0x8;  // 0x8
    Unk1_71011bd7b8* field_0x10;  // 0x10
    Unk1_71011bd7b8* field_0x18;  // 0x18
    Unk1_71011bd7b8* field_0x20;  // 0x20
};

struct UnkGuiObjectMap_71011bd7b8 {
    base::IAllocator* field_0x0;  // 0x0: the allocator the map takes its nodes from
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    Unk1_71011bd7b8** field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
    u8 pad_0x20[0x18];
    Unk1_71011bd7b8* field_0x38;  // 0x38
    Unk1_71011bd7b8* field_0x40;  // 0x40
};

UnkTaggedWidgetObject* fn_71011bd7b8(UnkGuiObjectMap_71011bd7b8* self, const base::global::CFilePathStrId& path,
                                     UnkTaggedWidgetObject** out, UnkWidgetArg* arg) {
    UnkTaggedWidgetObject* result = nullptr;
    UnkTaggedWidgetObject* obj = static_cast<UnkTaggedWidgetObject*>(AllocateObject(0x130, 0x38));
    fn_7100147d9c(obj, arg);
    if (obj) {
        if (path.data != &g_file_path_pool->empty) {
            if (!fn_71011bd900(reinterpret_cast<UnkResHolder2*>(obj), path)) {
                fn_7100147df4(reinterpret_cast<UnkHolder_b0187a*>(obj));
                fn_7100083c00(obj);
                return nullptr;
            }
        }

        // The object is kept in the map under its own address.
        Unk1_71011bd7b8** bucket =
            self->field_0x18 ? static_cast<u32>(reinterpret_cast<u64>(obj)) % self->field_0x1c + self->field_0x10 : nullptr;
        Unk1_71011bd7b8* old = *bucket;
        Unk1_71011bd7b8* node =
            static_cast<Unk1_71011bd7b8*>(self->field_0x0->Allocate(0x28, 8, self->field_0x8));
        if (node) {
            node->field_0x0 = obj;
            node->field_0x8 = obj;
            node->field_0x10 = nullptr;
            node->field_0x18 = nullptr;
            node->field_0x20 = nullptr;
        }
        node->field_0x20 = old;
        *bucket = node;
        if (!self->field_0x40) {
            self->field_0x40 = node;
        } else if (self->field_0x38) {
            node->field_0x18 = self->field_0x38;
            self->field_0x38->field_0x10 = node;
        }
        self->field_0x38 = node;
        ++self->field_0xc;
        result = obj;
    }
    if (out)
        *out = obj;
    return result;
}
