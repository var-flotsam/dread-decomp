// GUI::CSprite (tools/tu_map.py unit 2756): per-frame refresh of a sprite. It hands back a stale render
// object, shows the image's sheet again when the sprite has an image, and otherwise asks the GUI root for
// the render object of the image's lowercased path, then applies the sprite's mode, flag and value to it.
// Names and layouts are placeholders.
#include "../../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2744.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMinimapView;
struct UnkLabelViewport;
struct UnkRecordList215;
extern "C" size_t strlen(const char*);

u32 fn_710019675c(UnkRecordList215* self);
void fn_71011baa38(UnkGuiRoot* root, char* source, UnkLabelViewport** out, s32 frame);

struct UnkStrIdText_l1f9338 {
    u8 pad_0x0[0x44];
    union {
        s32 field_0x44;
    };
};

struct UnkSpriteLayer_l1f9338 {
    u8 pad_0x0[0x181];
    bool flag;
};

struct UnkSpriteView_l1f9338 {
    u8 pad_0x0[0x78];
    UnkSpriteLayer_l1f9338* layer;
    u8 pad_0x80[0x8];
    u32 value;
};

struct UnkSpriteRender_l1f9338 {
    u32 flags;  // bits 12..15: the frame it was made in
    u8 pad_0x4[0x174];
    UnkSpriteView_l1f9338* view;  // 0x178
};

struct UnkSpriteImageSource_l1f9338 {
    u8 pad_0x0[0x18];
    CStrId path;
};

struct UnkSpriteRecord2_l1f9338 {
    u8 pad_0x0[0x80];
    UnkRecordList215* list;
};

struct UnkSpriteRecord_l1f9338 {
    u8 pad_0x0[0x128];
    UnkSpriteRecord2_l1f9338* inner;
};

struct UnkSprite_l1f9338 {
    void** vtable;
    u8 pad_0x8[0x13c];
    s32 field_0x144;
    u8 pad_0x148[0x48];
    UnkSpriteRender_l1f9338* render;  // 0x190
    UnkSpriteRecord_l1f9338* record;  // 0x198
    u32 record_id;                    // 0x1a0
    u8 pad_0x1a4[0x14];
    u32 mode;  // 0x1b8
    u32 value;
    u8 pad_0x1c0[0x8];
    CStrId sheet;  // 0x1c8
    CStrId name;   // 0x1d0
    UnkSpriteImageSource_l1f9338* image;  // 0x1d8
    u32 field_0x1e0;
    u8 pad_0x1e4[0x3];
    bool field_0x1e7;
};
static_assert(__builtin_offsetof(UnkSprite_l1f9338, field_0x1e7) == 0x1e7, "UnkSprite_l1f9338 layout");

inline const u32& AllBits_l1f9338() {
    static u32 s_value = ~base::reflection::refl_GetEnumZero<0x7172a1098c>() & 3;
    return s_value;
}

typedef UnkBufferString<0x100, g_inline_string_256_allocator_vtable> UnkPathText_l1f9338;

// The text with its ASCII capitals made lowercase.
inline UnkPathText_l1f9338 LowerCased_l1f9338(const char* text) {
    char lower[0x100];
    lower[0] = 0;
    u32 length = strlen(text);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = text[i];
            lower[i] = (u8)(c - 'A') < 26 ? c + 0x20 : c;
        }
        lower[length] = 0;
    }
    return UnkPathText_l1f9338(lower);
}

void fn_71011f9338(UnkSprite_l1f9338* self) {
    if (UnkSpriteRender_l1f9338* render = self->render) {
        fn_71011bab80(g_unk_717271e8f8, render, (render->flags >> 12) & 0xf);
        self->render = nullptr;
    }
    if (!self->image) {
        if (self->name.data != &g_string_pool->empty)
            fn_71011f8bdc(reinterpret_cast<UnkGuiDisplayObject*>(self), self->name);
    }
    s32 frame = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self))->frame;
    if (frame == 0x7fffffff)
        return;
    if (!self->record) {
        CStrId& path = self->image->path;
        ++reinterpret_cast<UnkStrIdText_l1f9338*>(path.data)->field_0x44;
        const char* chars = path.data->String().data;
        UnkPathText_l1f9338 str = LowerCased_l1f9338(chars ? chars : g_empty_text);
        base::global::FilePathStrIdBase id;
        fn_710001a270(&id, *str.Str(), true);
        fn_71011baa38(g_unk_717271e8f8, reinterpret_cast<char*>(&id), reinterpret_cast<UnkLabelViewport**>(&self->render), frame);
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (id.data && id.data != &pool->empty) {
                if (--id.data->ref_count == 0) {
                    StringPool_Release(pool, id.data);
                    pool = g_file_path_pool;
                }
            }
            id.data = &pool->empty;
        }
    } else if (self->record_id == 0xffffffff) {
        self->record_id = fn_710019675c(self->record->inner->list);
    }
    if (self->render) {
        u32 mode = self->mode;
        fn_71001c3770(reinterpret_cast<UnkMinimapView*>(self->render->view), mode);
        UnkSpriteLayer_l1f9338* layer = self->render->view->layer;
        layer->flag = self->field_0x1e7;
        fn_710019c284(reinterpret_cast<UnkBlendLayer_710019c284*>(layer));
        self->render->view->value = self->value;
        self->field_0x1e0 |= AllBits_l1f9338();
        self->field_0x144 = -1;
    } else if (self->record && self->record_id != 0xffffffff) {
        self->field_0x1e0 |= AllBits_l1f9338();
        self->field_0x144 = -1;
    }
}
