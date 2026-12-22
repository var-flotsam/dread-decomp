// GUI::CSprite's unit (tools/tu_map.py): the sprite's mode by name (the two names of
// g_unk_7101cb6858), its constructor and reset (both use a guarded all-bits mask), setting its image by
// a "sheet/image" id (and the reflected setter that does it), showing an image of a sheet or none,
// refreshing the sprite for the current frame, and sizing it to its image. Names and layouts are placeholders.
#include "../../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/math/CVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/tunable/CTunable.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkSetStatus.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/UnkValueArg.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMinimapView;

// A string id's data as the name compare sees it: the text's key at +0x30 and a use count at +0x44.
struct UnkStrIdText_ovb0076 {
    u8 pad_0x0[0x30];
    s64 key;
    u8 pad_0x38[0xc];
    s32 field_0x44;
};

struct UnkSpriteLayer_ovb0076 {
    u8 pad_0x0[0x181];
    bool visible;
};

struct UnkSpriteView_ovb0076 {
    u8 pad_0x0[0x78];
    UnkSpriteLayer_ovb0076* layer;
    u8 pad_0x80[0x8];
    u32 field_0x88;

    void SetMode(u32 mode) { fn_71001c3770(reinterpret_cast<UnkMinimapView*>(this), mode); }
    void SetVisible(bool visible) {
        UnkSpriteLayer_ovb0076* target = layer;
        target->visible = visible;
        fn_710019c284(reinterpret_cast<UnkBlendLayer_710019c284*>(target));
    }
};

struct UnkSpriteRenderObj_ovb0076 {
    u32 flags;  // bits 12..15: the frame it was made in
    u8 pad_0x4[0x174];
    UnkSpriteView_ovb0076* view;  // 0x178

    void SetValue(u32 value) { view->field_0x88 = value; }
};

// Where an image comes from: its sheet's file.
struct UnkSpriteSheetInfo_ovb0076 {
    u8 pad_0x0[0x8];
    CStrId path;
};

// An image the sprite shows: its name id first.
struct UnkSpriteImage_ovb0076 {
    CStrId name;
    u8 pad_0x8[0x10];
    UnkSpriteSheetInfo_ovb0076* sheet;  // 0x18
};
static_assert(__builtin_offsetof(UnkSpriteImage_ovb0076, sheet) == 0x18, "UnkSpriteImage_ovb0076 layout");

struct UnkRecordList215;

struct UnkSpriteRecordInner_ovb0076 {
    u8 pad_0x0[0x80];
    UnkRecordList215* list;
};

struct UnkSpriteRecord_ovb0076 {
    u8 pad_0x0[0x128];
    UnkSpriteRecordInner_ovb0076* inner;
};

struct UnkSprite_ovb0076 {
    void** vtable;
    u8 pad_0x8[0x13c];
    s32 field_0x144;
    u8 pad_0x148[0x3c];
    bool dirty;  // 0x184
    u8 pad_0x185[0xb];
    UnkSpriteRenderObj_ovb0076* render;  // 0x190
    UnkSpriteRecord_ovb0076* record;     // 0x198
    u32 record_id;                       // 0x1a0
    u8 pad_0x1a4[0x14];
    u32 mode;         // 0x1b8
    u32 field_0x1bc;
    u8 pad_0x1c0[0x8];
    CStrId sheet;  // 0x1c8
    CStrId name;   // 0x1d0
    UnkSpriteImage_ovb0076* image;  // 0x1d8
    u32 field_0x1e0;
    bool field_0x1e4;
    bool field_0x1e5;
    bool field_0x1e6;
    bool visible;  // 0x1e7
    bool field_0x1e8;
};
static_assert(__builtin_offsetof(UnkSprite_ovb0076, field_0x1e8) == 0x1e8, "UnkSprite_ovb0076 layout");

static inline bool NameIs_ovb0076(const CStrId& id, const char* name) {
    CRntString str(name);
    UnkStrIdText_ovb0076* text = reinterpret_cast<UnkStrIdText_ovb0076*>(id.data);
    ++text->field_0x44;
    return reinterpret_cast<UnkStrIdText_ovb0076*>(id.data)->key == str.key;
}

// The id's text, counting the use.
static inline const CRntString* Text_ovb0076(const CStrId& id) {
    ++reinterpret_cast<UnkStrIdText_ovb0076*>(id.data)->field_0x44;
    return &id.data->String();
}

