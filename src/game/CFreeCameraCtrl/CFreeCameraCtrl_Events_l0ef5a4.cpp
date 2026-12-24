// CFreeCameraCtrl unit (tools/tu_map.py unit 2694): processes the queued input events, clearing the
// per-frame state, flagging the blackboard and refreshing on button presses and taking the axis values.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerDef.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1645.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

static inline const CGameBBPropID& Qid(UnkGameManagerDef& def) {
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, g_empty_str_id);
    return def.qid;
}

template <class T>
static inline void SetValue(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                            const base::reflection::CType* (*type)(), const T& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

struct UnkFreeCamEvent_l0ef5a4 {
    u32 code;
    s32 kind;
    u32 field_0x8;
    u32 value;
    u32 field_0x10;
};

struct UnkFreeCamFrame_l0ef5a4 {
    u8 field_0x0;
    u8 field_0x1;
    bool field_0x2;
    u8 field_0x3;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
};

struct UnkFreeCamTarget_l0ef5a4 {
    u8 pad_0x0[0x270];
    bool field_0x270;
};

struct UnkFreeCamHolder_l0ef5a4 {
    u8 pad_0x0[0x10];
    UnkFreeCamTarget_l0ef5a4* target;
};

struct UnkFreeCameraCtrl_l0ef5a4 {
    u8 pad_0x0[0xb0];
    UnkFreeCamHolder_l0ef5a4* holder;  // 0xb0
    u8 pad_0xb8[0x1d0];
    UnkFreeCamEvent_l0ef5a4 events[(0xbe8 - 0x288) / 0x14];  // 0x288
    u32 event_count;                                         // 0xbe8
    u8 pad_0xbec[4];
    UnkFreeCamFrame_l0ef5a4 frame;  // 0xbf0

    UnkFreeCamEvent_l0ef5a4& Event(s32 index) { return events[index]; }
};
static_assert(__builtin_offsetof(UnkFreeCameraCtrl_l0ef5a4, events) == 0x288, "");
static_assert(__builtin_offsetof(UnkFreeCameraCtrl_l0ef5a4, event_count) == 0xbe8, "");
static_assert(__builtin_offsetof(UnkFreeCameraCtrl_l0ef5a4, frame) == 0xbf0, "");

void fn_71010ef7b8(UnkFreeCameraCtrl_l0ef5a4* self);

void fn_71010ef5a4(UnkFreeCameraCtrl_l0ef5a4* self) {
    self->frame.field_0x10 = 0;
    self->frame.field_0xc = 0;
    self->frame.field_0x8 = 0;
    u32 count = self->event_count;
    self->frame.field_0x4 = 0;
    self->frame.field_0x3 = 0;
    self->frame.field_0x2 = false;
    self->frame.field_0x1 = 0;
    self->frame.field_0x0 = 0;
    for (u32 i = 0; i != count; i++) {
        UnkFreeCamEvent_l0ef5a4& ev = self->Event(i);
        if (ev.kind == 1) {
            u32 code = ev.code;
            if (code == 1 || code == 2 || code == 0x800 || code == 0x400) {
                UnkGameManager* manager = g_unk_7101d47310;
                SetValue(&manager->field_0x968, GameManagerIdTable().field_0x1148,
                         Qid(reinterpret_cast<UnkGameManagerDef&>(g_unk_7172758df0)),
                         base::reflection::ValueType<bool>, true);
                fn_71010ef7b8(self);
                self->holder->target->field_0x270 = false;
            }
        }
        if (ev.kind == 2 && ev.code == 0x200)
            self->frame.field_0x2 = true;
        if (ev.code == 0x400000)
            self->frame.field_0x4 = ev.value;
        else if (ev.code == 0x800000)
            self->frame.field_0x8 = ev.value;
    }
    self->event_count = 0;
}
