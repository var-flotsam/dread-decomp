// nn::atk-ish unit 2772: stores a new value into one of the mixer's slots; when it changed, posts a command
// and, if the mixer is on, refreshes every item and the main bank.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkCmd_b0151 {
    u8 pad_0x0[0x8];
    u32 type;  // 0x8
    u8 pad_0xc[0xc];
    u32 size;  // 0x18
};

struct UnkAtkCmdQueue_b0151;
UnkAtkCmdQueue_b0151* fn_7101228c30();
UnkAtkCmd_b0151* fn_71012279f8(UnkAtkCmdQueue_b0151* queue, u32 size, u32 align, u32 flag);
void fn_7101227fb8(UnkAtkCmdQueue_b0151* queue, UnkAtkCmd_b0151* cmd);
void fn_7101236ba0(void* item);

struct UnkAtkLink_b0151 {
    UnkAtkLink_b0151* prev;
    UnkAtkLink_b0151* next;
};

struct UnkAtkItem_b0151 {
    u8 pad_0x0[0x40];
    UnkAtkLink_b0151 link;  // 0x40
};

struct UnkAtkMixer_b0151 {
    u8 pad_0x0[0xe0];
    u32 values[1];  // 0xe0
    u8 pad_0xe4[0x558 - 0xe4];
    u8 bank[0x338];  // 0x558
    UnkAtkLink_b0151 items;  // 0x890
    u8 pad_0x8a0[0x950 - 0x8a0];
    bool on;  // 0x950
};
static_assert(__builtin_offsetof(UnkAtkMixer_b0151, on) == 0x950, "UnkAtkMixer_b0151 layout");

struct UnkAtkGlobals_b0151 {
    u8 pad_0x0[0x8a0];
    nn::os::MutexType lock;  // 0x8a0
};

static inline nn::os::MutexType* AtkLock_b0151() {
    return &static_cast<UnkAtkGlobals_b0151*>(fn_71001039f8())->lock;
}

static inline UnkAtkItem_b0151* ItemOf_b0151(UnkAtkLink_b0151* link) {
    return reinterpret_cast<UnkAtkItem_b0151*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkItem_b0151, link));
}

static void SetValue(UnkAtkMixer_b0151* self, u32 value, u32 index);

void fn_7101214bd0(void* mixer, u32 value, u32 index) {
    SetValue(static_cast<UnkAtkMixer_b0151*>(mixer), value, index);
}

static inline void SetValue(UnkAtkMixer_b0151* self, u32 value, u32 index) {
    u32& slot = self->values[index];
    if (slot == value)
        return;
    slot = value;
    UnkAtkCmdQueue_b0151* queue = fn_7101228c30();
    UnkAtkCmd_b0151* cmd = fn_71012279f8(queue, 0x20, 8, 1);
    cmd->size = 8;
    cmd->type = 0x4d;
    fn_7101227fb8(queue, cmd);
    if (!self->on)
        return;
    nn::os::LockMutex(AtkLock_b0151());
    for (UnkAtkLink_b0151* it = self->items.next; it != &self->items; it = it->next)
        fn_7101236ba0(ItemOf_b0151(it));
    nn::os::UnlockMutex(AtkLock_b0151());
    fn_7101236ba0(self->bank);
}