s32 fn_71011f8750(const CStrId& id) {
    if (NameIs_ovb0076(id, g_unk_7101cb6858[0]))
        return 0;
    if (NameIs_ovb0076(id, g_unk_7101cb6858[1]))
        return 1;
    return 0x7fffffff;
}

void fn_71011f8800(UnkSprite_ovb0076* self, const CStrId& id) {
    u32 mode;
    if (NameIs_ovb0076(id, g_unk_7101cb6858[0]))
        mode = 0;
    else if (NameIs_ovb0076(id, g_unk_7101cb6858[1]))
        mode = 1;
    else
        return;
    if (self->mode != mode) {
        self->mode = mode;
        if (self->render)
            self->render->view->SetMode(mode);
    }
}

inline const u32& AllBits_ovb0076() {
    static u32 s_value = ~base::reflection::refl_GetEnumZero<0x7172a1098c>() & 3;
    return s_value;
}

void fn_71011f8af4(UnkSprite_ovb0076* self) {
    fn_71011cd4b4(self);
    self->mode = 0;
    self->field_0x1bc = 0;
    self->field_0x1e4 = false;
    self->field_0x1e5 = false;
    self->field_0x1e6 = false;
    self->visible = false;
    self->field_0x1e8 = true;
    fn_71011d0088(reinterpret_cast<UnkGuiDisplayObject*>(self), true);
    self->field_0x1e0 |= AllBits_ovb0076();
}

void fn_71011fa468(UnkSprite_ovb0076* self) {
    self->field_0x144 = -1;
    if (!self->dirty) {
        self->dirty = true;
        reinterpret_cast<void (*)(UnkSprite_ovb0076*)>(self->vtable[0xa0 / 8])(self);
    }
    self->field_0x1e0 = AllBits_ovb0076();
}

struct UnkLabelSource;
struct UnkRecordOwner_b0210;
UnkLabelSource* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);
void fn_71011b97bc(UnkRecordOwner_b0210* self, const CRntString* name);
void* fn_71011ba000(UnkGuiRoot* root, const CStrId* sheet, const CStrId* image);
void fn_71011f8f80(UnkSprite_ovb0076* self, UnkSpriteImage_ovb0076* image, CStrId sheet);

// A counted prefix of a C string, on 0x100 bytes of inline storage.
struct UnkSpriteText_l1f8bdc : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    UnkSpriteText_l1f8bdc(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
};

// Whether an id's text is another than `name`, counting the use.
static inline bool TextDiffers_l1f8bdc(const CRntString& name, const CStrId& id) {
    return Text_ovb0076(id)->key != name.key;
}

// Counts one more use of a sheet, by its name.
static inline void UseSheet_l1f8bdc(UnkGuiRoot* root, CRntString name) {
    fn_71011b97bc(reinterpret_cast<UnkRecordOwner_b0210*>(root), &name);
}

// Sets the image from an id of the form "sheet/image" (no slash: both are the whole text): lets the
// image it has go when either part changed, then looks the new one up. "WhiteSquare" is in no sheet.
void fn_71011f8bdc(UnkGuiDisplayObject* self, CStrId id) {
    UnkSprite_ovb0076* sprite = reinterpret_cast<UnkSprite_ovb0076*>(self);
    if (id.data == &g_string_pool->empty)
        return;

    s32 slash = CRntString_FindChar(&base::reflection::refl_RntStringOf(id), '/', 0);
    const CRntString& path = base::reflection::refl_RntStringOf(id);
    u32 sheet_length = slash == -1 ? path.length : slash;
    CStrId sheet(*UnkSpriteText_l1f8bdc(path.data, sheet_length).Str(), true);
    const CRntString& rest = base::reflection::refl_RntStringOf(id);
    u32 start = slash + 1;
    u32 image_length = rest.length - start;
    CStrId image(*UnkSpriteText_l1f8bdc(rest.data + start, image_length).Str(), true);

    if (sprite->sheet.data != sheet.data || sprite->name.data != image.data)
        fn_71011f8f80(sprite, nullptr, CStrId::Empty());

    if (sprite->image)
        return;
    UseSheet_l1f8bdc(g_unk_717271e8f8, *Text_ovb0076(sheet));
    void* found;
    if (slash != -1 && TextDiffers_l1f8bdc(CRntString("WhiteSquare"), image))
        found = fn_71011ba000(g_unk_717271e8f8, &sheet, &image);
    else
        found = CGUIManager_FindInEntryListByKey(g_unk_717271e8f8, &image);
    fn_71011f8f80(sprite, static_cast<UnkSpriteImage_ovb0076*>(found), sheet);
    self->vf_0x60();
}

