// GUI::CMainMenu's unit (tools/tu_map.py unit 1687): fn_7100b34488 is the menu's constructor: the display
// object base (fn_71011d8d24), then the members its destructor (fn_7100b34700) tears down, in order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU57.h"
#include "types.h"

extern char g_unk_7101a9cec0[];
extern char g_unk_7101a9cfe0[];
extern char g_unk_7101a9d028[];
extern char g_unk_7101a9d148[];
extern char g_unk_7101a9d100[];
extern char g_unk_7101a9d1d8[];
extern char g_unk_7101a9cf98[];
extern char g_unk_7101a9ccd8[];
extern char g_unk_7101a9cd20[];
extern char g_unk_7101a9cf08[];  // the reference pair's vtable
extern char g_unk_7101a9d070[];
extern char g_unk_7101a9ce78[];
extern char g_unk_7101a9cf50[];
extern char g_unk_7101a9d0b8[];
extern char g_unk_7101a9cc90[];

void fn_7100b3686c();
void fn_7100b36874();
void fn_7100b52434(void* self);

// A one-word listener; each member has a vtable of its own.
struct UnkMainMenuListener_lb34488 {
    char* vtable;
    u64 field_0x8;

    UnkMainMenuListener_lb34488(char* table) : field_0x8(0) { vtable = table + 0x10; }
};

struct UnkMainMenuCallback_lb34488 {
    void* set;
    void* owner;
    void (*fn)();

    UnkMainMenuCallback_lb34488(void* owner, void (*fn)()) : set(nullptr), owner(owner), fn(fn) {}
};

struct UnkMainMenuRange_lb34488 {
    u64 field_0x0 = 0;
    s64 field_0x8 = -1;
    u64 field_0x10 = 0;
    u64 field_0x18 = 0;

};

struct UnkMainMenuSlots_lb34488 {
    u64 values[23];
    u32 count;
    f32 field_0xbc;

    UnkMainMenuSlots_lb34488() : values{}, count(0), field_0xbc(-1.0f) {}
};

struct UnkMainMenuMember3e0_lb34488 {
    UnkMainMenuListener_lb34488 listener{g_unk_7101a9ccd8};
    u32 field_0x10 = 0;
    u32 field_0x14 = 0xd;
    UnkMainMenuSlots_lb34488 field_0x18;
    UnkMainMenuRange_lb34488 field_0xd8;
};
static_assert(sizeof(UnkMainMenuMember3e0_lb34488) == 0xf8, "layout");

struct UnkMainMenuRefPair_lb34488 {
    UnkMainMenuListener_lb34488 listener{g_unk_7101a9cf08};
    void* field_0x10 = nullptr;
    void* field_0x18 = nullptr;
};

struct UnkMainMenuString_lb34488 {
    u8 storage[0x30];  // a base::global::CRntString

    UnkMainMenuString_lb34488() { fn_710007e6c4(this); }
};

struct alignas(8) UnkMainMenuMember2f8_lb34488 {
    u8 storage[0x48];

    UnkMainMenuMember2f8_lb34488() { fn_7100b52434(this); }
};

struct UnkMainMenuBase_lb34488 {
    char* vtable;
    u8 pad_0x8[0x228];

    UnkMainMenuBase_lb34488() {
        fn_71011d8d24(this);
        vtable = g_unk_7101a9c0f0 + 0x10;
    }
};

struct UnkMainMenu_lb34488 : UnkMainMenuBase_lb34488 {
    UnkMainMenuCallback_lb34488 field_0x230{this, fn_7100b3686c};
    UnkMainMenuCallback_lb34488 field_0x248{this, fn_7100b36874};
    bool field_0x260 = false;
    void* field_0x268 = nullptr;
    void* field_0x270 = nullptr;
    u8 pad_0x278[0xc];
    f32 field_0x284 = -1.0f;
    UnkMainMenuString_lb34488 field_0x288;
    base::global::CRntVector<void*> field_0x2b8{0xf};
    UnkMainMenuListener_lb34488 field_0x2e0{g_unk_7101a9cec0};
    u32 field_0x2f0 = 0;
    UnkMainMenuMember2f8_lb34488 field_0x2f8;
    UnkMainMenuListener_lb34488 field_0x340{g_unk_7101a9cfe0};
    UnkMainMenuListener_lb34488 field_0x350{g_unk_7101a9d028};
    u8 pad_0x360[0x10];
    UnkMainMenuRange_lb34488 field_0x370;
    u64 field_0x390 = 0;
    UnkMainMenuListener_lb34488 field_0x398{g_unk_7101a9d148};
    u8 pad_0x3a8[0x8];
    UnkMainMenuListener_lb34488 field_0x3b0{g_unk_7101a9d100};
    UnkMainMenuListener_lb34488 field_0x3c0{g_unk_7101a9d1d8};
    UnkMainMenuListener_lb34488 field_0x3d0{g_unk_7101a9cf98};
    UnkMainMenuMember3e0_lb34488 field_0x3e0;
    UnkMainMenuListener_lb34488 field_0x4d8{g_unk_7101a9cd20};
    UnkMainMenuRefPair_lb34488 field_0x4e8;
    UnkMainMenuListener_lb34488 field_0x508{g_unk_7101a9d070};
    UnkMainMenuListener_lb34488 field_0x518{g_unk_7101a9ce78};
    UnkMainMenuListener_lb34488 field_0x528{g_unk_7101a9cf50};
    UnkMainMenuListener_lb34488 field_0x538{g_unk_7101a9d0b8};
    UnkMainMenuListener_lb34488 field_0x548{g_unk_7101a9cc90};
};
static_assert(__builtin_offsetof(UnkMainMenu_lb34488, field_0x2b8) == 0x2b8, "layout");
static_assert(__builtin_offsetof(UnkMainMenu_lb34488, field_0x2f8) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkMainMenu_lb34488, field_0x3e0) == 0x3e0, "layout");
static_assert(__builtin_offsetof(UnkMainMenu_lb34488, field_0x548) == 0x548, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
// CLEANUP(steering): offset-form: a listener's vtable stored past its two-word header (UnkMainMenuListener_lb34488)
void fn_7100b34488(UnkMainMenu_lb34488* self) {
    new (self) UnkMainMenu_lb34488;
}
