// sound::CMusicManager::CTunableMusicManager's unit: the debug line with the current music. While the music
// tunable enables it, a label shows the file name and the volume of the first three requests whose slot is not
// active; otherwise the label is removed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <stdlib.h>

#include "../../../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU257.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU57.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "reflected/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkTunable;
extern UnkTunable g_tunable_music_manager;  // a sound::CMusicManager::CTunableMusicManager

struct UnkSceneMap_lc93ff8;
namespace base::core {
class CAsset;
}  // namespace base::core
struct UnkSceneObject_lc93ff8;
UnkSceneObject_lc93ff8* fn_7100c93ff8(UnkSceneMap_lc93ff8* map, base::core::CAsset* resource,
                                      UnkSceneObject_lc93ff8** out, const void* arg);

// From src/game/UnkUnit224/fn_710019db08.cpp (the same definition).
struct UnkBlendLayer224 {
    u8 pad_0x0[0x148];
    s32 kind;  // 0x148
    u8 pad_0x14c[0x58];
    u32 mode;  // 0x1a4
    u8 pad_0x1a8[0x7];
    bool additive;  // 0x1af
};
static_assert(__builtin_offsetof(UnkBlendLayer224, additive) == 0x1af, "UnkBlendLayer224 layout");

void fn_710019dbf4(UnkBlendLayer224* self);
void fn_710019db74(UnkBlendLayer224* self, f32 r, f32 g, f32 b, f32 a);
void fn_710020c248(void* self, s32 value);
void fn_710020bbe4(void* position, const f32* value);
f32 fn_7100108ac4(UnkSoundMgr* self, const UnkPathRecord_b0019* path);  // the volume a file plays at

// The label's text: its layer (+0x78) and its scale (+0x94).
struct UnkMusicLabelText_lfda750 {
    u8 pad_0x0[0x78];
    UnkBlendLayer224* layer;  // 0x78
    u8 pad_0x80[0x14];
    base::math::CVector2D scale;  // 0x94

    void SetAdditive(bool additive) {
        UnkBlendLayer224* l = layer;
        l->additive = additive;
        fn_710019dbf4(l);
    }
    void SetColour(f32 r, f32 g, f32 b, f32 a) { fn_710019db74(layer, r, g, b, a); }
};

struct UnkMusicLabelFont_lfda750 {
    u8 pad_0x0[0x18];
    u8 data[1];  // 0x18
};

// The label's scene object.
struct UnkMusicLabel_lfda750 {
    u8 pad_0x0[0x20];
    u8 transform[0xfb];  // 0x20
    bool dirty;          // 0x11b
    u8 pad_0x11c[0x14];
    UnkMusicLabelText_lfda750* text;  // 0x130
    UnkMusicLabelFont_lfda750* font;  // 0x138

    void SetFont(UnkMusicLabelFont_lfda750* new_font) {
        font = new_font;
        fn_71001c3ec0(reinterpret_cast<UnkLabelTextNode*>(text), new_font->data);
        dirty = true;
    }
    void SetScale(const base::math::CVector2D& scale) {
        text->scale = scale;
        dirty = true;
    }
    // Not marked as a change of the label.
    void SetPosition(const base::math::Vector3& position) { fn_710020bbe4(transform, &position.x); }
    void SetText(const wchar_t* string) {
        fn_71001c4418(text, reinterpret_cast<const s32*>(string));
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkMusicLabel_lfda750, dirty) == 0x11b, "UnkMusicLabel_lfda750 layout");
static_assert(__builtin_offsetof(UnkMusicLabel_lfda750, text) == 0x130, "UnkMusicLabel_lfda750 layout");

struct UnkRequest_lfda750 {
    u8 pad_0x0[0x8];
    f32 volume;  // 0x8
    u8 pad_0xc[0x1c];
    UnkPathVec_b0019 paths;  // 0x28
    u8 pad_0x50[0x10];
};
static_assert(sizeof(UnkRequest_lfda750) == 0x60, "UnkRequest_lfda750 layout");

struct UnkRequestArray_lfda750 {
    UnkRequest_lfda750* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    UnkRequest_lfda750& operator[](u32 i) {
        if (autoGrow && count <= i) {
            u32 n = capacity;
            if (capacity <= i && step != 0)
                n = (i / step + 1) * step;
            fn_7100fddcb4(reinterpret_cast<CRntVector<UnkMusicEntry_0x60>*>(this), n);
            fn_7100fde4d8(reinterpret_cast<UnkArray_fdd2b4*>(this), i + 1);
        }
        return data[i];
    }
};

struct UnkMusicMgr_lfda750 {
    u8 pad_0x0[0xb8];
    UnkRequestArray_lfda750 requests;  // 0xb8
    u8 pad_0xd0[0x108 - 0xd0];
    CRntVector<u8> slot_active;  // 0x108
    u8 pad_0x130[0xf10 - 0x130];
    UnkMusicLabel_lfda750* label;  // 0xf10
};
static_assert(__builtin_offsetof(UnkMusicMgr_lfda750, slot_active) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkMusicMgr_lfda750, label) == 0xf10, "layout");

struct UnkTunableMusicManager_lfda020;

