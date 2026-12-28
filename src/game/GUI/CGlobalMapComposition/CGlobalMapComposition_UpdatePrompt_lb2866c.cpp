// GUI::CGlobalMapComposition's unit: counts down the delay of a travel; then the world takes the selected area, and
// after another delay the accept/back prompt is placed beside that area's marker and shown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkGuiDisplayObject;
struct UnkGlobalMap_lb2866c;

// The world takes the current area's name.
void fn_7100e98658(void* world, const CStrId& area);
// The bounds of a display object on the screen.
void fn_71011d0040(UnkGuiDisplayObject* object, CVector2D* min, CVector2D* max);
void fn_7100b2bc08(UnkGlobalMap_lb2866c* self);
void fn_7100b2bc44(UnkGlobalMap_lb2866c* self);

// A region: its areas and its marker on the map.
struct UnkMapRegion_lb2866c {
    u8 pad_0x0[0x50];
    UnkGuiDisplayObject* marker;  // 0x50
};
static_assert(sizeof(UnkMapRegion_lb2866c) == 0x58, "UnkMapRegion_lb2866c size");

using UnkMapRegions_lb2866c = CRntSmallDictionary<CStrId, UnkMapRegion_lb2866c>;

// Whether the regions have this key.
static inline bool Contains(UnkMapRegions_lb2866c& regions, const CStrId& key) {
    return regions.Find(key) != regions.End();
}

// A callback: an object and a function to call on it.
struct UnkPromptCallback_lb2866c {
    UnkGlobalMap_lb2866c* object;
    void (*function)(UnkGlobalMap_lb2866c*);

    UnkPromptCallback_lb2866c(UnkGlobalMap_lb2866c* object_, void (*function_)(UnkGlobalMap_lb2866c*))
        : object(object_), function(function_) {}
    UnkPromptCallback_lb2866c(const UnkPromptCallback_lb2866c& other)
        : object(other.object), function(other.function) {}
};

// Shows the accept/back prompt with its two callbacks.
static inline void AskAcceptBack(UnkGuiDisplayObject* popup, const CStrId& text, const CStrId& accept,
                                 const CStrId& back, UnkPromptCallback_lb2866c on_accept,
                                 UnkPromptCallback_lb2866c on_back) {
    CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(popup), &text, &accept, &back,
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_accept),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_back), 0, -1.0f);
}

struct UnkGlobalMap_lb2866c {
    u8 pad_0x0[0x230];
    UnkGuiDisplayObject* popup;  // 0x230
    u8 pad_0x238[0x594 - 0x238];
    s32 state;  // 0x594
    f32 delay;  // 0x598
    u8 pad_0x59c[0x14];
    UnkMapRegions_lb2866c regions;  // 0x5b0
    u8 pad_0x5d8[0x10];
    UnkGuiDisplayObject* current;  // 0x5e8
    u8 pad_0x5f0[0x110];
    CStrId area;  // 0x700
    CStrId text;  // 0x708

    // The region with this key, or null.
    UnkMapRegion_lb2866c* Region(CStrId key) {
        if (!Contains(regions, key))
            return nullptr;
        return regions.Find(key);
    }
};
static_assert(__builtin_offsetof(UnkGlobalMap_lb2866c, text) == 0x708, "UnkGlobalMap_lb2866c layout");

// Where the prompt goes: above what is shown, below it, or in the middle when there is no room.
static inline f32 PromptOffset(f32 top, f32 bottom) {
    if (top > 0.4f)
        return top - fminf((bottom - 0.2f) * 0.5f, 0.15f) - 0.5f;
    if (bottom < 0.8f)
        return bottom + fminf((0.9f - bottom) * 0.5f, 0.15f) - 0.5f;
    return 0.0f;
}

void fn_7100b2866c(UnkGlobalMap_lb2866c* self, f32 dt) {
    bool expired = false;
    if (self->delay > 0.0f) {
        self->delay -= dt;
        expired = self->delay <= 0.0f;
    }
    switch (self->state) {
    case 1:
        if (!expired)
            return;
        fn_7100e98658(g_unk_7101d47310->field_0x2228, self->area);
        self->state = 2;
        self->delay = 1.0f;
        break;
    case 2:
        if (!expired)
            return;
        if (self->popup) {
            f32 offset;
            {
                CVector2D area_min = {0.0f, 0.0f};
                CVector2D area_max = {0.0f, 0.0f};
                UnkMapRegion_lb2866c* region = self->Region(self->area);
                fn_71011d0040(region->marker, &area_min, &area_max);
                CVector2D current_min = {0.0f, 0.0f};
                CVector2D current_max = {0.0f, 0.0f};
                fn_71011d0040(self->current, &current_min, &current_max);
                f32 top = current_min.y < area_min.y ? current_min.y : area_min.y;
                f32 bottom = current_max.y > area_max.y ? current_max.y : area_max.y;
                offset = PromptOffset(top, bottom) + 0.4f;
            }
            fn_71011ccd20(self->popup, offset);
            CStrId back("#GUI_B_BACK", true);
            CStrId accept("#GUI_A_ACCEPT", true);
            AskAcceptBack(self->popup, self->text, accept, back, UnkPromptCallback_lb2866c(self, fn_7100b2bc08),
                          UnkPromptCallback_lb2866c(self, fn_7100b2bc44));
        }
        self->state = 3;
        self->delay = -1.0f;
        break;
    }
}
