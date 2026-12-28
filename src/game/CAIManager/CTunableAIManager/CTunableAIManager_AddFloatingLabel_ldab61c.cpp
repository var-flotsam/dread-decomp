// CTunableAIManager's unit: shows a number as a label that floats up from a world position for a second, in the colour
// given. When every pooled label is in use, the one with the least time left makes room.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <wchar.h>

#include <new>

#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU257.h"
#include "game/UnkTU2744.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkSceneMap_lc93ff8;
namespace base::core {
class CAsset;
}  // namespace base::core
struct UnkSceneObject_lc93ff8;
UnkSceneObject_lc93ff8* fn_7100c93ff8(UnkSceneMap_lc93ff8* map, base::core::CAsset* resource,
                                      UnkSceneObject_lc93ff8** out, const void* arg);

// The world position in pixels, and the render target's size.
void fn_7100219698(UnkRenderManager* self, const f32* position, s32* a, s32* b, u32 c, u32 d, u32 e);
u32 fn_7100219780(UnkRenderManager* self);
u32 fn_7100219744(UnkRenderManager* self);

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

// The label's text: its layer (+0x78) and its scale (+0x94).
struct UnkFloatingText_ldab61c {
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

struct UnkFloatingFont_ldab61c {
    u8 pad_0x0[0x18];
    u8 data[1];  // 0x18
};

// The label's scene object.
struct UnkFloatingLabel_ldab61c {
    u8 pad_0x0[0x20];
    u8 field_0x20[0xfb];
    bool dirty;  // 0x11b
    u8 pad_0x11c[0x14];
    UnkFloatingText_ldab61c* text;  // 0x130
    UnkFloatingFont_ldab61c* font;  // 0x138

    void SetFont(UnkFloatingFont_ldab61c* new_font) {
        UnkFloatingText_ldab61c* t = text;
        font = new_font;
        fn_71001c3ec0(reinterpret_cast<UnkLabelTextNode*>(t), new_font->data);
        dirty = true;
    }
    void SetScale(const base::math::CVector2D& scale) {
        text->scale = scale;
        dirty = true;
    }
    void SetPosition(const Vector3& position) { fn_710020bbe4(field_0x20, &position.x); }
    void SetText(const wchar_t* string) {
        fn_71001c4418(text, reinterpret_cast<const s32*>(string));
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkFloatingLabel_ldab61c, text) == 0x130, "layout");

// A number on its way up.
struct UnkFloatingNumber_ldab61c {
    UnkFloatingLabel_ldab61c* label;
    f32 time;          // 0x8: the seconds left
    Vector3 position;  // 0xc

    UnkFloatingNumber_ldab61c() : label(nullptr), time(0.0f), position(0.0f, 0.0f, 0.0f) {}
    ~UnkFloatingNumber_ldab61c() {
        if (label) {
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(label), 0);
            label = nullptr;
        }
    }
};

struct UnkFloatingNode_ldab61c {
    UnkFloatingNumber_ldab61c value;
    UnkFloatingNode_ldab61c* next;  // 0x18

    UnkFloatingNode_ldab61c() : next(nullptr) {}
};
static_assert(sizeof(UnkFloatingNode_ldab61c) == 0x20, "layout");

struct UnkAIManager_ldab61c {
    u8 pad_0x0[0x25a8];
    base::UnkLinkedList<UnkFloatingNode_ldab61c> labels;  // 0x25a8
    u8 pad_0x25d0[0x10];
    u64 label_pool_size;  // 0x25e0

    // Takes a number out of the list, by the node that holds it.
    void RemoveLabel(UnkFloatingNumber_ldab61c* number) {
        labels.Remove(reinterpret_cast<UnkFloatingNode_ldab61c*>(number));
    }

    // Appends an empty label; the last one stays the tail when the pool gives no memory.
    UnkFloatingNumber_ldab61c* PushLabel() {
        void* mem = labels.allocator->Allocate(sizeof(UnkFloatingNode_ldab61c), 8, labels.flags);
        if (mem)
            labels.PushBackTailFirst(new (mem) UnkFloatingNode_ldab61c());
        return &labels.tail->value;
    }
};
static_assert(__builtin_offsetof(UnkAIManager_ldab61c, label_pool_size) == 0x25e0, "layout");

// Puts the number's label where the world position shows on the screen (from -1 to 1 across the width).
static inline void PlaceOnScreen(UnkFloatingNumber_ldab61c* number, const Vector3& position) {
    s32 x;
    s32 y = 0;
    fn_7100219698(g_unk_7101d47300, &position.x, &x, &y, 0, 0, 1);
    f32 height = static_cast<f32>(fn_7100219780(g_unk_7101d47300));
    f32 width = static_cast<f32>(fn_7100219744(g_unk_7101d47300));
    f32 screen_x = static_cast<f32>(x * 2) / width + -1.0f;
    f32 screen_y = static_cast<f32>(y * 2) / height + -1.0f;
    number->label->SetPosition(Vector3(screen_x, height / width * screen_y, 0.0f));
}

extern const wchar_t g_unk_7101648254[] __attribute__((visibility("hidden")));  // L"%.2f"

struct UnkDebugColor_l165f30;  // three floats, copied as a Vector3 here

void fn_7100dab61c(UnkManager_71726af468* manager, const base::math::CVector3D* point, f32 amount,
                   const UnkDebugColor_l165f30& debug_colour) {
    UnkAIManager_ldab61c* self = reinterpret_cast<UnkAIManager_ldab61c*>(manager);
    const Vector3* position = reinterpret_cast<const Vector3*>(point);
    const Vector3& colour = reinterpret_cast<const Vector3&>(debug_colour);
    if (self->labels.count == self->label_pool_size / sizeof(UnkFloatingNode_ldab61c)) {
        UnkFloatingNumber_ldab61c* oldest = &self->labels.head->value;
        for (UnkFloatingNode_ldab61c* other = self->labels.head->next; other; other = other->next) {
            if (other->value.time < oldest->time)
                oldest = &other->value;
        }
        self->RemoveLabel(oldest);
    }

    UnkFloatingNumber_ldab61c* node = self->PushLabel();
    node->time = 1.0f;
    node->position = *position;

    {
        UnkRenderManager* render = g_unk_7101d47300;
        UnkSceneObject_lc93ff8* scene = nullptr;
        fn_7100c93ff8(reinterpret_cast<UnkSceneMap_lc93ff8*>(render->field_0x218), nullptr, &scene,
                      &g_empty_str_id);
        fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(scene), 2);
        node->label = reinterpret_cast<UnkFloatingLabel_ldab61c*>(scene);
    }
    if (!node->label)
        return;

    UnkGuiRoot* gui = g_unk_717271e8f8;
    UnkFloatingFont_ldab61c* font;
    {
        CStrId name("digital_small", true);
        font = reinterpret_cast<UnkFloatingFont_ldab61c*>(CGUIManager_GetOrLoadCachedByPath(gui, &name));
    }
    if (!font)
        return;

    node->label->SetFont(font);
    fn_710020c248(node->label->field_0x20, -1000);
    node->label->SetScale(base::math::CVector2D{1.0f, 1.0f});
    node->label->text->SetAdditive(false);
    node->label->text->SetColour(colour.x, colour.y, colour.z, 1.0f);
    PlaceOnScreen(node, *position);
    wchar_t text[0x20];
    swprintf(text, 0x20, g_unk_7101648254, static_cast<double>(amount));
    node->label->SetText(text);
}
