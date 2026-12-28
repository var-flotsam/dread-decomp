// Unit 99 (base::snd::CSoundSystemATK, the sound system's): shuts the sound system down. It ends the async
// thread, runs what is still queued, finalizes the archive player and the engine's heaps, and empties the
// sound lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkAtkHeap.h"
#include "base/UnkDefaultAllocator.h"
#include "base/UnkNoArg.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkMask.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

void fn_71000f9700(void* member, bool a, bool b, bool c);
// fn_71000f9d20 (src/base/snd/CSoundSystemATK.cpp), whose mask parameter goes by the address of a copy, under a
// local name that marks it noescape: in the original's unit the definition is visible, so the copy is known not to
// be captured and the last call can still be a tail call.
void ResumeSoundGroups(void* player, __attribute__((noescape)) const UnkMask* mask, f32 time) asm(
    "_Z13fn_71000f9d20Pv20UnkSoundHandle_b46a1f");
void fn_71000f9e84(base::snd::UnkSoundSystemATK* self);
void fn_71000f9f64(base::snd::UnkSoundSystemATK* self);
void fn_710010132c(base::snd::UnkSoundSystemATK* self, s32 command, UnkNoArg, const void* payload);
void fn_7100020260(UnkRegistry_7100d92158* registry, void* key);
void fn_7100081378(void* allocator);

// nn::atk's functions.
void fn_7101207f54(void* player);
void fn_7101229184(void* thread);
void fn_710120b134();
void fn_710120b174();
void fn_7101207714(void* player);
void fn_710120b1d8(void* heap);
void fn_7101208e98(void* data_manager);
void fn_71012047ac(void* archive);
void fn_7101206178(void* manager);
void fn_710120af8c();

extern const s32 g_unk_7101647a0c[] __attribute__((visibility("hidden")));  // each command's payload size
extern u8 g_unk_7108b6ad30[] __attribute__((visibility("hidden")));  // the sound category's registry record
extern u8 g_unk_7108b6b1c8[] __attribute__((visibility("hidden")));  // the async thread

inline const UnkMask& UnkMutedNone_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab30");
    return s;
}
inline const UnkMask& UnkMutedAll_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab50")(~UnkMutedNone_ldd6328().bits & 0xff);
    return s;
}

struct UnkPtrVec_l0f7348 {
    void** data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;

    void Clear() { count = 0; }
};
static_assert(sizeof(UnkPtrVec_l0f7348) == 0x28, "layout");

struct UnkMapNode_l0f7348 {
    u8 pad_0x0[0x10];
    UnkMapNode_l0f7348* next;
};

// A hash map: its nodes are chained from `head`, its buckets are a vector of pointers.
struct UnkNodeMap_l0f7348 {
    base::IAllocator* allocator;
    u8 pad_0x8[4];
    u32 size;
    UnkPtrVec_l0f7348 buckets;
    u64 field_0x38;
    UnkMapNode_l0f7348* head;

    void Clear() {
        if (size) {
            for (UnkMapNode_l0f7348* node = head; node;) {
                UnkMapNode_l0f7348* next = node->next;
                allocator->Free(node);
                node = next;
            }
            __builtin_memset(buckets.data, 0, buckets.capacity * sizeof(void*));
            size = 0;
            field_0x38 = 0;
            head = nullptr;
        }
    }
};
static_assert(sizeof(UnkNodeMap_l0f7348) == 0x48, "layout");

struct UnkSoundSystem_l0f7348 {
    u8 pad_0x0[0x36c];
    bool field_0x36c;  // tracks are still being stopped
    u8 pad_0x36d[0x380 - 0x36d];
    u32 field_0x380;
    u8 pad_0x384[0x468 - 0x384];
    UnkPtrVec_l0f7348 field_0x468;
    UnkPtrVec_l0f7348 field_0x490;
    UnkNodeMap_l0f7348 field_0x4b8;
    s32 field_0x500;  // the command buffer being filled
    s32 field_0x504;  // the finished one
    s32 field_0x508;  // bytes in the first
    s32 field_0x50c;  // bytes in the finished one
    s32 field_0x510;  // the same four of the second queue
    s32 field_0x514;
    s32 field_0x518;
    s32 field_0x51c;
    u8 field_0x520[4][0x100000];
    u32 field_0x400520;
    u32 field_0x400524;  // the sequence number of the last command run
    nn::os::MutexType field_0x400528;
    nn::os::MutexType field_0x400548;
    nn::os::MutexType field_0x400568;
    u8 field_0x400588[0x200];
    u8 pad_0x400788[0x90];
    UnkPtrVec_l0f7348 field_0x400818;
    UnkPtrVec_l0f7348 field_0x400840;

