// CCreditsMode::CTunableCredits's unit (tools/tu_map.py unit 2724): builds the credits screen. Holds the credits
// composition, creates the four "CreditsSprite_%i" sprites and the forty "Header_%i" lines, fills the lines with
// the first texts and holds the skip-cinematic composition.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkGuiS7.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkRenderManager.h"
#include "game/UnkReportRef.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU315.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::global::CRntString;
using base::global::CStrId;

extern "C" int sprintf(char* buf, const char* fmt, ...);
void fn_7100066a14(void*);
bool fn_7101185904(void* self);  // Shows the next line; false when none is left.
UnkGuiDisplayObject* fn_71011d99ac(UnkGuiDisplayObject* container, u64 id);
UnkReportRef* fn_7101185c74(UnkReportRef* self, const UnkReportRef* other);

struct UnkCreditsSpriteInfo_l184c9c {
    const char* image;
    bool field_0x8;
    unk_gui::UnkColor color;  // 0xc
};
static_assert(sizeof(UnkCreditsSpriteInfo_l184c9c) == 0x20, "layout");
extern const UnkCreditsSpriteInfo_l184c9c g_unk_7101cb4de0[4];

// A credits line: its text and shadow objects, the text's kind and the text it shows.
struct UnkCreditsLine_l184c9c {
    UnkGuiDisplayObject* text;
    UnkGuiDisplayObject* shadow;
    u32 kind;
    s32 index;
    f32 delay;
    f32 stop_y;
    bool is_last;
    struct Text {
        u64 unk_0x0[4];
        Text() { fn_7100066a14(this); }
    } string;  // 0x28

    UnkCreditsLine_l184c9c()
        : text(nullptr), shadow(nullptr), kind(0), index(0), delay(-1.0f), stop_y(-1.0f), is_last(false) {}
};
static_assert(sizeof(UnkCreditsLine_l184c9c) == 0x48, "layout");

struct UnkCreditsNode_l184c9c {
    UnkCreditsLine_l184c9c* line;
    UnkCreditsNode_l184c9c* next;
};

struct UnkCreditsMode_l184c9c {
    u8 pad_0x0[0x60];
    UnkGuiSprite* sprites[4];  // 0x60
    u8 pad_0x80[0x10];
    base::UnkVtableList<UnkCreditsNode_l184c9c> lines;  // 0x90
    s32 next_text;                                      // 0xc0
    UnkCreditsLine_l184c9c* last;                       // 0xc8
    u8 pad_0xd0[0x9a0];
    WeakHandle* skip;     // 0xa70: the skip-cinematic composition
    WeakHandle* credits;  // 0xa78: the credits composition

    UnkGuiSprite*& Sprite(int index) { return sprites[index]; }

    void AddLine(UnkCreditsLine_l184c9c* line) {
        auto* node = static_cast<UnkCreditsNode_l184c9c*>(
            lines.allocator->Allocate(sizeof(UnkCreditsNode_l184c9c), 8, lines.flags));
        if (node) {
            node->line = line;
            node->next = nullptr;
            lines.PushBack(node);
        }
    }
};
static_assert(__builtin_offsetof(UnkCreditsMode_l184c9c, credits) == 0xa78, "layout");

static inline UnkGuiDisplayObject* Target(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

// Refers `slot` to what a loaded composition's handle refers to.
static inline void Hold(WeakHandle*& slot, const UnkGuiHandle& loaded) {
    fn_7101185c74(reinterpret_cast<UnkReportRef*>(&slot), reinterpret_cast<const UnkReportRef*>(&loaded));
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, a, b);
}

// Whether the root has to be told about the new object: it is set up already, or it is active and can be seen.
static inline bool NeedsRoot(UnkGuiDisplayObject* object) {
    auto* view = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    return !view->field_0x187 &&
           (view->field_0x188 || view->field_0x184 ||
            (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object))));
}

