// Unit 2571 of tools/tu_map.py (CTunableProgressStatManager's): steps the list of messages of
// src/game/UnkTU2571/UnkTU2571_Advance_lec9b60.cpp by `dt`: the background and the text fade in, the arrow blinks until
// a button is pressed, both fade out, and the list goes on to its next entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkGuiS7.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkSingleton2595_b0225.h"
#include "game/UnkInputHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2747.h"
#include "game/nn/time.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

struct UnkVideoManager_f020d4;
void fn_7100f020d4(UnkVideoManager_f020d4* self, u32 id);
struct UnkLabelFontView_b0035;
u32 fn_71011ef554(UnkLabelFontView_b0035* self);  // The label's line count.
struct UnkVideoStep_lec9b60;
void fn_7100ec9b60(UnkVideoStep_lec9b60* self);

template <class T, u64 Size, void (*Ctor)(T*)>
static inline T* Singleton(T*& instance) {
    T* p = instance;
    if (!p) {
        p = static_cast<T*>(AllocateObject(Size, 0x3f));
        Ctor(p);
        instance = p;
    }
    return p;
}

// The controller source the input holder's first word points at.
struct UnkPadSource_lec9e38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual bool IsPressed(u32 button, u32 pad);
};

// An entry: a video's id, then its caption's text id.
struct UnkMessage_lec9e38 {
    u32 video;
    f32 duration;
    base::global::CStrId text;  // 0x8
};

struct UnkBackgroundRender_lec9e38 {
    u8 pad_0x0[0x78];
    void* field_0x78;  // takes a colour (fn_710019c564)
};

struct UnkBackground_lec9e38 {
    u8 pad_0x0[0x18];
    u8 toggle[0x160];                     // 0x18
    UnkBackgroundRender_lec9e38* render;  // 0x178
};

enum UnkMessageState_lec9e38 : u32 {
    kStart = 0,
    kFadeInBackground = 1,
    kWaitForEnd = 2,
    kFadeInText = 3,
    kHold = 4,
    kWaitForButton = 5,
    kFadeOut = 6,
    kNext = 7,
};

struct UnkMessages_lec9e38 {
    u8 pad_0x0[8];
    u32 count;  // 0x8
    u8 pad_0xc[0x1c];
    u32 index;                          // 0x28
    u32 state;                          // 0x2c
    UnkBackground_lec9e38* background;  // 0x30
    UnkGuiDisplayObject* label;         // 0x38
    UnkGuiDisplayObject* arrow;         // 0x40
    f32 time_left;                      // 0x48
    f32 arrow_alpha;                    // 0x4c, what the arrow blinks to
    f32 blink_time;                     // 0x50
    f32 hold_time;                      // 0x54
    bool playing;                       // 0x58
    bool enabled;                       // 0x59
    f32 fade_time;                      // 0x5c

    void ShowBackground(bool on) { fn_710020ac34(reinterpret_cast<UnkToggle*>(background->toggle), on); }
    void SetBackgroundAlpha(f32 alpha) { fn_710019c564(background->render->field_0x78, 0.0f, 0.0f, 0.0f, alpha); }
};
static_assert(__builtin_offsetof(UnkMessages_lec9e38, fade_time) == 0x5c, "layout");

static const f32 kFadeDuration = 0.5f;
static const f32 kBackgroundAlpha = 0.75f;
static const u32 kAnyPad = 0xfd;

struct UnkWhite_lec9e38 {
    f32 r, g, b, a;
};

