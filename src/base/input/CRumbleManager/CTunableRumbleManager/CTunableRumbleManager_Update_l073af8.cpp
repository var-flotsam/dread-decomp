// Unit 51 (CTunableRumbleManager): per-frame update. Applies the tunable strength scale, updates every effect
// and removes the ones that are done, each effect once. Names and layouts are placeholders.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRumbleTable_ovb0219;
struct UnkRumbleEffect_l073f48;
struct UnkRumbleManager;

void fn_710006fa8c(UnkRumbleTable_ovb0219* self, f32 scale);
bool fn_7100073da0(UnkRumbleManager* manager, UnkRumbleEffect_l073f48* effect);
void fn_7100073684(char* p0);

struct UnkRumbleEffectState_l073af8;
void fn_7100072038(UnkRumbleEffectState_l073af8* effect, f32 dt, void* arg);
struct UnkRumbleManagerState_l073af8;
void fn_710006f680(UnkRumbleManagerState_l073af8* self, f32 dt, void* arg);

struct UnkRumbleEffectState_l073af8 {
    u8 pad_0x0[0x9d];
    bool field_0x9d;
    bool field_0x9e;
    u8 pad_0x9f[4];
    bool finished;  // 0xa3
};
static_assert(__builtin_offsetof(UnkRumbleEffectState_l073af8, finished) == 0xa3, "finished");

struct UnkRumbleManagerState_l073af8 {
    u8 pad_0x0[0x20c8];
    f32 scale;  // 0x20c8
    u8 pad_0x20cc[0x8c];
    base::global::CRntVector<UnkRumbleEffectState_l073af8*> effects;  // 0x2158
    u8 pad_0x2180[0x68];
    u8 field_0x21e8[0x20];
    bool scale_pending;  // 0x2208
};
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, effects) == 0x2158, "effects");
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, field_0x21e8) == 0x21e8, "field_0x21e8");
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, scale_pending) == 0x2208, "scale_pending");

struct UnkTunable_l073af8 {
    u8 pad_0x0[0x24];
    f32 value;  // 0x24
};
extern UnkTunable_l073af8 g_unk_7101d586e8;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the effects to remove) and its guard.
struct UnkDoneStatic_l073af8 {
    u64 guard;
    base::global::CRntVector<UnkRumbleEffectState_l073af8*> done;  // 0x8
};
extern UnkDoneStatic_l073af8 g_unk_7101d58780 __attribute__((visibility("hidden")));

// Whether the vector holds `value`.
template <class T>
static inline bool Has(const base::global::CRntVector<T>& v, T value) {
    for (u32 i = 0; i < v.count; ++i) {
        if (v.data[i] == value)
            return true;
    }
    return false;
}

void fn_7100073af8(UnkRumbleManager* manager, f32 dt) {
    UnkRumbleManagerState_l073af8* self = reinterpret_cast<UnkRumbleManagerState_l073af8*>(manager);
    UnkRumbleTable_ovb0219* table = reinterpret_cast<UnkRumbleTable_ovb0219*>(self);
    if (self->scale != g_unk_7101d586e8.value)
        fn_710006fa8c(table, g_unk_7101d586e8.value);
    if (self->scale_pending) {
        fn_710006fa8c(table, self->scale);
        self->scale_pending = false;
    }
    void* arg = self->field_0x21e8;
    fn_710006f680(self, dt, arg);

    UnkDoneStatic_l073af8* state = &g_unk_7101d58780;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->done) base::global::CRntVector<UnkRumbleEffectState_l073af8*>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100073684), &state->done, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<UnkRumbleEffectState_l073af8*>& done = state->done;

    done.count = 0;
    for (UnkRumbleEffectState_l073af8* effect : self->effects) {
        if (effect) {
            fn_7100072038(effect, dt, arg);
            if (!effect->finished && effect->field_0x9d && !effect->field_0x9e)
                continue;
        }
        if (!Has(done, effect))
            done.PushBack(effect);
    }
    for (UnkRumbleEffectState_l073af8* effect : done)
        fn_7100073da0(reinterpret_cast<UnkRumbleManager*>(self), reinterpret_cast<UnkRumbleEffect_l073f48*>(effect));
    done.count = 0;
}
