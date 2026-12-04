// Unit 2744 (gui/scripts/guimanager.lua): constructs the GUI root (fn_71011b1f30): its name list,
// layer dictionary, object arrays, two maps, focus links, strings, profile and key list.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkMap11_ovb56.h"
#include "base/UnkParentPoolList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101cb5868[];  // the root's vtable
extern void* g_unk_7101cb58c8[];  // the focus list's vtable

struct UnkGuiLayerSlot;
void fn_71011bbb24(CRntSmallDictionary<CStrId, UnkGuiLayerSlot>* self, u32 capacity);
void fn_71011bb844(void* self, u32 capacity);
void fn_71011b250c(UnkParentPoolList* self, u32 n, u32 /*unused*/, u32 flags, base::IAllocator* a);

// A vector made with room for N elements.
template <class T, u32 N>
struct UnkReservedVector_l1b1f30 : CRntVector<T> {
    explicit UnkReservedVector_l1b1f30(u32 flags) : CRntVector<T>(flags) { this->Reserve(N); }
};

struct UnkLayerDictionary_l1b1f30 : CRntSmallDictionary<CStrId, UnkGuiLayerSlot> {
    UnkLayerDictionary_l1b1f30() : CRntSmallDictionary<CStrId, UnkGuiLayerSlot>(0xc) { fn_71011bbb24(this, 10); }
};

struct UnkSlotVector_l1b1f30 : CRntVector<void*> {
    UnkSlotVector_l1b1f30() : CRntVector<void*>(0xf) { fn_71011bb844(this, 0x20); }
};

// The list of focus links (a pooled list with no nodes yet).
struct UnkFocusList_l1b1f30 : UnkParentPoolList {
    UnkFocusList_l1b1f30() {
        vtable = reinterpret_cast<char*>(g_unk_7101cb58e8 + 2);
        count = 0;
        head = nullptr;
        tail = nullptr;
        flags = 0x10;
        allocator = GetDefaultAllocator();
        pool_parent = nullptr;
        vtable = reinterpret_cast<char*>(g_unk_7101cb58c8 + 2);
        pool.Init();
        pool.field_0x38 = 0;
        pool.field_0x3c = false;
    }
};

// A list of messages.
struct UnkMessageList_l1b1f30 {
    void** vtable = g_unk_7101a1a070 + 2;
    u32 count = 0;
    void* head = nullptr;
    void* tail = nullptr;
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0x13;
};

struct UnkMessagePool_l1b1f30 : UnkParentPoolList {
    UnkMessagePool_l1b1f30() { fn_71011b250c(this, 0x10, 0, 0xc, nullptr); }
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
    void** vtable;
    u64 field_0x8;
    CRntVector<CStrId> names;
    u64 field_0x38;
    UnkLayerDictionary_l1b1f30 layers;
    u64 field_0x68;
    bool field_0x70;
    UnkReservedVector_l1b1f30<void*, 0x200> field_0x78;
    UnkReservedVector_l1b1f30<void*, 0x200> field_0xa0;
    UnkSlotVector_l1b1f30 field_0xc8;
    bool field_0xf0;
    UnkMap11_ovb56 field_0xf8;
    UnkMap11_ovb56 field_0x140;
    CRntVector<void*> field_0x188;
    u64 field_0x1b0;
    UnkFocusList_l1b1f30 focus_links;
    void* focus;
    void* focus_check;
    bool field_0x240;
    bool field_0x241;
    bool field_0x242;
    u32 field_0x244;
    u32 field_0x248;
    f32 field_0x24c;
    u64 field_0x250;
    bool field_0x258;
    u64 field_0x260;
    u64 field_0x268;
    bool field_0x270;
    CRntString field_0x278;
    CRntString field_0x2a8;
    UnkGuiProfile_l1b1f30 profile;
    bool field_0xc78;
    u32 field_0xc7c;
    u32 field_0xc80;
    u32 field_0xc84;
    u32 field_0xc88;
    f32 field_0xc8c;
    u64 field_0xc90;
    u64 field_0xc98;
    f32 field_0xca0;
    u32 field_0xca4;
    UnkGuiKeyBlock_l1b1f30 keys;
    bool field_0xd58;
    u32 field_0xd5c;
    u32 field_0xd60;
    UnkMessageList_l1b1f30 messages;
    f32 field_0xd98[4];
    bool field_0xda8;
    u64 field_0xdb0;
    UnkMessagePool_l1b1f30 message_pool;
    bool field_0xe30;
};
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, focus_links) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, profile) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, keys) == 0xca8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, messages) == 0xd68, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b1f30, message_pool) == 0xdb8, "layout");
static_assert(sizeof(UnkGuiManager_l1b1f30) == 0xe38, "layout");

