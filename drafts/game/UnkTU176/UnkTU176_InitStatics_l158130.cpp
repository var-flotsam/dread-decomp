// Unit 176 (no reliable name): the unit's static initialiser. It builds the header ids, the two memory
// pools, a table of 66 cleared slots and the two handle sets of each kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkTU170.h"
#include "types.h"

using base::global::CStrId;

struct UnkPool_l158130 {
    u8 pad_0x0[0x120];
};

struct UnkHandle_l158130 {
    u8 pad_0x0[0x8];
    void* field_0x8;
};

// Up to 16 handles (stored 4-byte aligned) and an owner.
typedef UnkHandle_l158130* UnkHandlePtr_l158130 __attribute__((aligned(4)));
struct UnkHandleSet_l158130 {
    u32 count;
    UnkHandlePtr_l158130 items[16];
    UnkHandle_l158130* owner;

    UnkHandleSet_l158130() {}
    UnkHandleSet_l158130(UnkHandle_l158130* const& item, UnkHandle_l158130* owner_) : count(1), owner(owner_) { items[0] = item; }
    // Keeps the non-null handles of a list.
    UnkHandleSet_l158130(UnkHandle_l158130* const* list, u32 n, UnkHandle_l158130* owner_) : count(0), owner(owner_) {
        for (u32 i = 0; i < n; i++) {
            if (list[i])
                items[count++] = list[i];
        }
    }
    UnkHandleSet_l158130& operator=(const UnkHandleSet_l158130& other) {
        __builtin_memcpy(items, other.items, (u32)(other.count * sizeof(UnkHandlePtr_l158130)));
        count = other.count;
        owner = other.owner;
        return *this;
    }
};
static_assert(sizeof(UnkHandleSet_l158130) == 0x90, "");

// The unit's array destructors (pools, then the two handle-set arrays).
__attribute__((visibility("hidden"))) void fn_71001580c0(void*);
__attribute__((visibility("hidden"))) void fn_71001580f0(void*);
__attribute__((visibility("hidden"))) void fn_7100158110(void*);

extern UnkPool_l158130 g_unk_716e29bcd0[];
extern UnkHandleSet_l158130 g_unk_716e29bf30[2];
extern UnkHandleSet_l158130 g_unk_716e29c050[2];

// A cleared slot: three pointers and two flags, 4-byte aligned.
#pragma pack(push, 4)
struct UnkSlot_l158130 {
    void* field_0x0;
    void* field_0x8;
    void* field_0x10;
    bool field_0x18;
    bool field_0x19;

    void Clear() {
        field_0x0 = nullptr;
        field_0x8 = nullptr;
        field_0x10 = nullptr;
        field_0x19 = true;
        field_0x18 = false;
    }
};
static_assert(sizeof(UnkSlot_l158130) == 0x1c, "UnkSlot_l158130 layout");

// One slot for each of the six shader stages.
struct UnkStageSlots_l158130 {
    UnkSlot_l158130 stages[6];

    void Clear() {
        for (UnkSlot_l158130& slot : stages)
            slot.Clear();
    }
};

// The unit's statics, laid out (4-byte aligned) as the compiler placed them.
struct UnkStatics_l158130 {
    u32 header;
    u8 pad_0x4[8];
    CStrId binaries;  // 0xc
    CStrId sources;   // 0x14
    u8 pad_0x1c[0x10];
    UnkStageSlots_l158130 table_0;  // 0x2c
    UnkStageSlots_l158130 table_1;
    UnkStageSlots_l158130 table_2;
    UnkStageSlots_l158130 table_3;
    UnkStageSlots_l158130 table_4;
    UnkStageSlots_l158130 table_5;
    UnkStageSlots_l158130 table_6;
    UnkStageSlots_l158130 table_7;
    UnkStageSlots_l158130 table_8;
    UnkStageSlots_l158130 table_9;
    UnkStageSlots_l158130 table_10;
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkStatics_l158130, table_0) == 0x2c, "UnkStatics_l158130 layout");
extern UnkStatics_l158130 g_unk_716e29c6d4 __attribute__((visibility("hidden")));

void fn_7100158130() {
    UnkStatics_l158130& s = g_unk_716e29c6d4;
    s.header = 6;
    new (&s.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &s.binaries, g_unk_7101a19000);
    new (&s.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &s.sources, g_unk_7101a19000);
    fn_71001537c0(reinterpret_cast<UnkPool_1587f0*>(&g_unk_716e29bcd0[0]));
    fn_71001537c0(reinterpret_cast<UnkPool_1587f0*>(&g_unk_716e29bcd0[1]));
    fn_7100000250(fn_71001580c0, nullptr, g_unk_7101a19000);
    s.table_0.Clear();
    s.table_1.Clear();
    s.table_2.Clear();
    s.table_3.Clear();
    s.table_4.Clear();
    s.table_5.Clear();
    s.table_6.Clear();
    s.table_7.Clear();
    s.table_8.Clear();
    s.table_9.Clear();
    s.table_10.Clear();
    for (s32 i = 0; i < 2; i++) {
        g_unk_716e29bf30[i].count = 0;
        g_unk_716e29bf30[i].owner = nullptr;
    }
    fn_7100000250(fn_71001580f0, nullptr, g_unk_7101a19000);
    for (s32 i = 0; i < 2; i++) {
        g_unk_716e29c050[i].count = 0;
        g_unk_716e29c050[i].owner = nullptr;
    }
    fn_7100000250(fn_7100158110, nullptr, g_unk_7101a19000);
}