    bool HasCommands() const { return field_0x518 || field_0x51c || field_0x50c || field_0x508; }
    void RunCommands();
};
static_assert(__builtin_offsetof(UnkSoundSystem_l0f7348, field_0x500) == 0x500, "layout");
static_assert(__builtin_offsetof(UnkSoundSystem_l0f7348, field_0x400588) == 0x400588, "layout");
static_assert(__builtin_offsetof(UnkSoundSystem_l0f7348, field_0x400840) == 0x400840, "layout");

// Runs the commands of the finished buffer, then swaps the buffers under the mutex.
inline void UnkSoundSystem_l0f7348::RunCommands() {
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
            fn_710010132c(reinterpret_cast<base::snd::UnkSoundSystemATK*>(this), command, UnkNoArg(), payload);
        } while (offset < field_0x50c);
    }
    UnkMutexLock lock(&field_0x400528);
    field_0x500 = field_0x500 == 0;
    field_0x504 = field_0x504 == 0;
    field_0x50c = field_0x508;
    field_0x508 = 0;
}

static inline void FinalizeHeap(UnkAtkHeap& heap) {
    fn_710120b1d8(heap.heap);
    fn_7100081378(&heap.allocator);
}

static inline void ResumeAllSoundGroups(UnkSoundSystem_l0f7348* self) {
    UnkMask all_groups = UnkMutedAll_ldd6328();
    ResumeSoundGroups(self, &all_groups, 0.0f);
}

void fn_71000f7348(UnkSoundSystem_l0f7348* self) {
    if (!g_unk_7101d685c8)
        return;
    fn_710006686c(g_unk_7108b6b1c8);
    fn_71000f9700(self, true, true, true);
    ResumeAllSoundGroups(self);
    while (self->HasCommands()) {
        fn_71000f9e84(reinterpret_cast<base::snd::UnkSoundSystemATK*>(self));
        self->RunCommands();
        fn_7101207f54(g_unk_7108b6b600);
    }
    while (self->field_0x36c) {
        fn_71000f9f64(reinterpret_cast<base::snd::UnkSoundSystemATK*>(self));
        fn_7101207f54(g_unk_7108b6b600);
    }
    self->field_0x500 = 0;
    self->field_0x504 = 1;
    self->field_0x508 = 0;
    self->field_0x50c = 0;
    self->field_0x510 = 0;
    self->field_0x514 = 1;
    self->field_0x518 = 0;
    self->field_0x51c = 0;

    fn_7101229184(fn_7101228d6c());
    fn_710120b134();
    fn_710120b174();
    fn_7101207714(g_unk_7108b6acd0.player);
    fn_7100081378(&g_unk_7108b69000);
    FinalizeHeap(g_unk_7108b69038);
    FinalizeHeap(g_unk_7108b690a8);
    fn_7101208e98(g_unk_7108b6acd0.data_manager);
    fn_71012047ac(g_unk_7108b6bd10);
    fn_7101206178(g_unk_7108b6acd0.manager);
    g_unk_7101d685c8 = nullptr;
    fn_7100066918(&self->field_0x400528);
    fn_7100066918(&self->field_0x400548);
    fn_7100066918(&self->field_0x400568);
    self->field_0x380 = 1;
    __builtin_memset(self->field_0x400588, 0, sizeof(self->field_0x400588));
    self->field_0x400840.Clear();
    self->field_0x490.Clear();
    self->field_0x400818.Clear();
    self->field_0x468.Clear();
    self->field_0x4b8.Clear();
    fn_710120af8c();
    fn_7100020260(g_unk_7101d4bbc0, g_unk_7108b6ad30);
}
