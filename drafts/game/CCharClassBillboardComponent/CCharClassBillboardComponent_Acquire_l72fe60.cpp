// CCharClassBillboardComponent's unit (tools/tu_map.py unit 1154): takes a billboard item out of the pool, the
// newest one already loaded with `path` at a usable level, else the last one reloaded with `path`, moves it to
// the active list and switches its toggle on. Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedClass.h"
#include "base/reflection/UnkReflCast.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU272.h"
#include "reflected/base/res/CRes.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkBillboardSettings_l72fe60 {
    u8 pad_0x0[0x1dc];
    u32 min_level;  // 0x1dc
};

struct UnkBillboardItem_l72fe60 {
    u8 pad_0x0[0x8];
    base::core::CAsset* asset;  // 0x8
    u8 pad_0x10[0x128 - 0x10];
    UnkBillboardSettings_l72fe60* settings;  // 0x128
};
static_assert(__builtin_offsetof(UnkBillboardItem_l72fe60, settings) == 0x128, "layout");

// The resource's path, after the reflected base's header.
struct UnkPathedRes_l72fe60 {
    u8 pad_0x0[0x10];
    CFilePathStrId path;  // 0x10
};

struct UnkBillboardComponent_l72fe60 {
    u8 pad_0x0[0xe0];
    base::global::CRntVector<UnkBillboardItem_l72fe60*> pool;    // 0xe0
    base::global::CRntVector<UnkBillboardItem_l72fe60*> active;  // 0x108
};
static_assert(__builtin_offsetof(UnkBillboardComponent_l72fe60, active) == 0x108, "layout");

UnkBillboardItem_l72fe60*& fn_7100730194(base::global::CRntVector<UnkBillboardItem_l72fe60*>* v, u32 index);
// Resolves `path` into `out` (the same unit; it does not read its first argument).
void fn_710072fb50(UnkNoArg, UnkBillboardItem_l72fe60** out, const CFilePathStrId* path);
void fn_71001f32b0(UnkToggle* self, bool on);

UnkBillboardItem_l72fe60* fn_710072fe60(UnkBillboardComponent_l72fe60* self, u32 level, const CFilePathStrId* path) {
    UnkBillboardItem_l72fe60* item = nullptr;
    if (self->pool.count != 0) {
        for (u32 i = self->pool.count - 1; i != 0xffffffff; --i) {
            UnkBillboardItem_l72fe60* candidate = fn_7100730194(&self->pool, i);
            base::core::CAsset* asset = candidate->asset;
            base::res::CRes* res =
                fn_710009d50c(&base::reflection::ClassOf(asset), base::res::CRes::refl_GetClass())
                    ? static_cast<base::res::CRes*>(asset)
                    : nullptr;
            if (reinterpret_cast<UnkPathedRes_l72fe60*>(res)->path.data == path->data) {
                u32 min_level = candidate->settings->min_level;
                if (min_level == 0 || min_level >= level) {
                    item = candidate;
                    break;
                }
            }
        }
        if (item) {
            self->pool.Remove(item);
            self->active.PushBack(item);
        } else {
            item = self->pool.end()[-1];
            self->pool.Remove(item);
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(item), 0);
            fn_710072fb50(UnkNoArg(), &item, path);
            self->active.PushBack(item);
        }
        UnkToggle* toggle = reinterpret_cast<UnkToggle*>(reinterpret_cast<char*>(item) + 0x18);
        fn_71001f32b0(toggle, true);
        fn_71001f3224(toggle, true);
    }
    return item;
}