struct UnkMusicName_lfda750 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkMusicName_lfda750(const CRntString& text) { CRntString_Assign(Str(), &text); }
    UnkMusicName_lfda750(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }

    bool HasText() const { return Str()->data && *Str()->data; }
    const char* Text() const { return Str()->data ? Str()->data : g_empty_text; }
};

static inline const sound::CMusicManager::CTunableMusicManager& MusicTunable() {
    return reinterpret_cast<const sound::CMusicManager::CTunableMusicManager&>(g_tunable_music_manager);
}

// The string of a file path, counting the read.
static inline const CRntString& StringOf(const UnkPathRecord_b0019& path) {
    ++path.id.data->reads;
    return path.id.data->String();
}

// What follows position `slash` of a name.
static inline UnkMusicName_lfda750 After(const UnkMusicName_lfda750& name, s32 slash) {
    const CRntString* text = name.Str();
    u32 start = slash + 1;
    u32 length = text->length - start;
    return UnkMusicName_lfda750(text->data + start, length);
}

// Leaves the file name of a path.
static inline void DropFolder(UnkMusicName_lfda750& name) {
    s32 slash = CRntString_FindLastChar(name.Str(), '/', -1);
    if (slash > 0)
        CRntString_Assign(name.Str(), After(name, slash).Str());
}

void fn_7100fda750(UnkTunableMusicManager_lfda020* manager) {
    UnkMusicMgr_lfda750* self = reinterpret_cast<UnkMusicMgr_lfda750*>(manager);
    if (!MusicTunable().bNCLCurrentMusicDebugEnable || fn_7100decc5c(g_unk_7101d47310)) {
        if (self->label) {
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(self->label), 0);
            self->label = nullptr;
        }
        return;
    }

    if (!self->label) {
        {
            UnkRenderManager* render = g_unk_7101d47300;
            UnkSceneObject_lc93ff8* scene = nullptr;
            fn_7100c93ff8(reinterpret_cast<UnkSceneMap_lc93ff8*>(render->field_0x218), nullptr, &scene,
                          &g_empty_str_id);
            fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(scene), 2);
            self->label = reinterpret_cast<UnkMusicLabel_lfda750*>(scene);
        }
        UnkGuiRoot* gui = g_unk_717271e8f8;
        UnkMusicLabelFont_lfda750* font;
        {
            CStrId name("digital_small", true);
            font = reinterpret_cast<UnkMusicLabelFont_lfda750*>(CGUIManager_GetOrLoadCachedByPath(gui, &name));
        }
        if (font) {
            self->label->SetFont(font);
            fn_710020c248(self->label->transform, -1000);
            self->label->SetScale(base::math::CVector2D{1.0f, 1.0f});
            self->label->text->SetAdditive(false);
            self->label->text->SetColour(1.0f, 1.0f, 1.0f, 1.0f);
            self->label->SetPosition(base::math::Vector3(-0.95f, -0.348f, 0.0f));
        }
        if (!self->label)
            return;
    }

    UnkMusicName_lfda750 name_0(self->requests[0].paths.count != 0 ? StringOf(PathAt(self->requests[0].paths, 0))
                                                                   : CRntString(g_empty_text));
    DropFolder(name_0);
    f32 volume_0 = self->requests[0].volume;
    if (name_0.HasText())
        volume_0 = fn_7100108ac4(g_unk_7101d4d820, &PathAt(self->requests[0].paths, 0));

    UnkMusicName_lfda750 name_1(self->requests[1].paths.count != 0 ? StringOf(PathAt(self->requests[1].paths, 0))
                                                                   : CRntString(g_empty_text));
    DropFolder(name_1);
    f32 volume_1 = self->requests[1].volume;
    if (name_1.HasText())
        volume_1 = fn_7100108ac4(g_unk_7101d4d820, &PathAt(self->requests[1].paths, 0));

    UnkMusicName_lfda750 name_2(self->requests[2].paths.count != 0 ? StringOf(PathAt(self->requests[2].paths, 0))
                                                                   : CRntString(g_empty_text));
    DropFolder(name_2);
    f32 volume_2 = self->requests[2].volume;
    if (name_2.HasText())
        volume_2 = fn_7100108ac4(g_unk_7101d4d820, &PathAt(self->requests[2].paths, 0));

    char line[0xc0];
    char part_0[0x40] = "";
    char part_1[0x40] = "";
    char part_2[0x40] = "";
    if (name_0.HasText() && volume_0 > 0.0f && !self->slot_active.GrowAt(0))
        sprintf(part_0, "%s %3.2f", name_0.Text(), volume_0);
    if (name_1.HasText() && volume_1 > 0.0f && !self->slot_active.GrowAt(1))
        sprintf(part_1, "%s %3.2f", name_1.Text(), volume_1);
    if (name_2.HasText() && volume_2 > 0.0f && !self->slot_active.GrowAt(2))
        sprintf(part_2, "%s %3.2f", name_2.Text(), volume_2);
    sprintf(line, "%s %s %s", part_0, part_1, part_2);

    wchar_t text[0xc0];
    mbstowcs(text, line, 0xc0);
    self->label->SetText(text);
}