void fn_71011b9a1c(UnkGuiRoot* root, const CRntString* sheet);

// Shows an image of a sheet, or none: then the sheet is let go (fn_71011b9a1c) and the render
// object is handed back to the GUI root.
void fn_71011f8f80(UnkSprite_ovb0076* self, UnkSpriteImage_ovb0076* image, CStrId sheet) {
    if (image) {
        self->sheet = sheet;
        CStrId name(image->name);
        self->name.ReleaseAndTake(name);
        self->image = image;
        return;
    }
    self->image = nullptr;
    self->name = base::global::CStrId::Empty();
    fn_71011b9a1c(g_unk_717271e8f8, Text_ovb0076(self->sheet));
    self->sheet = base::global::CStrId::Empty();
    if (UnkSpriteRenderObj_ovb0076* render = self->render) {
        fn_71011bab80(g_unk_717271e8f8, render, (render->flags >> 12) & 0xf);
        self->render = nullptr;
    }
}

void fn_71011f918c(UnkSprite_ovb0076* self) {
    if (UnkSpriteRenderObj_ovb0076* render = self->render) {
        fn_71011bab80(g_unk_717271e8f8, render, (render->flags >> 12) & 0xf);
        self->render = nullptr;
    }
    fn_71011f8f80(self, nullptr, base::global::CStrId::Empty());
}

struct UnkLabelViewport;
extern "C" size_t strlen(const char*);
u32 fn_710019675c(UnkRecordList215* self);
void fn_71011baa38(UnkGuiRoot* root, char* source, UnkLabelViewport** out, s32 frame);

typedef UnkBufferString<0x100, g_inline_string_256_allocator_vtable> UnkPathText_l1f9338;

// The text with its ASCII capitals made lowercase.
static inline UnkPathText_l1f9338 LowerCased_l1f9338(const char* text) {
    char lower[0x100];
    lower[0] = 0;
    u32 length = strlen(text);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = text[i];
            lower[i] = static_cast<u8>(c - 'A') < 26 ? c + 0x20 : c;
        }
        lower[length] = 0;
    }
    return UnkPathText_l1f9338(lower);
}

// A file-path id built from a string, released with the temporary.
struct UnkBuiltPathId_l1f9338 : base::global::FilePathStrIdBase {
    explicit UnkBuiltPathId_l1f9338(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkBuiltPathId_l1f9338() {
        static_cast<base::global::CFilePathStrId*>(static_cast<base::global::FilePathStrIdBase*>(this))
            ->~CFilePathStrId();
    }
};

// Asks the GUI root for the render object of an image file in a frame.
inline void RequestRender_l1f9338(UnkGuiRoot* root, const UnkBuiltPathId_l1f9338& path,
                                  UnkSpriteRenderObj_ovb0076** out, s32 frame) {
    fn_71011baa38(root, reinterpret_cast<char*>(const_cast<UnkBuiltPathId_l1f9338*>(&path)),
                  reinterpret_cast<UnkLabelViewport**>(out), frame);
}

// Refreshes the sprite for the current frame: hands its old render object back, gets a new one for its
// image (looked up by name if there is none yet) and applies the sprite's settings to it.
void fn_71011f9338(UnkSprite_ovb0076* self) {
    if (UnkSpriteRenderObj_ovb0076* render = self->render) {
        fn_71011bab80(g_unk_717271e8f8, render, (render->flags >> 12) & 0xf);
        self->render = nullptr;
    }
    if (!self->image) {
        if (self->name.data == &g_string_pool->empty)
            return;
        fn_71011f8bdc(reinterpret_cast<UnkGuiDisplayObject*>(self), self->name);
    }
    s32 frame = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self))->frame;
    if (frame == 0x7fffffff)
        return;
    if (!self->record) {
        const char* chars = Text_ovb0076(self->image->sheet->path)->data;
        const char* text = chars ? chars : g_empty_text;
        RequestRender_l1f9338(g_unk_717271e8f8, UnkBuiltPathId_l1f9338(*LowerCased_l1f9338(text).Str()),
                              &self->render, frame);
    } else if (self->record_id == 0xffffffff) {
        self->record_id = fn_710019675c(self->record->inner->list);
    }
    if (self->render) {
        u32 mode = self->mode;
        self->render->view->SetMode(mode);
        self->render->view->SetVisible(self->visible);
        self->render->SetValue(self->field_0x1bc);
        self->field_0x1e0 |= AllBits_ovb0076();
        self->field_0x144 = -1;
    } else if (self->record && self->record_id != 0xffffffff) {
        self->field_0x1e0 |= AllBits_ovb0076();
        self->field_0x144 = -1;
    }
}