static inline void SetWhite(UnkGuiDisplayObject* object, f32 alpha) {
    const UnkWhite_lec9e38 color = {1.0f, 1.0f, 1.0f, alpha};
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(object),
                           reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline f32 NotNegative(f32 t) {
    return t < 0.0f ? 0.0f : t;
}

static inline f32 Clamp01(f32 t) {
    return t <= 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return (1.0f - t) * from + t * to;
}

void fn_7100ec9e38(UnkSingleton2595_b0225* singleton, f32 dt) {
    auto* self = reinterpret_cast<UnkMessages_lec9e38*>(singleton);
    if (!self->enabled || !self->playing)
        return;

    auto* pad = reinterpret_cast<UnkPadSource_lec9e38*>(
        Singleton<UnkInputHolder, 0x48, fn_710006cd9c>(g_unk_7101d47340)->input);
    const bool pressed = pad->IsPressed(0x400, kAnyPad) || pad->IsPressed(1, kAnyPad) ||
                         pad->IsPressed(0x800, kAnyPad) || pad->IsPressed(2, kAnyPad);

    auto* list = reinterpret_cast<UnkVideoList_b0166*>(self);
    auto* message = reinterpret_cast<UnkMessage_lec9e38*>(fn_7100ec9780(list, self->index));
    self->time_left -= dt;
    switch (self->state) {
    case kStart:
        self->ShowBackground(true);
        self->SetBackgroundAlpha(1.0f);
        self->fade_time = kFadeDuration;
        self->state = kFadeInBackground;
        break;
    case kFadeInBackground:
        self->ShowBackground(true);
        if (self->fade_time > 0.0f) {
            self->fade_time = NotNegative(self->fade_time - dt);
            self->SetBackgroundAlpha(NotNegative(self->fade_time / kFadeDuration));
        } else {
            self->state = kWaitForEnd;
        }
        break;
    case kWaitForEnd:
        self->ShowBackground(false);
        if (self->time_left <= 1.15151513f) {
            self->state = kFadeInText;
            fn_71011ecfbc(static_cast<UnkGuiLabel*>(self->label), message->text);
            fn_71011cdce8(self->label, true);
            fn_71011cdc30(self->label, true);
            self->label->vf_0xa0();
            SetWhite(self->label, 0.0f);
            self->SetBackgroundAlpha(0.0f);
            self->fade_time = kFadeDuration;
        }
        break;
    case kFadeInText:
        if (self->fade_time <= 0.151515156f) {
            fn_7100f020d4(reinterpret_cast<UnkVideoManager_f020d4*>(
                              Singleton<UnkVideoManager, 0x150, fn_7100ef3494>(g_unk_7101d47320)),
                          message->video);
        }
        self->ShowBackground(true);
        if (self->fade_time > 0.0f) {
            self->fade_time = NotNegative(self->fade_time - dt);
            const f32 fade = NotNegative(self->fade_time / kFadeDuration);
            if (self->index == 0 ||
                reinterpret_cast<UnkMessage_lec9e38*>(fn_7100ec9780(list,
                                                                    self->index - 1))->video != message->video)
                self->SetBackgroundAlpha((1.0f - fade) * kBackgroundAlpha);
            SetWhite(self->label, 1.0f - fade);
        } else {
            self->state = kHold;
            self->hold_time = 2.0f;
        }
        break;
    case kHold:
        self->hold_time -= dt;
        if (self->hold_time < 0.0f) {
            self->state = kWaitForButton;
            self->hold_time = 0.0f;
            self->arrow_alpha = 1.0f;
            self->blink_time = kFadeDuration;
        }
        break;
    case kWaitForButton: {
        self->ShowBackground(true);
        fn_71011cdce8(self->arrow, false);
        fn_71011cdc30(self->arrow, false);
        const base::math::CVector2D position = {
            0.82f,
            (s32)fn_71011ef554(reinterpret_cast<UnkLabelFontView_b0035*>(self->label)) * 0.02f + 0.5f};
        fn_71011cde64(self->arrow, &position, 0, 0);
        fn_71011cdce8(self->arrow, true);
        fn_71011cdc30(self->arrow, true);
        self->blink_time -= dt;
        f32 alpha;
        if (self->blink_time < 0.0f) {
            self->blink_time = kFadeDuration;
            alpha = self->arrow_alpha;
            self->arrow_alpha = 1.0f - alpha;
        } else {
            const f32 t = Clamp01(self->blink_time / kFadeDuration);
            alpha = Lerp(self->arrow_alpha, 1.0f - self->arrow_alpha, t);
        }
        SetWhite(self->arrow, alpha);
        if (pressed) {
            fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01a8), self->arrow);
            self->state = kFadeOut;
            self->fade_time = kFadeDuration;
        }
        break;
    }
    case kFadeOut:
        self->ShowBackground(true);
        if (self->fade_time > 0.0f) {
            self->fade_time = NotNegative(self->fade_time - dt);
            const f32 alpha = NotNegative(self->fade_time / kFadeDuration);
            if (self->index >= self->count - 1 ||
                reinterpret_cast<UnkMessage_lec9e38*>(fn_7100ec9780(list,
                                                                    self->index + 1))->video != message->video)
                self->SetBackgroundAlpha((2.0f - alpha) * kBackgroundAlpha);
            SetWhite(self->label, alpha);
            fn_71011cfba8(self->arrow, alpha);
        } else {
            self->state = kNext;
        }
        break;
    case kNext:
        self->ShowBackground(true);
        fn_7100ec9b60(reinterpret_cast<UnkVideoStep_lec9b60*>(self));
        break;
    }
}
