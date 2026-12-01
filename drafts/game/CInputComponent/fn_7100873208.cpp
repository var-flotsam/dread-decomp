// CInputComponent's unit: per-frame update. Collects the actions bound to the pressed buttons into
// events, sends them to the listeners, folds them into two stick vectors and normalizes those.
// Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CActorComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkActionOwner_l872d00;
void fn_7100872d00(u32 buttons, UnkActionOwner_l872d00* owner);
void fn_710086f6a8(void* list, f32 dt);
bool fn_710087017c(void* state);
bool fn_7100870200(void* state, u32 action);
bool fn_7100870280(void* state);
bool fn_7100870258(void* state);
const base::reflection::CClass* fn_7100c28ce8();  // CCharClassIgnoreClearNormalizedAnalogInputTrack::refl_GetClass

struct UnkInputEvent_l873208 {
    u32 action;
    u32 kind;
    u32 arg;
    bool ignored;
    f32 time;
    bool field_0x14;
    f32 value;
};

struct UnkInputBinding_l873208 {
    u32 buttons;
    u32 mode;
    u32 arg;
    f32 value;
    u32 field_0x10;
};

struct UnkInputOwnerInfo_l873208 {
    u8 pad_0x0[0x70];
    s32 mode;
};

struct UnkInputOwner_l873208 {
    u8 pad_0x0[0x1b8];
    UnkInputOwnerInfo_l873208* info;
    u8 pad_0x1c0[0x220 - 0x1c0];
    UnkAnimationComponent* character_class;
};

struct UnkInputListenerOwner_l873208 {
    u8 pad_0x0[0x30];
    UnkInputListenerOwner_l873208* field_0x30_unused;
};

struct UnkInputActor_l873208 {
    u8 pad_0x0[0x30];
    struct {
        u8 pad_0x0[0x1d8];
    }* field_0x30;
};

struct UnkInputListenerData_l873208 {
    u8 pad_0x0[0x38];
    u32 capacity;
    u32 count;
    UnkInputEvent_l873208* data;
    void* target;  // 0x48
};

struct UnkInputListenerNode_l873208 {
    UnkInputListenerData_l873208* data;
    UnkInputListenerNode_l873208* next;
};

struct UnkInputKeyNode_l873208 {
    u8 pad_0x0[0x10];
    UnkInputKeyNode_l873208* next;
};

struct UnkStickVector_l873208 {
    f32 x;
    f32 y;
    f32 magnitude;
};

struct UnkInputComponent_l873208 {
    u8 pad_0x0[0x30];
    UnkInputOwner_l873208* owner;
    u8 pad_0x38[0x78 - 0x38];
    UnkInputBinding_l873208 bindings[1];
    u8 pad_0x8c[0x9d8 - 0x8c];
    s32 binding_count;
    u8 pad_0x9dc[0x9e0 - 0x9dc];
    u32 mask_kind1;
    u32 mask_kind2;
    u32 mask_kind3;
    base::math::CVector2D stick;
    f32 magnitude;
    base::math::CVector2D prev_stick;
    f32 prev_magnitude;
    base::math::CVector2D stick2;
    f32 magnitude2;
    u8 pad_0xa10[0xa48 - 0xa10];
    u32 event_capacity;
    u32 event_count;
    UnkInputEvent_l873208* events;
    u8 pad_0xa58[0xa90 - 0xa58];
    u32 action_capacity;
    u32 action_count;
    u32* actions;
    u8 pad_0xaa0[0xab0 - 0xaa0];
    UnkInputListenerNode_l873208* listeners;
    u8 pad_0xab8[0xad0 - 0xab8];
    u8 state[0xb10 - 0xad0];
    UnkGuiKeyList keys_b10;
    u8 pad_0xb40[0xbc0 - 0xb40];
    UnkGuiKeyList keys_bc0;
    u8 pad_0xbf0[0xc70 - 0xbf0];
    u8 list_c70[1];
};

static_assert(__builtin_offsetof(UnkInputComponent_l873208, binding_count) == 0x9d8, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, stick) == 0x9ec, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, prev_magnitude) == 0xa00, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, event_count) == 0xa4c, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, actions) == 0xa98, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, state) == 0xad0, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l873208, keys_bc0) == 0xbc0, "layout");

// True when the owner's character class ignores the input track, or the state ignores `action`.
static inline bool IsIgnored(UnkInputComponent_l873208* self, u32 action) {
    UnkAnimationComponent* cls = self->owner->character_class;
    if (cls && fn_710117b348(cls, fn_7100d0d6d8()))
        return true;
    return fn_7100870200(self->state, action);
}

// True when input is switched off: ignored by the class, in a locked mode or blocked by the state.
static inline bool IsBlocked(UnkInputComponent_l873208* self) {
    UnkAnimationComponent* cls = self->owner->character_class;
    if (cls && fn_710117b348(cls, fn_7100d0d6d8()))
        return true;
    UnkInputOwnerInfo_l873208* info = self->owner->info;
    if (info && info->mode == 2)
        return true;
    return fn_710087017c(self->state);
}

static inline void PushEvent(UnkInputComponent_l873208* self, u32 action, u32 arg, u32 kind, f32 dt, f32 value) {
    if (self->event_count < self->event_capacity) {
        UnkInputEvent_l873208 ev;
        ev.action = action;
        ev.kind = kind;
        ev.arg = arg;
        ev.ignored = IsIgnored(self, action);
        ev.time = dt;
        ev.field_0x14 = true;
        ev.value = value;
        self->events[self->event_count] = ev;
        self->event_count++;
    }
}

