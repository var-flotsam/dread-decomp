// Unit 2621 (the save system): builds an entry for every file the save device lists and appends those
// that load to the command's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkTU2621.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;

// A node of the list of names the device fills.
struct UnkNameNode_lfc41e4 {
    CRntString str;
    UnkNameNode_lfc41e4* next;  // 0x30
};

// The list of names, with its own vtable.
struct UnkNameList_lfc41e4 : base::UnkVtableList<UnkNameNode_lfc41e4> {
    UnkNameList_lfc41e4() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkNameList_lfc41e4() {
        vtable = g_unk_7101a1a070 + 2;
        for (UnkNameNode_lfc41e4* n = head; n;) {
            UnkNameNode_lfc41e4* next = n->next;
            n->~UnkNameNode_lfc41e4();
            allocator->Free(n);
            n = next;
        }
    }
};

struct UnkPointerNode_lfc41e4 {
    void* value;
    UnkPointerNode_lfc41e4* next;
};

// The entry's list of blackboards.
struct UnkBlackboardList_lfc41e4 : base::UnkVtableList<UnkPointerNode_lfc41e4> {
    UnkBlackboardList_lfc41e4() {
        vtable = g_unk_7101aa9ac0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 3;
    }
    ~UnkBlackboardList_lfc41e4() {
        vtable = g_unk_7101aa9ac0 + 0x10;
        Clear();
    }
};

// A string built with a reserved size.
struct UnkSizedString_lfc41e4 {
    alignas(8) u8 storage[sizeof(CRntString)];

    explicit UnkSizedString_lfc41e4(u32 size) {
        fn_710007eba0(reinterpret_cast<UnkString_7100fc4b34*>(this), size);
    }
    ~UnkSizedString_lfc41e4() { reinterpret_cast<CRntString*>(this)->~CRntString(); }
};

// A zeroed text with the word that follows it.
struct alignas(4) UnkSlotText_lfc41e4 {
    u8 text[0x25];
    u32 field_0x28;

    UnkSlotText_lfc41e4() : field_0x28(0) { __builtin_memset(text, 0, sizeof(text)); }
};

// A save slot's data (game/UnkEntryData_b0235.h), as the constructor fills it.
struct UnkSlotData_lfc41e4 {
    bool used = false;
    UnkSlotText_lfc41e4 field_0x4;
    u8 field_0x30[0x16];
    u8 field_0x48[7] __attribute__((aligned(8))) = {};
    bool field_0x4f = true;
    u8 field_0x50[0x1a] = {};
    u8 field_0x6c[0x14] __attribute__((aligned(4))) = {};
    UnkSizedString_lfc41e4 name{0};  // 0x80

    UnkSlotData_lfc41e4() { __builtin_memset(field_0x30, 0, sizeof(field_0x30)); }
};
static_assert(sizeof(UnkSlotData_lfc41e4) == 0xb0, "UnkSlotData_lfc41e4 layout");

struct UnkSlotEntry_lfc41e4 {
    CRntString scenario{g_empty_text};          // 0x0
    CRntString name{g_empty_text};              // 0x30
    CRntString project{g_empty_text};           // 0x60
    CRntString s2{g_empty_text};                // 0x90
    CRntString s3{g_empty_text};                // 0xc0
    UnkBlackboardList_lfc41e4 blackboards;      // 0xf0
    CRntString c{g_empty_text};                 // 0x120
    bool valid = true;                          // 0x150
    UnkSlotData_lfc41e4 data;                   // 0x158
};
static_assert(sizeof(UnkSlotEntry_lfc41e4) == 0x208, "UnkSlotEntry_lfc41e4 layout");

struct UnkSaveSystem_b0235;
struct UnkEntry_b0235;
struct UnkSaveTarget_b0235;

struct UnkSaveCommand_b0235 {
    u32 kind;  // 0x0
    u8 flag;   // 0x4
    u8 pad_0x5[0xb];
    UnkSaveTarget_b0235* target;  // 0x10
};

u32 fn_710002e3ec(void* table, const CRntString* path, u32 mode, bool a, bool b, UnkNameList_lfc41e4* out);
struct UnkSaveSlot_fc4640;
bool fn_7100fc4640(UnkSaveSystem_b0235* self, const CRntString* path, UnkSaveSlot_fc4640* slot);
void fn_7100fc6e20(base::global::CRntVector<UnkEntry_b0235>* self, const UnkEntry_b0235* value);

s32 fn_7100fc41e4(UnkSaveSystem_b0235* self, UnkSaveCommand_b0235* command) {
    UnkNameList_lfc41e4 names;
    ++g_empty_str_id.data->reads;
    if (!fn_710002e3ec(g_unk_71729f0020, &g_empty_str_id.data->String(), 0, true, false, &names)) {
        for (UnkNameNode_lfc41e4* n = names.head; n; n = n->next) {
            UnkSlotEntry_lfc41e4 entry;
            if (fn_7100fc4640(self, &n->str, reinterpret_cast<UnkSaveSlot_fc4640*>(&entry)))
                fn_7100fc6e20(reinterpret_cast<base::global::CRntVector<UnkEntry_b0235>*>(&command->target),
                              reinterpret_cast<const UnkEntry_b0235*>(&entry));
        }
    }
    return 0;
}
