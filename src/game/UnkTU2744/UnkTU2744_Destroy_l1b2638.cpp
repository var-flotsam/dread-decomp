// Unit 2744 (gui/scripts/guimanager.lua): the GUI root's destructor (its constructor is fn_71011b1f30): its
// members are destroyed last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"  // first: its __assert_fail is [[noreturn]]

#include "base/UnkCloneHelpers.h"
#include "base/UnkNodeOwner.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU2754.h"
#include "game/UnkTU39.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using FilePathId = base::UnkStrIdMemberOf<g_file_path_pool>;

extern void* g_unk_7101cb5868[];  // the root's vtable
extern char g_unk_7101cb5888[];
extern char g_unk_7101cb58a8[];

struct UnkSpriteSheetTag;
using UnkSpriteSheetMap = base::UnkStrIdHashMap<UnkSpriteSheetTag>;
void fn_7100b80fe8(UnkSpriteSheetMap* self);

struct UnkSkinTag;
using UnkSkinMap = base::UnkStrIdHashMap<UnkSkinTag>;
void fn_7100121268(UnkSkinMap* self);

void fn_71011b2e44(char* self);
struct UnkRefList_l1b2cf0;
void fn_71011b2cf0(UnkRefList_l1b2cf0* self);

// The entry a node takes over.
struct UnkGuiEntry_b0209 {
    FilePathId path;
    base::global::CRntString text;  // 0x8
    u32 field_0x38;
    u8 field_0x3c;
};

// The text entries by name.
using UnkGuiTextMap_b0209 = base::global::CRntDictionary<CStrId, UnkGuiEntry_b0209>;
using UnkGuiTextNode_b0209 = UnkGuiTextMap_b0209::TNode;
void fn_71011bbe4c(UnkGuiTextNode_b0209* self);

struct UnkWidePoolListBase_b44a3g {
    char* vtable;
    u32 count;
    UnkListNode<0x8>* head;
    UnkListNode<0x8>* tail;
    u64 field_0x20;
    base::IAllocator* allocator;
    u32 flags;

