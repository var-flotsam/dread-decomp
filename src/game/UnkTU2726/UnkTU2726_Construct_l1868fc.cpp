// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's constructor. After the music trigger base
// it builds its strings, its callback and three arrays, clears its state, names itself "INGAME" and registers
// the callback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU39.h"
#include "game/UnkTU57.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;

extern void* g_unk_7101cb50f8[];
extern const char* g_unk_7101cb50e8;
extern const char* g_unk_7101cb50f0;
u32 fn_710118f8f0(char* p0, u32 p1);
void fn_7101186a80();

// A callback registered with a deferred set.
struct UnkIngameCallback_l1868fc {
    base::DeferredSet<void>* set;
    void* object;
    u32 (*fn)(char*, u32);

    UnkIngameCallback_l1868fc(void* object, u32 (*fn)(char*, u32)) : set(nullptr), object(object), fn(fn) {}

    void Unregister() {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
    }
};

struct UnkIngameMenu_l1868fc {
    void** vtable;
    CRntString name;  // 0x8
    u8 pad_0x38[0x18];
    bool field_0x50;
    CRntString field_0x58;
    CRntString field_0x88;
    CRntString field_0xb8;
    void* field_0xe8;
    WeakHandle* field_0xf0;
    WeakHandle* field_0xf8;
    WeakHandle* field_0x100;
    u8 field_0x108[0x30];
    base::DeferredSet<void> listeners;           // 0x138
    UnkIngameCallback_l1868fc callback;          // 0x1b8
    base::global::CRntVector<void**> lists[3];   // 0x1d0
    bool field_0x248;
    u8 pad_0x249[7];
    s32 field_0x250;
    WeakHandle* field_0x258;
    void* field_0x260;
    u8 pad_0x268[4];
    base::math::Matrix44 transform;  // 0x26c
    void* field_0x2b0;
    f32 field_0x2b8;
    bool field_0x2bc;
};
static_assert(__builtin_offsetof(UnkIngameMenu_l1868fc, callback) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkIngameMenu_l1868fc, transform) == 0x26c, "layout");
static_assert(__builtin_offsetof(UnkIngameMenu_l1868fc, field_0x2bc) == 0x2bc, "layout");

static inline void SetIdentity(base::math::Matrix44* matrix) {
    *matrix = base::math::Matrix44{};
    matrix->m[15] = 1.0f;
    matrix->m[10] = 1.0f;
    matrix->m[5] = 1.0f;
    matrix->m[0] = 1.0f;
}

void fn_71011868fc(UnkIngameMenu_l1868fc* self) {
    fn_7101186780(reinterpret_cast<UnkMusicTrigger*>(self));
    self->vtable = &g_unk_7101cb50f8[2];
    new (&self->field_0x58) CRntString(g_unk_7101cb50e8);
    new (&self->field_0x88) CRntString(g_unk_7101cb50f0);
    fn_710007e6c4(&self->field_0xb8);
    self->field_0xf0 = nullptr;
    self->field_0xf8 = nullptr;
    self->field_0x100 = nullptr;
    fn_710002f4e4(self->field_0x108);
    new (&self->callback) UnkIngameCallback_l1868fc(self, fn_710118f8f0);
    for (base::global::CRntVector<void**>& list : self->lists)
        new (&list) base::global::CRntVector<void**>(0xf);
    self->field_0x248 = false;
    self->field_0x250 = 0;
    self->field_0x258 = nullptr;
    self->field_0x260 = nullptr;
    SetIdentity(&self->transform);
    self->field_0x2b0 = nullptr;
    self->field_0x2b8 = -1.0f;
    self->field_0x2bc = false;
    CRntString_AssignCString(&self->name, "INGAME");
    self->field_0x50 = false;
    self->field_0xe8 = nullptr;
    self->callback.Unregister();
    self->callback.set = &self->listeners;
    fn_71004f3cf0(&self->listeners, &self->callback);
    fn_7101186a80();
}
