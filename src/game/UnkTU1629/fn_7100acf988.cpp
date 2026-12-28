// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU1629.h"
#include "base/UnkPooledStrId.h"

struct Unk0_7100acf988 {
    u32 field_0x0;  // 0x0
    u32 field_0x4;  // 0x4
    base::UnkPooledStrId<g_string_pool> field_0x8;  // 0x8
    u8 field_0x10;  // 0x10
    void* field_0x18;  // 0x18
    base::global::CRntVector<Unk0_7100acf988*> field_0x20;  // 0x20
    base::global::CRntVector<base::UnkPooledStrId<g_string_pool>> field_0x48;  // 0x48
    void* field_0x70;  // 0x70
    u8 field_0x78;  // 0x78
};

void fn_7100acf988(void* self, void* other) {
    using UnkId = base::UnkPooledStrId<g_string_pool>;
    using UnkLinks = base::global::CRntVector<Unk0_7100acf988*>;
    using UnkIds = base::global::CRntVector<UnkId>;
    Unk0_7100acf988* dst = static_cast<Unk0_7100acf988*>(self);
    Unk0_7100acf988* src = static_cast<Unk0_7100acf988*>(other);
    dst->field_0x0 = src->field_0x0;
    dst->field_0x4 = src->field_0x4;
    new (&dst->field_0x8) UnkId(static_cast<UnkId&&>(src->field_0x8));
    dst->field_0x10 = src->field_0x10;
    dst->field_0x18 = src->field_0x18;
    new (&dst->field_0x20) UnkLinks(0xf);
    new (&dst->field_0x48) UnkIds(static_cast<UnkIds&&>(src->field_0x48));
    dst->field_0x70 = nullptr;
    dst->field_0x78 = src->field_0x78;
    // The linked nodes point at the other node: point them at this one.
    if (src->field_0x70) {
        for (Unk0_7100acf988* node : src->field_0x20) {
            for (u32 i = 0; i < node->field_0x20.count; ++i) {
                if (node->field_0x20.data[i] == src) {
                    node->field_0x20.data[i] = dst;
                    break;
                }
            }
        }
    }
    dst->field_0x20 = static_cast<UnkLinks&&>(src->field_0x20);
    dst->field_0x70 = src->field_0x70;
    src->field_0x18 = nullptr;
    src->field_0x70 = nullptr;
}
