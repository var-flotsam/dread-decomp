// Unit 2545 (tools/tu_map.py): tallies each row's time into the running total, one row every 1.5 seconds,
// with a tick sound while the total moves, then (or when skipped) moves to state 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include "base/UnkStrIdPathRecord_b48.h"

#include "base/UnkCountedArray.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkHms.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2545.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU32.h"
#include "game/UnkTU58.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkPanel_b0277;
struct UnkIdPair;
struct UnkDropTarget;
struct UnkWideStr_0x20;
using UnkGuiObj = UnkGuiDisplayObject;

extern UnkStrIdPathRecord_b48 g_unk_71727bdfa8 __attribute__((visibility("hidden")));

struct UnkFlowState_ldd82a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkFlowMachine_ldd82a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkFlowState_ldd82a8* previous, UnkFlowState_ldd82a8* next);  // after entering
    virtual void vf_0x28(UnkFlowState_ldd82a8* current, UnkFlowState_ldd82a8* next);   // after leaving

    u64 field_0x8;
    UnkFlowState_ldd82a8* current;
    UnkFlowState_ldd82a8* previous;
    base::UnkCountedArray<UnkFlowState_ldd82a8*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 9;

    UnkFlowState_ldd82a8* FindState(s32 id) { return base::FindState(states, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkFlowState_ldd82a8* cur = current;
        if (!cur || cur->id != id) {
            if (UnkFlowState_ldd82a8* next = FindState(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkTallyText_ldd78f4 {
    UnkGuiText text;
    explicit UnkTallyText_ldd78f4(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    ~UnkTallyText_ldd78f4() { fn_7100066e44(this); }
};

struct UnkTallyIds_ldd78f4 {
    UnkStrIdPathRecord_b48 record;
    UnkTallyIds_ldd78f4(const UnkStrIdPathRecord_b48* src) { fn_7100027464(&record, src); }
    ~UnkTallyIds_ldd78f4() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }
};

struct UnkTallyRow_ldd78f4 {
    UnkGuiObj* label;  // the row's remaining time
    UnkGuiObj* icon;
    u8 pad_0x10[0x10];
    f32 seconds;
    u8 pad_0x24[0x4];
};

struct UnkTally_ldd78f4 : UnkFlowMachine_ldd82a8 {
    u32 field_0xac;
    f32 time;
    u8 pad_0xb4[0xc8 - 0xb4];
    f32 field_0xc8;
    u8 pad_0xcc[0xd4 - 0xcc];
    f32 field_0xd4;
    u8 pad_0xd8[0xe0 - 0xd8];
    bool field_0xe0;
    u8 pad_0xe1[0x148 - 0xe1];
    UnkGuiObj* totalLabel;
    u8 pad_0x150[0x198 - 0x150];
    UnkTallyRow_ldd78f4 rows[5];
    u32 rowCount;
    u8 pad_0x264[0x269 - 0x264];
    bool skip;
};
static_assert(__builtin_offsetof(UnkTally_ldd78f4, time) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkTally_ldd78f4, rows) == 0x198, "layout");
static_assert(__builtin_offsetof(UnkTally_ldd78f4, rowCount) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkTally_ldd78f4, skip) == 0x269, "layout");

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : (!(v >= 1.0f) ? v : 1.0f);
}

static inline void SetLabelText(UnkGuiObj* label, const UnkGuiText& text) {
    fn_71011cdce8(label, false);
    fn_71011cdc30(label, false);
    fn_71011ec468(static_cast<UnkGuiLabel*>(label), text, false);
    fn_71011cdce8(label, true);
    fn_71011cdc30(label, true);
}

static const u32 kMaxSeconds = 359999;  // 99:59:59

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100dd78f4(UnkTally_ldd78f4* self, f32 dt) {
    fn_7100dd60fc(reinterpret_cast<UnkPanel_b0277*>(self));
    self->time += dt;
    f32 duration = self->rowCount * 1.5f;
    char buf[0x80];
    UnkHms hms;
    if (self->rowCount != 0) {
        f32 step = 0.5f / duration;
        f32 total = self->field_0xe0 ? self->field_0xc8 : self->field_0xd4;
        bool ticked = false;
        for (u32 i = 0; i < self->rowCount; i++) {
            UnkTallyRow_ldd78f4& row = self->rows[i];
            f32 t = Clamp01((self->time - i * 1.5f) / 1.5f);
            f32 fill = Clamp01(t / step);
            f32 fade = 1.0f - Clamp01((t - (step + step)) / step);
            f32 previous = total;
            total += row.seconds * fill;
            bool moving = (fill > 0.0f) & (fill < 1.0f);
            u32 before = previous;
            u32 now = total;
            ticked |= moving & (before < now);

            fn_7100081040(now < kMaxSeconds ? now : kMaxSeconds, &hms);
            sprintf(buf, "%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
            {
                UnkTallyText_ldd78f4 text(buf);
                fn_71011cdce8(self->totalLabel, false);
                fn_71011cdc30(self->totalLabel, false);
                fn_71011ec468(static_cast<UnkGuiLabel*>(self->totalLabel), text.text, false);
                fn_71011cdce8(self->totalLabel, true);
                fn_71011cdc30(self->totalLabel, true);
            }

            u32 left = (1.0f - fill) * row.seconds;
            fn_7100081040(left < kMaxSeconds ? left : kMaxSeconds, &hms);
            sprintf(buf, "+%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
            {
                UnkTallyText_ldd78f4 text(buf);
                SetLabelText(row.label, text.text);
            }
            fn_71011cfba8(row.label, fade);
            fn_71011cfba8(row.icon, fade);
        }
        if (ticked) {
            UnkDropTarget* target = g_unk_7101d47318;
            UnkTallyIds_ldd78f4 ids(&g_unk_71727bdfa8);
            CSoundManager_PlayPresetFromIdPath(target, reinterpret_cast<const UnkStrIdPathPair*>(&ids), nullptr, false);
        }
    }
    if (self->time >= duration || self->skip)
        self->RequestState(8);
}
