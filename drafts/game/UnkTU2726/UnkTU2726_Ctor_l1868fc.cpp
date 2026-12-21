// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's constructor. After the music trigger base
// it sets the vtable, builds its strings, the three arrays and the callback, clears its state, names its mode
// "INGAME" and registers the callback with its deferred set. Names and layouts are placeholders.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntString;

extern void* g_unk_7101cb50f8[];
extern const char* g_unk_7101cb50e8;
extern const char* g_unk_7101cb50f0;
u32 fn_710118f8f0(char* p0, u32 p1);
void fn_7101186a80();

struct UnkIngameMenuBase_l1868fc {
    void** vtable;
    u8 pad_0x8[0x48];
    bool field_0x50;
    u8 pad_0x51[7];

    UnkIngameMenuBase_l1868fc() {
        fn_7101186780(reinterpret_cast<UnkMusicTrigger*>(this));
        vtable = &g_unk_7101cb50f8[2];
    }
};

struct UnkIngameCallback_l1868fc {
    base::DeferredSet<void>* set;
    void* object;
    u32 (*fn)(char*, u32);
};

struct UnkVec2_l1868fc {
    f32 x, y;
};

struct UnkIngameMenu_l1868fc : UnkIngameMenuBase_l1868fc {
    CRntString field_0x58;
    CRntString field_0x88;
    CRntString field_0xb8;
    void* field_0xe8;
    void* field_0xf0;
    void* field_0xf8;
    void* field_0x100;
    u8 field_0x108[0x30];
    base::DeferredSet<void> deferred;  // 0x138
    UnkIngameCallback_l1868fc callback;  // 0x1b8
    base::global::CRntVector<void**> lists[3];  // 0x1d0
    bool field_0x248;
    u8 pad_0x249[7];
    u32 field_0x250;
    u8 pad_0x254[4];
    u64 field_0x258;
    u64 field_0x260;
    u8 pad_0x268[4];
    f32 field_0x26c;
    u64 field_0x270;
    u64 field_0x278;
    UnkVec2_l1868fc field_0x280;
    u64 field_0x288;
    UnkVec2_l1868fc field_0x290;
    u64 field_0x298;
    u64 field_0x2a0;
    u8 pad_0x2a8[0x0];
    f32 field_0x2a8;
    u8 pad_0x2ac[4];
    u64 field_0x2b0;
    f32 field_0x2b8;
    bool field_0x2bc;
    u8 pad_0x2bd[3];

};

void fn_71011868fc(UnkIngameMenu_l1868fc* self) {
    new (static_cast<UnkIngameMenuBase_l1868fc*>(self)) UnkIngameMenuBase_l1868fc;
    new (&self->field_0x58) CRntString(g_unk_7101cb50e8);
    new (&self->field_0x88) CRntString(g_unk_7101cb50f0);
    new (&self->field_0xb8) CRntString;
    self->field_0xf8 = nullptr;
    self->field_0x100 = nullptr;
    self->field_0xf0 = nullptr;
    fn_710002f4e4(self->field_0x108);
    for (base::global::CRntVector<void**>& list : self->lists)
        new (&list) base::global::CRntVector<void**>(0xf);
    self->callback.fn = fn_710118f8f0;
    self->callback.set = nullptr;
    self->callback.object = self;
    self->field_0x2a8 = 1.0f;
    self->field_0x26c = 1.0f;
    self->field_0x248 = false;
    self->field_0x250 = 0;
    self->field_0x270 = 0;
    self->field_0x278 = 0;
    self->field_0x288 = 0;
    self->field_0x280 = {1.0f, 0.0f};
    self->field_0x290 = {0.0f, 1.0f};
    self->field_0x298 = 0;
    self->field_0x2a0 = 0;
    self->field_0x258 = 0;
    self->field_0x260 = 0;
    self->field_0x2b0 = 0;
    self->field_0x2b8 = -1.0f;
    self->field_0x2bc = false;
    CRntString_AssignCString(reinterpret_cast<CRntString*>(self->pad_0x8), "INGAME");
    self->field_0x50 = false;
    self->field_0xe8 = nullptr;
    if (self->callback.set) {
        fn_71004f3ea4(self->callback.set, &self->callback);
        self->callback.set = nullptr;
    }
    self->callback.set = &self->deferred;
    fn_71004f3cf0(&self->deferred, &self->callback);
    fn_7101186a80();
}
