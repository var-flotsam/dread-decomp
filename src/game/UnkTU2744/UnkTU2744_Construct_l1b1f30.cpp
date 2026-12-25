// Unit 2744 (gui/scripts/guimanager.lua): the GUI root's constructor (its destructor is fn_71011b2638): its name
// list, layer dictionary, object arrays, two maps, focus links, strings, profile and message lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/BlockPool.h"
#include "base/UnkMap11_ovb56.h"
#include "base/UnkParentPoolList.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101cb5868[];  // the root's vtable
extern void* g_unk_7101cb58c8[];  // the focus list's vtable

struct UnkGuiLayerSlotArrays;
void fn_71011bbb24(UnkGuiLayerSlotArrays* self, u32 capacity);
void fn_71011bb844(void* self, u32 capacity);
void fn_71011b250c(UnkParentPoolList* self, u32 n, u32 /*unused*/, u32 flags, base::IAllocator* a);

// A vector made with room for N elements.
template <class T, u32 N>
struct UnkReservedVector_l1b1f30 : CRntVector<T> {
    explicit UnkReservedVector_l1b1f30(u32 flags) : CRntVector<T>(flags) { this->Reserve(N); }
};

namespace {
// The names, with room for 20.
struct UnkNames_l1b1f30 : CRntVector<CStrId> {
    UnkNames_l1b1f30() : CRntVector<CStrId>(0xc) {
        if (capacity < 20) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate(20 * sizeof(CStrId), 8, flags));
            if (data) {
                CStrId* src = data;
                CStrId* dst = p;
                for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                    CStrId::MoveConstruct(dst, *src);
                    src->~CStrId();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = 20;
        }
    }
};
}  // namespace

struct UnkLayer_l1b1f30;
struct UnkLayers_l1b1f30 : CRntSmallDictionary<CStrId, UnkLayer_l1b1f30> {
    UnkLayers_l1b1f30() : CRntSmallDictionary<CStrId, UnkLayer_l1b1f30>(0xc) {
        fn_71011bbb24(reinterpret_cast<UnkGuiLayerSlotArrays*>(this), 10);
    }
};

struct UnkSlots_l1b1f30 : CRntVector<void*> {
    UnkSlots_l1b1f30() : CRntVector<void*>(0xf) { fn_71011bb844(this, 0x20); }
};

// The list of focus links (a pooled list with no nodes yet).
struct UnkFocusLinks_l1b1f30 {
    void** vtable;
    u32 count;
    void* head;
    void* tail;
    u32 flags;
    base::IAllocator* allocator;
    base::IAllocator* pool_parent;
    alignas(8) u8 pool[sizeof(base::BlockPool)];

    UnkFocusLinks_l1b1f30() {
        vtable = g_unk_7101cb58e8 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        flags = 0x10;
        allocator = GetDefaultAllocator();
        pool_parent = nullptr;
        vtable = g_unk_7101cb58c8 + 2;
        new (pool) base::BlockPool();
    }
};
static_assert(sizeof(UnkFocusLinks_l1b1f30) == 0x78, "layout");

struct UnkMessageNode_l1b1f30;
struct UnkMessages_l1b1f30 : base::UnkVtableList<UnkMessageNode_l1b1f30> {
    UnkMessages_l1b1f30() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
};

struct UnkMessagePool_l1b1f30 {
    u8 data[sizeof(UnkParentPoolList)];
    UnkMessagePool_l1b1f30() {
        fn_71011b250c(reinterpret_cast<UnkParentPoolList*>(this), 0x10, 0, 0xc, nullptr);
    }
};

// The profile block the root fills with its name.
struct UnkGuiProfile_l1b1f30 {
    u8 pad_0x0[0x34];
    bool enabled;
    u8 pad_0x35[0x96b];
    UnkGuiProfile_l1b1f30() { fn_71009ca9fc(this, "GUIManager", 0x3f73fff); }
};

struct UnkGuiKeyBlock_l1b1f30 {
    u8 data[0xb0];
    UnkGuiKeyBlock_l1b1f30() { fn_710002f4e4(this); }
};

struct UnkGuiManager_l1b1f30 {
    void** vtable = g_unk_7101cb5868 + 2;
    void* sprite_sheets = nullptr;
    UnkNames_l1b1f30 names;  // 0x10
    void* field_0x38 = nullptr;
    UnkLayers_l1b1f30 layers;  // 0x40
    void* menu = nullptr;
    bool field_0x70 = false;
    UnkReservedVector_l1b1f30<void*, 0x200> field_0x78{0xf};
    UnkReservedVector_l1b1f30<void*, 0x200> field_0xa0{0xf};
    UnkSlots_l1b1f30 field_0xc8;
    bool field_0xf0 = true;
    UnkMap11_ovb56 field_0xf8;
    UnkMap11_ovb56 texts;  // 0x140
    CRntVector<void*> field_0x188{0xf};
    void* skins = nullptr;
    UnkFocusLinks_l1b1f30 focus_links;  // 0x1b8
    void* focus = nullptr;
    void* focus_check = nullptr;
    bool field_0x240 = false;
    bool field_0x241 = false;
    bool field_0x242 = false;
    u32 field_0x244 = 0;
    u32 field_0x248 = 0;
    f32 field_0x24c = -1.0f;
    u64 field_0x250 = 0;
    bool field_0x258 = false;
    void* field_0x260 = nullptr;
    void* field_0x268 = nullptr;
    bool field_0x270 = false;
    CRntString field_0x278{g_empty_text};
    CRntString field_0x2a8{g_empty_text};
    UnkGuiProfile_l1b1f30 profile;  // 0x2d8
    bool field_0xc78 = false;
    u32 field_0xc7c = 0;
    u32 field_0xc80 = 0;
    u32 field_0xc84 = 0;
    u32 field_0xc88 = 0;
    f32 field_0xc8c = -1.0f;
    u64 field_0xc90 = 0;
    u64 field_0xc98 = 0;
    f32 field_0xca0 = -1.0f;
    u32 field_0xca4 = 0;
    UnkGuiKeyBlock_l1b1f30 keys;  // 0xca8
    bool field_0xd58 = false;
    u32 field_0xd5c = 2;
    u32 field_0xd60 = 1;
    UnkMessages_l1b1f30 messages;  // 0xd68
    f32 field_0xd98[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    bool field_0xda8 = false;
    void* field_0xdb0 = nullptr;
    UnkMessagePool_l1b1f30 message_pool alignas(8);  // 0xdb8
    bool field_0xe30 = false;

    UnkGuiManager_l1b1f30();
};
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, layers) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, focus_links) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, profile) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, keys) == 0xca8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, messages) == 0xd68, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, message_pool) == 0xdb8, "layout");
static_assert(sizeof(UnkGuiManager_l1b1f30) == 0xe38, "layout");

// The constructor, under the name its caller has for it.
void fn_71011b1f30(UnkGuiRoot*) __attribute__((alias("_ZN21UnkGuiManager_l1b1f30C2Ev")));

UnkGuiManager_l1b1f30::UnkGuiManager_l1b1f30() {
    profile.enabled = true;
}
