// UnkTU2727 (main menu script unit): the main menu object's constructor (fn_71011902d4): the music
// trigger base (fn_7101186780), the menu's vtable, its three 0x140-byte entries (a property bag, flags
// and a string each), an empty sound handle and the name "MAINMENU".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_s7/PropertyBagS7.h"
#include "base/global/CRntString.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU57.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CRntString;

struct UnkMusicTrigger;

// An entry's text: an empty string (fn_710007eba0 with no capacity).
struct UnkMenuText_l1902d4 {
    u8 raw[0x30];
    UnkMenuText_l1902d4() { fn_710007eba0(reinterpret_cast<UnkString_7100fc4b34*>(this), 0); }
};

// A fixed buffer and the length in use.
struct UnkMenuBuffer_l1902d4 {
    u8 bytes[0x25];
    u32 length;
    UnkMenuBuffer_l1902d4() : length(0) {
        for (u8& byte : bytes)
            byte = 0;
    }
};

// Four words of an entry's state, cleared together.
struct UnkMenuBlock_l1902d4 {
    u32 words[4];
};

// An entry's state (the fields carry their offsets in the entry).
struct UnkMenuState_l1902d4 {
    u8 field_0xd0[7] = {};
    bool field_0xd7 = true;
    u64 field_0xd8 = 0;
    u64 field_0xe0 = 0;
    u64 field_0xe8 = 0;
    u16 field_0xf0 = 0;
    UnkMenuBlock_l1902d4 field_0xf4;
    u32 field_0x104;

    UnkMenuState_l1902d4() {
        field_0xf4 = UnkMenuBlock_l1902d4();
        field_0x104 = 0;
    }
};

struct UnkMenuEntry_l1902d4 {
    PropertyBag bag;  // 0x0
    bool field_0x88 = false;
    u8 pad_0x89[3];
    UnkMenuBuffer_l1902d4 field_0x8c;
    u8 field_0xb8[0x16];
    u8 pad_0xce[2];
    UnkMenuState_l1902d4 state;  // 0xd0
    UnkMenuText_l1902d4 text;  // 0x108
    bool field_0x138;

    UnkMenuEntry_l1902d4() {
        for (u8& byte : field_0xb8)
            byte = 0;
        field_0x138 = false;
    }
};
static_assert(__builtin_offsetof(UnkMenuEntry_l1902d4, state) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkMenuState_l1902d4, field_0xf4) == 0xf4 - 0xd0, "layout");
static_assert(__builtin_offsetof(UnkMenuEntry_l1902d4, text) == 0x108, "layout");
static_assert(sizeof(UnkMenuEntry_l1902d4) == 0x140, "layout");

struct UnkMainMenu_l1902d4 {
    void** vtable;
    CRntString name;  // 0x8
    u8 pad_0x38[0x18];
    u64 field_0x50;
    u64 field_0x58;
    s32 field_0x60;
    void* field_0x68;
    void* field_0x70;
    UnkMenuEntry_l1902d4 entries[3];  // 0x78
    bool field_0x438;
    base::snd::SoundHandle sound;  // 0x440
};
static_assert(__builtin_offsetof(UnkMainMenu_l1902d4, entries) == 0x78, "layout");
static_assert(__builtin_offsetof(UnkMainMenu_l1902d4, sound) == 0x440, "layout");

void fn_71011902d4(UnkMainMenu_l1902d4* self) {
    fn_7101186780(reinterpret_cast<UnkMusicTrigger*>(self));
    self->vtable = &g_unk_7101cb51b8[2];
    self->field_0x58 = 0;
    self->field_0x60 = -1;
    self->field_0x68 = nullptr;
    self->field_0x70 = nullptr;
    new (&self->entries[0]) UnkMenuEntry_l1902d4();
    new (&self->entries[1]) UnkMenuEntry_l1902d4();
    new (&self->entries[2]) UnkMenuEntry_l1902d4();
    self->field_0x438 = false;
    self->sound = g_unk_7108b6c460;
    CRntString_AssignCString(&self->name, "MAINMENU");
    self->field_0x50 = 0;
}