void fn_71011b1f30(UnkGuiRoot* root) {
    UnkGuiManager_l1b1f30* self = reinterpret_cast<UnkGuiManager_l1b1f30*>(root);
    self->vtable = g_unk_7101cb5868 + 2;
    self->field_0x8 = 0;
    new (&self->names) CRntVector<CStrId>(0xc);
    // Room for 20 names, moving any there are over to the new array.
    CRntVector<CStrId>& names = self->names;
    if (names.capacity < 20) {
        CStrId* p = static_cast<CStrId*>(names.allocator->Allocate(20 * sizeof(CStrId), 8, names.flags));
        if (names.data) {
            CStrId* src = names.data;
            CStrId* dst = p;
            for (u32 i = 0; i < names.count; ++i, ++dst, ++src) {
                new (dst) CStrId(static_cast<CStrId&&>(*src));
                src->~CStrId();
            }
            names.allocator->Free(names.data);
        }
        names.data = p;
        names.capacity = 20;
    }
    self->field_0x38 = 0;
    new (&self->layers) UnkLayerDictionary_l1b1f30();
    self->field_0x68 = 0;
    self->field_0x70 = false;
    new (&self->field_0x78) UnkReservedVector_l1b1f30<void*, 0x200>(0xf);
    new (&self->field_0xa0) UnkReservedVector_l1b1f30<void*, 0x200>(0xf);
    new (&self->field_0xc8) UnkSlotVector_l1b1f30();
    self->field_0xf0 = true;
    new (&self->field_0xf8) UnkMap11_ovb56();
    new (&self->field_0x140) UnkMap11_ovb56();
    new (&self->field_0x188) CRntVector<void*>(0xf);
    self->field_0x1b0 = 0;
    new (&self->focus_links) UnkFocusList_l1b1f30();
    self->focus = nullptr;
    self->focus_check = nullptr;
    self->field_0x240 = false;
    self->field_0x241 = false;
    self->field_0x242 = false;
    self->field_0x244 = 0;
    self->field_0x248 = 0;
    self->field_0x24c = -1.0f;
    self->field_0x250 = 0;
    self->field_0x258 = false;
    self->field_0x260 = 0;
    self->field_0x268 = 0;
    self->field_0x270 = false;
    new (&self->field_0x278) CRntString(g_empty_text);
    new (&self->field_0x2a8) CRntString(g_empty_text);
    new (&self->profile) UnkGuiProfile_l1b1f30();
    self->field_0xc78 = false;
    self->field_0xc7c = 0;
    self->field_0xc80 = 0;
    self->field_0xc84 = 0;
    self->field_0xc88 = 0;
    self->field_0xc8c = -1.0f;
    self->field_0xc90 = 0;
    self->field_0xc98 = 0;
    self->field_0xca0 = -1.0f;
    self->field_0xca4 = 0;
    new (&self->keys) UnkGuiKeyBlock_l1b1f30();
    self->field_0xd58 = false;
    self->field_0xd5c = 2;
    self->field_0xd60 = 1;
    new (&self->messages) UnkMessageList_l1b1f30();
    for (f32& scale : self->field_0xd98)
        scale = 1.0f;
    self->field_0xda8 = false;
    self->field_0xdb0 = 0;
    new (&self->message_pool) UnkMessagePool_l1b1f30();
    self->field_0xe30 = false;
    self->profile.enabled = true;
}
