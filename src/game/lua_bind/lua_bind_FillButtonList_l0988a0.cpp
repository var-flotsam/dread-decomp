// Unit 2667 (tools/tu_map.py, "lua_bind"): a GUI script call that refills the list at the first argument with a
// button for each pair of the two name lists that follow, sorted by the first name when asked: a debug tunable
// button when the second name is a tunable's, else a plain one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2677.h"
#include "game/lua_bind.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern char g_unk_7101caf668[];  // a boolean list's vtable

struct UnkMissionLogList;
struct UnkMissionLogEntry_b59574;
struct UnkEntry_710109b9f0;

// Creates a list's next button in one of three styles and sets its text.
UnkMissionLogEntry_b59574* fn_71011c08e4(UnkMissionLogList* list, CStrId* text, s32 mode, bool flag);
void fn_7100b00370(UnkGuiDisplayObject* button, CStrId name);
// Sorts pairs by their first name.
void fn_710109b9f0(UnkEntry_710109b9f0* first, UnkEntry_710109b9f0* last);

// The list: its slots for clearing it and laying it out, and the row count it shows.
struct UnkButtonList_l0988a0 {
    void** vtable;
    u8 pad_0x8[0x230];
    s32 field_0x238;

    void vf_0x230() { reinterpret_cast<void (*)(UnkButtonList_l0988a0*)>(vtable[0x230 / 8])(this); }
    void vf_0x248() { reinterpret_cast<void (*)(UnkButtonList_l0988a0*)>(vtable[0x248 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkButtonList_l0988a0, field_0x238) == 0x238, "UnkButtonList layout");

// A list's button.
struct UnkListButton_l0988a0 {
    u8 pad_0x0[0x130];
    CStrId name;  // 0x130
    u8 pad_0x138[0x118];
    bool field_0x250;
};
static_assert(__builtin_offsetof(UnkListButton_l0988a0, field_0x250) == 0x250, "UnkListButton layout");

// A node of the argument reader's string list: a string and the next node.
struct UnkLuaNameNode_l0988a0 {
    CRntString text;
    UnkLuaNameNode_l0988a0* next;  // 0x30
};

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_l0988a0 : base::UnkVtableList<UnkLuaNameNode_l0988a0> {
    UnkLuaNameList_l0988a0() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_l0988a0() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }

    // The string at `index`, or null past the end.
    const CRntString* At(u32 index) const {
        if (index < count) {
            const UnkLuaNameNode_l0988a0* node = head;
            for (u32 i = 0; i < count; ++i) {
                if (i == index)
                    return &node->text;
                node = node->next;
            }
        }
        return nullptr;
    }
};

struct UnkLuaFlagNode_l0988a0 {
    bool value;
    UnkLuaFlagNode_l0988a0* next;
};

// A list of booleans filled by the argument reader's "B".
struct UnkLuaFlagList_l0988a0 : base::UnkVtableList<UnkLuaFlagNode_l0988a0> {
    UnkLuaFlagList_l0988a0() {
        vtable = g_unk_7101caf668 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaFlagList_l0988a0() {
        vtable = g_unk_7101caf668 + 0x10;
        Clear();
    }
};

struct UnkNamePair_l0988a0 {
    const CRntString* name;
    const CRntString* tunable;
};

// The pairs, in an array of a fixed size.
struct UnkNamePairs_l0988a0 : CRntVector<UnkNamePair_l0988a0> {
    explicit UnkNamePairs_l0988a0(u32 size) : CRntVector(0xc, 0) { Reserve(size); }
    ~UnkNamePairs_l0988a0() { Free(); }
};

template <const base::reflection::CClass* (*Class)()>
static inline bool Is_l0988a0(UnkGuiDisplayObject* object) {
    return fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(object->GetClass()),
                         reinterpret_cast<const base::reflection::CType*>(Class()));
}

template <const base::reflection::CClass* (*Class)()>
static inline UnkGuiDisplayObject* As_l0988a0(UnkGuiDisplayObject* object) {
    return object && Is_l0988a0<Class>(object) ? object : nullptr;
}

static inline UnkGuiDisplayObject* AddButton_l0988a0(UnkGuiDisplayObject* list, CStrId text, s32 mode) {
    return reinterpret_cast<UnkGuiDisplayObject*>(
        fn_71011c08e4(reinterpret_cast<UnkMissionLogList*>(list), &text, mode, false));
}

static inline const char* Text_l0988a0(const CRntString* string) {
    const char* text = string->data;
    return text ? text : g_empty_text;
}

// NON_MATCHING(minor): the second list's counter and node are in each other's registers.
int fn_71010988a0(lua_State* L) {
    UnkLuaNameList_l0988a0 names;
    UnkLuaNameList_l0988a0 tunables;
    UnkLuaFlagList_l0988a0 flagsA;
    UnkLuaFlagList_l0988a0 flagsB;
    UnkLuaFlagList_l0988a0 flagsC;
    bool sorted;
    UnkGuiDisplayObject* object = fn_710109b870(L, 1);
    if (object && fn_71010c0270(L, "_SSBBBb", &names, &tunables, &flagsA, &flagsB, &flagsC, &sorted)) {
        UnkNamePairs_l0988a0 pairs(names.count);
        for (u32 i = 0; i < names.count; ++i) {
            UnkNamePair_l0988a0 pair = {names.At(i), tunables.At(i)};
            pairs.PushBack(pair);
        }
        if (sorted)
            fn_710109b9f0(reinterpret_cast<UnkEntry_710109b9f0*>(pairs.begin()),
                          reinterpret_cast<UnkEntry_710109b9f0*>(pairs.end()));
        if (Is_l0988a0<fn_71011fe904>(object)) {
            UnkButtonList_l0988a0* list = reinterpret_cast<UnkButtonList_l0988a0*>(object);
            list->vf_0x248();
            list->field_0x238 = 10;
            for (u32 i = 0; i < pairs.count; ++i) {
                CStrId tunable(Text_l0988a0(pairs[i].tunable), true);
                CStrId name(Text_l0988a0(pairs[i].name), true);
                UnkGuiDisplayObject* button;
                if (tunable.data == &g_string_pool->empty || tunable == CStrId("[SUBMENU]", true)) {
                    button = AddButton_l0988a0(object, name, 0);
                } else {
                    button = AddButton_l0988a0(object, name, 1);
                    fn_7100b00370(As_l0988a0<fn_7100afffe4>(button), tunable);
                }
                UnkListButton_l0988a0* entry = reinterpret_cast<UnkListButton_l0988a0*>(button);
                entry->field_0x250 = true;
                entry->name = name;
            }
            list->vf_0x230();
        }
    }
    return 0;
}