// The image's size in a frame, and the sprite's size setter (as src/game/GUI/CLabel.cpp and
// src/game/GUI/CSprite/CSprite_PropSetters.cpp declare them).
struct UnkLabelSource;
struct UnkSprite_spr;

struct UnkSpriteView2_ovb0076 {
    u8 pad_0x0[0x80];
    u32 width;
    u32 height;
};

struct UnkSpriteRender2_ovb0076 {
    u8 pad_0x0[0x178];
    UnkSpriteView2_ovb0076* view;
};

struct UnkSprite2_ovb0076 {
    u8 pad_0x0[0x190];
    UnkSpriteRender2_ovb0076* render;
    u8 pad_0x198[0x40];
    UnkLabelSource* image;  // 0x1d8
};

struct UnkPixelScale_ovb0076 {
    u8 pad_0x0[0x10];
    base::math::CVector2D scale;
};

// Where an image's pixel scale is kept (never set in this unit).
static UnkPixelScale_ovb0076* s_pixel_scale_ovb0076 = nullptr;

// The size of the sprite's image in the frame, or zero.
static inline void ImageSize_ovb0076(UnkSprite2_ovb0076* self, s32 frame,
                                     base::math::CVector2D& size) {
    if (frame != 0x7fffffff) {
        if (self->image) {
            UnkLabelVec2 v = fn_7100b82b18(self->image, frame);
            size.x = v.x;
            size.y = v.y;
        } else if (self->render) {
            UnkSpriteView2_ovb0076* view = self->render->view;
            u32 w = view->width;
            u32 h = view->height;
            if (w != 0 && h != 0) {
                f32 fh = (f32)h;
                f32 fw = (f32)w;
                f32 x = s_pixel_scale_ovb0076->scale.x * fw;
                f32 y = s_pixel_scale_ovb0076->scale.y * fh;
                base::math::CVector2D pixels = {x, y};
                UnkLabelVec2 v = fn_71011b7fc8(g_unk_717271e8f8, frame, &pixels);
                size.x = v.x;
                size.y = v.y;
            }
        }
    }
}

// Sizes the sprite to its image in the frame (by the image's own size, or the render object's
// pixel size), scaled up past 1600x900 screens.
void fn_71011fa190(UnkSprite2_ovb0076* self, s32 frame) {
    base::math::CVector2D size = {0.0f, 0.0f};
    ImageSize_ovb0076(self, frame, size);
    if (fn_7100132f80() > 1600)
        size.x *= (f32)fn_7100132f80() / 1600.0f;
    if (fn_7100132f90() > 900)
        size.y *= (f32)fn_7100132f90() / 900.0f;
    fn_71011cf8d0(reinterpret_cast<UnkSprite_spr*>(self), &size);
}

struct UnkSpriteHolder_l1fa9d4 {
    u8 pad_0x0[0x8];
    UnkGuiDisplayObject* sprite;
};

// The reflected setter: hands the string id argument to the sprite as its image.
UnkSetStatus fn_71011fa9d4(void* self, UnkSpriteHolder_l1fa9d4* holder, UnkValueArg* const* arg) {
    UnkGuiDisplayObject* sprite = holder->sprite;
    fn_71011f8bdc(sprite, (*arg)->Get<CStrId>());
    UnkSetStatus status;
    status.field_0x0 = 0;
    status.field_0x8 = 0;
    status.field_0x10 = 2;
    status.field_0x14 = 1;
    return status;
}
