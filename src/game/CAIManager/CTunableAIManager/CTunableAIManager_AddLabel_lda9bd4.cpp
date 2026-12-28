// CTunableAIManager's unit (tools/tu_map.py unit 2540): when the AI tunables enable it, gives an object a
// debug label: a pooled list node holding a weak handle to the object and a scene object drawn in the
// "digital_small" font, scaled by the object's AI class (0.8 without one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU257.h"
#include "game/UnkTU2744.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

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

// The AI tunables: whether labels are shown (+0x30).
struct UnkAITunables_lda9bd4 {
    u8 pad_0x0[0x30];
    bool show_labels;
};

// The label's text: its layer (+0x78) and its scale (+0x94).
struct UnkAILabelText_lda9bd4 {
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

struct UnkAILabelFont_lda9bd4 {
    u8 pad_0x0[0x18];
    u8 data[1];  // 0x18
};

// The label's scene object.
struct UnkAILabel_lda9bd4 {
    u8 pad_0x0[0x20];
    u8 field_0x20[0xfb];
    bool dirty;  // 0x11b
    u8 pad_0x11c[0x14];
    UnkAILabelText_lda9bd4* text;  // 0x130
    UnkAILabelFont_lda9bd4* font;  // 0x138

    void SetFont(UnkAILabelFont_lda9bd4* new_font) {
        UnkAILabelText_lda9bd4* t = text;
        font = new_font;
        fn_71001c3ec0(reinterpret_cast<UnkLabelTextNode*>(t), new_font->data);
        dirty = true;
    }
    void SetScale(const base::math::CVector2D& scale) {
        text->scale = scale;
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkAILabel_lda9bd4, text) == 0x130, "UnkAILabel_lda9bd4 layout");

struct UnkAILabelNode_lda9bd4 {
    UnkAILabel_lda9bd4* label;
    WeakHandle* handle;
    UnkAILabelNode_lda9bd4* next;

    UnkAILabelNode_lda9bd4() : label(nullptr), handle(nullptr), next(nullptr) {}
};

// The object's AI component (+0x240): its class definition at +0x10.
struct UnkAIComponentRef_lda9bd4 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* definition;
};

// A CCharClassAIComponent: the label scale at +0x4e0.
struct UnkCharClassAIComponent_lda9bd4 {
    u8 pad_0x0[0x4e0];
    f32 label_scale;
};

struct UnkAITarget_lda9bd4 {
    u8 pad_0x0[0x240];
    UnkAIComponentRef_lda9bd4* ai;  // 0x240
};

struct UnkAIManager_lda9bd4 {
    u8 pad_0x0[0x2530];
    base::UnkLinkedList<UnkAILabelNode_lda9bd4> labels;  // 0x2530
    u8 pad_0x2558[0x10];
    u64 label_pool_size;  // 0x2568

    // Appends an empty label; the last one stays the tail when the pool gives no memory.
    UnkAILabelNode_lda9bd4* PushLabel() {
        void* mem = labels.allocator->Allocate(sizeof(UnkAILabelNode_lda9bd4), 8, labels.flags);
        if (mem)
            labels.PushBackTailFirst(new (mem) UnkAILabelNode_lda9bd4());
        return labels.tail;
    }
};
static_assert(__builtin_offsetof(UnkAIManager_lda9bd4, label_pool_size) == 0x2568, "UnkAIManager_lda9bd4 layout");

static inline UnkAITarget_lda9bd4* Target(WeakHandle* handle) {
    return reinterpret_cast<UnkAITarget_lda9bd4*>(handle->target);
}

void fn_7100da9bd4(UnkAIManager_da92b0* manager, UnkAITarget_da92b0* target) {
    UnkAIManager_lda9bd4* self = reinterpret_cast<UnkAIManager_lda9bd4*>(manager);
    UnkAITarget_lda9bd4* object = reinterpret_cast<UnkAITarget_lda9bd4*>(target);
    if (!object || !reinterpret_cast<UnkAITunables_lda9bd4*>(&g_tunable_ai_manager)->show_labels)
        return;
    for (UnkAILabelNode_lda9bd4* node = self->labels.head; node; node = node->next) {
        if ((node->handle ? Target(node->handle) : nullptr) == object)
            return;
    }
    if (self->labels.count >= self->label_pool_size / sizeof(UnkAILabelNode_lda9bd4))
        return;

    UnkAILabelNode_lda9bd4* node = self->PushLabel();
    AssignRef(&node->handle, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(object)));

    {
        UnkRenderManager* render = g_unk_7101d47300;
        UnkSceneObject_lc93ff8* scene = nullptr;
        fn_7100c93ff8(reinterpret_cast<UnkSceneMap_lc93ff8*>(render->field_0x218), nullptr, &scene,
                      &g_empty_str_id);
        fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(scene), 2);
        node->label = reinterpret_cast<UnkAILabel_lda9bd4*>(scene);
    }
    if (!node->label)
        return;

    UnkGuiRoot* gui = g_unk_717271e8f8;
    UnkAILabelFont_lda9bd4* font;
    {
        CStrId name("digital_small", true);
        font = reinterpret_cast<UnkAILabelFont_lda9bd4*>(CGUIManager_GetOrLoadCachedByPath(gui, &name));
    }
    if (!font)
        return;

    node->label->SetFont(font);
    fn_710020c248(node->label->field_0x20, -1000);

    f32 scale = 0.8f;
    if (UnkAIComponentRef_lda9bd4* ai = Target(node->handle)->ai) {
        if (base::reflection::ReflectedObject* definition = ai->definition) {
            if (fn_710009d50c(definition->refl_GetDynamicClass(), fn_7100408b2c()))
                scale = reinterpret_cast<UnkCharClassAIComponent_lda9bd4*>(definition)->label_scale;
        }
    }
    node->label->SetScale(base::math::CVector2D{scale, scale});
    node->label->text->SetAdditive(false);
    node->label->text->SetColour(1.0f, 1.0f, 1.0f, 1.0f);
}
