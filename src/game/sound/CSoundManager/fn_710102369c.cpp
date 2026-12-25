// Unit 2646 (sound::CSoundManager): registers the sound manager's descriptor, creates the sound
// singletons on first use and initialises each, and creates the manager's 11-slot array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/animation/CBlendSpace1D.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkRenderPassSlots.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2527.h"
#include "game/UnkTU2615.h"
#include "game/UnkTU2624.h"
#include "game/UnkTU27.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkDesc_7100d92158;

extern void* g_unk_7101cab9b0[];
extern void* g_unk_7101cac578[];
extern void* g_unk_7101cabb00[];

void fn_7100fc8024(void* self);
void fn_7100fc9808(UnkStateSink* self);
void fn_710101e754(void* self);
void fn_7100fcd710(void* self);

// A registry entry (UnkEntry_7100d92158), built inline with the default id, the default path and the
// two default callbacks.
struct UnkRegistration_l2369c {
    UnkDesc_7100d92158* desc;
    void* factory;
    CStrId id;
    CFilePathStrId path;
    CFilePathStrId path_0x20;
    void* field_0x28;
    void (*callback_0x30)(void* context, void* arg);
    void* field_0x38;
    void (*callback_0x40)(void* context, void* arg);

    UnkRegistration_l2369c(UnkDesc_7100d92158* desc, void* factory)
        : desc(desc), factory(factory), id(g_empty_str_id), path(g_empty_file_path_id), field_0x28(nullptr),
          callback_0x30(fn_71000204c4), field_0x38(nullptr), callback_0x40(fn_71000204cc) {}
};

// A 0x10-byte object with two vtables.
struct UnkSoundService_l2369c {
    void** vtable;
    void** vtable_0x8;

    explicit UnkSoundService_l2369c(void** vtables) : vtable(&vtables[2]), vtable_0x8(&vtables[12]) {}
};

// A 0x38-byte object with two vtables and an empty list.
struct UnkSoundList_l2369c {
    void** vtable;
    void** vtable_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkSoundList_l2369c(void** vtables)
        : vtable(&vtables[2]), vtable_0x8(&vtables[9]), field_0x10(0), field_0x18(0), field_0x20(0), step(10),
          flags(0xe), allocator(GetDefaultAllocator()) {}
};
static_assert(sizeof(UnkSoundList_l2369c) == 0x38, "layout");

// The same with one more word.
struct UnkSoundList40_l2369c : UnkSoundList_l2369c {
    u64 field_0x38;

    explicit UnkSoundList40_l2369c(void** vtables) : UnkSoundList_l2369c(vtables), field_0x38(0) {}
};

// The manager's slot array: value-initialised (zeroed, then built as game/UnkRenderPassSlots.h).
struct UnkSoundSlots_l2369c {
    UnkRenderPassSlots slots;
};

struct UnkSoundManager_l2369c {
    u8 pad_0x0[8];
    u8 field_0x8[0x58];
    UnkSoundSlots_l2369c* slots;  // 0x60
};
static_assert(__builtin_offsetof(UnkSoundManager_l2369c, slots) == 0x60, "layout");

void fn_710102369c(UnkSoundManager_l2369c* self) {
    UnkRegistry_7100d92158* registry = g_unk_7101d4bbc0;
    {
        UnkRegistration_l2369c entry(reinterpret_cast<UnkDesc_7100d92158*>(g_unk_71727ba230), self->field_0x8);
        fn_710002002c(registry, reinterpret_cast<const UnkEntry_7100d92158&>(entry));
    }

    if (!g_unk_71729f0148)
        g_unk_71729f0148 = new (AllocateObject(0x10, 0xb)) UnkSoundService_l2369c(g_unk_7101cab9b0);
    fn_7100fc8024(g_unk_71729f0148);

    self->slots = new (AllocateObject(0x48, 0xb)) UnkSoundSlots_l2369c();

    if (!g_unk_717275c380)
        g_unk_717275c380 =
            reinterpret_cast<UnkStateSink*>(new (AllocateObject(0x40, 0xb)) UnkSoundList40_l2369c(g_unk_7101caba70));
    fn_7100fc9808(g_unk_717275c380);

    if (!g_unk_71727b85d0)
        g_unk_71727b85d0 = new (AllocateObject(0x38, 0xb)) UnkSoundList_l2369c(g_unk_7101cac578);
    fn_710101e754(g_unk_71727b85d0);

    if (!g_unk_71729efa48)
        g_unk_71729efa48 = new (AllocateObject(0x38, 0xb)) UnkSoundList_l2369c(g_unk_7101cabb00);
    fn_7100fcd710(g_unk_71729efa48);
}