static inline void NormalizeStick(base::math::CVector2D& v, f32& magnitude) {
    f32 len = __builtin_sqrtf(v.x * v.x + v.y * v.y);
    magnitude = len;
    if (len + 0.001f < 0.0f || len + -0.001f > 0.0f) {
        v.x = v.x / len;
        v.y = v.y / len;
        f32 m = !(len >= 1.0f) ? len : 1.0f;
        magnitude = len > -1.0f ? m : -1.0f;
    }
}

void fn_7100873208(UnkInputComponent_l873208* self, f32 dt) {
    if (!fn_710002fb70(&self->keys_b10)) {
        self->prev_magnitude = self->magnitude;
        self->prev_stick = self->stick;
    }
    f32 zero_x = g_unk_7101647780.x;
    f32 zero_y = g_unk_7101647780.y;
    self->stick.x = zero_x;
    self->magnitude = 0.0f;
    self->stick.y = zero_y;
    self->stick2.x = zero_x;
    self->stick2.y = zero_y;
    self->magnitude2 = 0.0f;
    if (!fn_710024fbc8(self)) {
        self->binding_count = 0;
        return;
    }
    fn_710086f6a8(self->state, dt);
    if (IsBlocked(self)) {
        self->binding_count = 0;
        return;
    }
    self->mask_kind3 = 0;
    self->mask_kind1 = 0;
    self->mask_kind2 = 0;
    if (!IsBlocked(self)) {
        s32 count = self->binding_count;
        self->event_count = 0;
        self->action_count = 0;
        for (s32 i = 0; i < count; i++) {
            UnkInputBinding_l873208* b = &self->bindings[i];
            fn_7100872d00(b->buttons, reinterpret_cast<UnkActionOwner_l872d00*>(reinterpret_cast<u8*>(self) + 0xa58));
            for (u32 j = 0; j < self->action_count; j++) {
                switch (self->actions[j]) {
                case 1: {
                    f32 value = b->value;
                    bool blocked = IsIgnored(self, 1) || (fn_7100870280(self->state) && value < 0.0f) ||
                                   (fn_7100870258(self->state) && value > 0.0f);
                    if (blocked) {
                        self->stick.x = 0.0f;
                        value = 0.0f;
                    } else {
                        self->stick.x = value;
                    }
                    if (value != 0.0f) {
                        PushEvent(self, self->actions[j], b->arg, b->mode, dt, value);
                    } else if (b->mode == 2 || b->mode == 3) {
                        PushEvent(self, self->actions[j], b->arg, 3, dt, 0.0f);
                    }
                    continue;
                }
                case 2:
                    if (!IsIgnored(self, 2))
                        self->stick.y = b->value;
                    break;
                case 0x10000:
                    if (!IsIgnored(self, 0x10000))
                        self->stick2.x = b->value;
                    break;
                case 0x20000:
                    if (!IsIgnored(self, 0x20000))
                        self->stick2.y = b->value;
                    break;
                default:
                    break;
                }
                PushEvent(self, self->actions[j], b->arg, b->mode, dt, b->value);
            }
            self->action_count = 0;
        }
        for (u32 k = 0; k < self->event_count; k++) {
            UnkInputEvent_l873208* ev = &self->events[k];
            if (!ev->ignored) {
                for (UnkInputListenerNode_l873208* n = self->listeners; n; n = n->next) {
                    UnkInputListenerData_l873208* l = n->data;
                    void* target = l->target;
                    if (target && fn_710024fbc8(target) && l->count < l->capacity) {
                        l->data[l->count] = *ev;
                        l->count++;
                    }
                }
            }
            if (!ev->ignored) {
                switch (ev->kind) {
                case 1:
                    self->mask_kind1 |= ev->action;
                    break;
                case 2:
                    self->mask_kind2 |= ev->action;
                    break;
                case 3:
                    self->mask_kind3 |= ev->action;
                    break;
                }
            }
        }
    }
    self->binding_count = 0;
    NormalizeStick(self->stick, self->magnitude);
    NormalizeStick(self->stick2, self->magnitude2);
    fn_7100874460(self->list_c70, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    if (fn_710002fb70(&self->keys_bc0)) {
        UnkAnimationComponent* cls = self->owner->character_class;
        if (!(cls && fn_710117b348(cls, fn_7100c28ce8()))) {
            f32 px = self->prev_stick.x;
            f32 x = self->stick.x;
            if ((self->prev_magnitude == 0.0f && self->magnitude > 0.0f) || (px == 0.0f && x != 0.0f) ||
                (px < 0.0f && x > 0.0f) || (px > 0.0f && x < 0.0f)) {
                for (UnkInputKeyNode_l873208* n = reinterpret_cast<UnkInputKeyNode_l873208*>(self->keys_bc0.head); n; n = n->next)
                    fn_710002ffb4(&self->keys_b10, reinterpret_cast<base::global::CStrId*>(n));
            }
        }
    }
    self->prev_magnitude = self->magnitude;
    self->prev_stick = self->stick;
    if (fn_710002fb70(&self->keys_b10)) {
        self->stick.x = 0.0f;
        self->stick.y = 0.0f;
        self->magnitude = 0.0f;
    }
}
