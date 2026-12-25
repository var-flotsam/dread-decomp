// Unit 99 (base::snd::CSoundSystemATK): the sound thread's update. It runs the queued commands, updates the sounds,
// ends the effect being faded out, lets the engine step and reports the eight sound players' state to the second
// queue.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::snd::UnkSoundSystemATK;

struct UnkSndSys_b0185;
void fn_71000fb040(UnkSndSys_b0185* self, f32 dt, bool flag);
struct UnkSoundSys_lfb580;
void fn_71000fb580(UnkSoundSys_lfb580* self, f32 dt, bool flag);
struct UnkTunableFlags_b0184;
void fn_71000fb9f4(UnkTunableFlags_b0184* self, u32 kind);
void fn_71000f9f64(base::snd::UnkSoundSystemATK* self);
void fn_710010132c(base::snd::UnkSoundSystemATK* self, s32 command, UnkNoArg, const void* payload);
void fn_7101207f54(void* player);
extern const s32 g_unk_7101647a0c[] __attribute__((visibility("hidden")));  // each command's payload size

struct UnkSoundSystem_l0fabec {
    u8 pad_0x0[0x345];
    bool field_0x345;
    u8 pad_0x346[0x36c - 0x346];
    bool field_0x36c;  // tracks are still being stopped
    u8 pad_0x36d[3];
    u32 field_0x370;   // the effect to end once the time below has run out
    f32 field_0x374;
    u8 pad_0x378[0x500 - 0x378];
    s32 field_0x500;  // the command buffer being filled
    s32 field_0x504;  // the finished one
    s32 field_0x508;  // bytes in the first
    s32 field_0x50c;  // bytes in the finished one
    u8 pad_0x510[0x10];
    u8 field_0x520[4][0x100000];
    u32 field_0x400520;
    u32 field_0x400524;  // the sequence number of the last command run
    nn::os::MutexType field_0x400528;

    void RunCommands();
};
static_assert(__builtin_offsetof(UnkSoundSystem_l0fabec, field_0x374) == 0x374, "layout");
static_assert(__builtin_offsetof(UnkSoundSystem_l0fabec, field_0x520) == 0x520, "layout");
static_assert(__builtin_offsetof(UnkSoundSystem_l0fabec, field_0x400528) == 0x400528, "layout");

// Runs the commands of the finished buffer, then swaps the buffers under the mutex.
inline void UnkSoundSystem_l0fabec::RunCommands() {
    if (field_0x50c > 0) {
        const u8* buffer = field_0x520[field_0x504];
        s32 offset = 0;
        do {
            s32 command = *reinterpret_cast<const s32*>(buffer + offset);
            offset += 4;
            field_0x400524 = *reinterpret_cast<const u32*>(buffer + offset);
            offset += 4;
            const void* payload = buffer + offset;
            offset += g_unk_7101647a0c[command];
            fn_710010132c(reinterpret_cast<UnkSoundSystemATK*>(this), command, UnkNoArg(), payload);
        } while (offset < field_0x50c);
    }
    UnkMutexLock lock(&field_0x400528);
    field_0x500 = field_0x500 == 0;
    field_0x504 = field_0x504 == 0;
    field_0x50c = field_0x508;
    field_0x508 = 0;
}

// The engine's player of sounds: its playing sounds are a ring that starts at the player itself.
struct UnkSoundNode_l0fabec {
    UnkSoundNode_l0fabec* prev;
    UnkSoundNode_l0fabec* next;
};

struct UnkSoundPlayer_l0fabec {
    UnkSoundNode_l0fabec sounds;
    u8 pad_0x10[0x30];
    f32 field_0x40;
    u8 pad_0x44[8];
    s32 field_0x4c;

    s32 CountSounds() const {
        s32 count = 0;
        for (const UnkSoundNode_l0fabec* node = sounds.next; node != &sounds; node = node->next)
            ++count;
        return count;
    }
};
static_assert(__builtin_offsetof(UnkSoundPlayer_l0fabec, field_0x4c) == 0x4c, "layout");

// The payload of the second queue's command 2.
struct UnkPlayerState_l0fabec {
    s32 player;
    s32 field_0x4;
    s32 sound_count;
    f32 field_0xc;
};

void fn_71000fabec(UnkIdMap* map, f32 dt) {
    UnkSoundSystem_l0fabec* self = reinterpret_cast<UnkSoundSystem_l0fabec*>(map);
    UnkSoundSystemATK* system = reinterpret_cast<UnkSoundSystemATK*>(map);
    self->RunCommands();
    fn_71000fb040(reinterpret_cast<UnkSndSys_b0185*>(map), dt, self->field_0x345);
    fn_71000fb580(reinterpret_cast<UnkSoundSys_lfb580*>(map), dt, true);
    if (self->field_0x374 > 0.0f) {
        self->field_0x374 -= dt;
        if (self->field_0x374 <= 0.0f) {
            fn_71000fb9f4(reinterpret_cast<UnkTunableFlags_b0184*>(map), self->field_0x370);
            self->field_0x370 = 0;
        }
    }
    if (self->field_0x36c)
        fn_71000f9f64(system);
    fn_7101207f54(g_unk_7108b6b600);
    for (s32 i = 0; i < 8; ++i) {
        const UnkSoundPlayer_l0fabec* player =
            static_cast<const UnkSoundPlayer_l0fabec*>(fn_710120806c(g_unk_7108b6b600, 0x4000000 + i));
        UnkPlayerState_l0fabec state;
        state.player = i;
        state.field_0x4 = player->field_0x4c;
        state.sound_count = player->CountSounds();
        state.field_0xc = player->field_0x40;
        CSoundSystemATK_PushCommandToSecondQueue(system, 2, &state);
    }
}