void fn_7101184c9c(void* mode) {
    auto* self = static_cast<UnkCreditsMode_l184c9c*>(mode);
    fn_71002191a4(g_unk_7101d47300, 4);

    if (!(self->credits && self->credits->target)) {
        UnkGuiDisplayObject* found =
            fn_71011d99ac(g_unk_717271e8f8->root_object, StringCrc64("creditsscreencomposition", 0x18));
        if (found) {
            WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(found));
            AssignRef(&self->credits, handle);
        } else {
            Hold(self->credits, fn_71011b69d8(g_unk_717271e8f8, CRntString("creditsscreencomposition")));
        }
        fn_7100219da4(g_unk_7101d47300, true, true, 2);
        fn_71011cdc30(Target(self->credits), false);
        fn_71011cdce8(Target(self->credits), true);
        fn_71011cf2a4(Target(self->credits), false);
        fn_71011cf364(Target(self->credits), -1);
        fn_71011cde44(Target(self->credits), 2);
        if (!found && Target(self->credits))
            fn_71011d968c(g_unk_717271e8f8->root_object, Target(self->credits));
    }

    fn_71011b6b5c(g_unk_717271e8f8, 0);
    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* root_object = root->root_object;
    char name[0x80];
    for (int i = 0; i < 4; i++) {
        sprintf(name, "CreditsSprite_%i", i);
        {
            CStrId id(name, true);
            auto* sprite = static_cast<UnkGuiSprite*>(AllocateObject(0x1f0, 0xc));
            fn_71011f890c(sprite);
            if (sprite) {
                sprite->vf_0x18();
                reinterpret_cast<UnkTunableLabelView_b0266*>(sprite)->name = id;
                if (NeedsRoot(sprite))
                    fn_71011b5598(root, sprite);
            }
            self->Sprite(i) = sprite;
        }
        fn_71011d968c(root_object, self->Sprite(i));
        const UnkCreditsSpriteInfo_l184c9c& info = g_unk_7101cb4de0[i];
        fn_71011f8bdc(self->Sprite(i), CStrId(info.image, true));
        fn_71011cde44(self->Sprite(i), 2);
        fn_71011d0088(self->Sprite(i), info.field_0x8);
        unk_gui::fn_71011cfc24(self->Sprite(i), info.color, 1);
        fn_71011cdc30(self->Sprite(i), true);
    }

    for (int i = 0; i < 40; i++) {
        sprintf(name, "Header_%i", i);
        UnkGuiDisplayObject* label;
        {
            UnkGuiRoot* label_root = g_unk_717271e8f8;
            CStrId id(name, true);
            label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label) {
                label->vf_0x18();
                reinterpret_cast<UnkTunableLabelView_b0266*>(label)->name = id;
                if (NeedsRoot(label))
                    fn_71011b5598(label_root, label);
            }
        }
        fn_71011d968c(root_object, label);
        fn_71011cde44(label, 2);
        CallVf78(label, -24500, false);
        auto* line = new (AllocateObject(sizeof(UnkCreditsLine_l184c9c), 3)) UnkCreditsLine_l184c9c();
        line->text = label;
        if (label) {
            base::math::CVector2D position = {0.0f, -1.0f};
            fn_71011cde64(label, &position, 0, 0);
        }
        line->index = i;
        self->AddLine(line);
    }

    self->next_text = 0;
    self->last = nullptr;
    while (fn_7101185904(self)) {
    }

    if (!(self->skip && self->skip->target)) {
        UnkGuiDisplayObject* found =
            fn_71011d99ac(g_unk_717271e8f8->root_object, StringCrc64("SkipCinematicComposition", 0x18));
        if (found) {
            WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(found));
            AssignRef(&self->skip, handle);
        } else {
            Hold(self->skip, fn_71011b69d8(g_unk_717271e8f8, CRntString("SkipCinematicComposition")));
        }
        fn_71011cdce8(Target(self->skip), false);
        fn_71011cf2a4(Target(self->skip), false);
        fn_71011cf364(Target(self->skip), -1);
        CallVf78(reinterpret_cast<UnkGuiDisplayObject*>(self->skip->target), -2000, true);
        fn_71011cde44(Target(self->skip), 2);
        if (!found && Target(self->skip))
            fn_71011d968c(g_unk_717271e8f8->root_object, Target(self->skip));
    }
}