    ~UnkWidePoolListBase_b44a3g() {
        vtable = g_unk_7101cb58a8 + 0x10;
        FreeNodes();
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
    void FreeNodes() {
        for (UnkListNode<0x8>* n = head; n;) {
            UnkListNode<0x8>* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }
};

struct UnkWidePoolList_b44a3g : UnkWidePoolListBase_b44a3g {
    base::BlockPool pool;  // 0x38

    ~UnkWidePoolList_b44a3g() {
        vtable = g_unk_7101cb5888 + 0x10;
        pool.ignore_frees = true;
        FreeNodes();
        count = 0;
        __builtin_memset(&head, 0, 0x10);
        allocator = nullptr;
    }
};
static_assert(sizeof(UnkWidePoolList_b44a3g) == 0x78, "UnkWidePoolList_b44a3g placeholder layout");

// A vector that frees its array when it is destroyed.
template <class T>
struct UnkOwnedVector_l1b2638 : CRntVector<T> {
    ~UnkOwnedVector_l1b2638() { this->Free(); }
};

// An object owned through a pointer, which is cleared before the object goes.
template <class T>
struct UnkOwned_l1b2638 {
    T* ptr;

    ~UnkOwned_l1b2638() {
        T* p = ptr;
        ptr = nullptr;
        delete p;
    }
};

struct UnkSpriteSheets_l1b2638 : UnkSpriteSheetMap {
    ~UnkSpriteSheets_l1b2638() { fn_7100b80fe8(this); }
};

struct UnkSkins_l1b2638 : UnkSkinMap {
    ~UnkSkins_l1b2638() { fn_7100121268(this); }
};

struct UnkLayer_l1b2638 {
    u8 data[0x48];
    ~UnkLayer_l1b2638() { fn_71011f5eb4(reinterpret_cast<UnkGuiRenderLayer*>(this)); }
};

struct UnkLayers_l1b2638 : CRntSmallDictionary<CStrId, UnkLayer_l1b2638> {
    ~UnkLayers_l1b2638() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

struct UnkNameMapTag_l1b2638;
struct UnkNameMap_l1b2638 : base::UnkStrIdHashMap<UnkNameMapTag_l1b2638> {
    ~UnkNameMap_l1b2638() { fn_71011b2e44(reinterpret_cast<char*>(this)); }
};

struct UnkTexts_l1b2638 : UnkGuiTextMap_b0209 {
    ~UnkTexts_l1b2638() {
        if (count != 0) {
            for (UnkGuiTextNode_b0209* node = first; node;) {
                UnkGuiTextNode_b0209* next = node->next;
                fn_71011bbe4c(node);
                allocator->Free(node);
                node = next;
            }
            __builtin_memset(buckets.data, 0, (u64)buckets.capacity * sizeof(UnkGuiTextNode_b0209*));
            count = 0;
            last = nullptr;
            first = nullptr;
        }
        buckets.Free();
    }
};

struct UnkFocusLinks_l1b2638 {
    u8 data[0x78];
    ~UnkFocusLinks_l1b2638() { fn_71011b2cf0(reinterpret_cast<UnkRefList_l1b2cf0*>(this)); }
};

struct UnkGuiProfile_l1b2638 {
    u8 data[0x9a0];
    ~UnkGuiProfile_l1b2638() { fn_710119ad3c(this); }
};

struct UnkGuiKeyBlock_l1b2638 {
    u8 data[0xb0];
    ~UnkGuiKeyBlock_l1b2638() { fn_710002f67c(this); }
};

// A node of the message list: a string and the next node.
struct UnkMessageNode_l1b2638 {
    CRntString text;
    UnkMessageNode_l1b2638* next;  // 0x30
};

struct UnkMessageList_l1b2638 : base::UnkVtableList<UnkMessageNode_l1b2638> {
    ~UnkMessageList_l1b2638() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

struct UnkGuiManager_l1b2638 {
    void** vtable;
    UnkOwned_l1b2638<UnkSpriteSheets_l1b2638> sprite_sheets;
    UnkOwnedVector_l1b2638<CStrId> names;                    // 0x10
    UnkOwned_l1b2638<UnkOwnedVector_l1b2638<void*>> field_0x38;
    UnkLayers_l1b2638 layers;                                // 0x40
    u8 pad_0x68[0x10];
    UnkOwnedVector_l1b2638<void*> field_0x78;
    UnkOwnedVector_l1b2638<void*> field_0xa0;
    UnkOwnedVector_l1b2638<UnkRefPtr> field_0xc8;
    bool field_0xf0;
    UnkNameMap_l1b2638 field_0xf8;
    UnkTexts_l1b2638 texts;                                  // 0x140
    UnkOwnedVector_l1b2638<void*> field_0x188;
    UnkOwned_l1b2638<UnkSkins_l1b2638> skins;                // 0x1b0
    UnkFocusLinks_l1b2638 focus_links;                       // 0x1b8
    UnkRefPtr focus;                                         // 0x230
    UnkRefPtr focus_check;                                   // 0x238
    u8 pad_0x240[0x20];
    UnkRefPtr field_0x260;
    UnkRefPtr field_0x268;
    bool field_0x270;
    CRntString field_0x278;
    CRntString field_0x2a8;
    UnkGuiProfile_l1b2638 profile;                           // 0x2d8
    u8 pad_0xc78[0x30];
    UnkGuiKeyBlock_l1b2638 keys;                             // 0xca8
    u8 pad_0xd58[0x10];
    UnkMessageList_l1b2638 messages;                         // 0xd68
    u8 pad_0xd98[0x18];
    UnkRefPtr field_0xdb0;
    UnkWidePoolList_b44a3g message_pool;                     // 0xdb8

    ~UnkGuiManager_l1b2638() asm("fn_71011b2638");
};
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, layers) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, texts) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, focus_links) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, profile) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, keys) == 0xca8, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, messages) == 0xd68, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, message_pool) == 0xdb8, "layout");

// Clang 9, the matching compiler, ignores the asm label on the destructor and emits its mangled
// symbol, so this alias gives the definition the address's name; a newer Clang (the port's) names
// the definition by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_71011b2638(UnkGuiManager_l1b2638*) __attribute__((alias("_ZN21UnkGuiManager_l1b2638D2Ev")));
#endif

UnkGuiManager_l1b2638::~UnkGuiManager_l1b2638() {
    vtable = g_unk_7101cb5868 + 2;
}
