// Unit 2666 (lua_bind): a script binding that turns its list of names into string ids and hands them, with
// two times, a flag and a text, to the names manager; returns its answer. Names and layouts are placeholders.
#include "../../../lib/lua/lua.h"
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/UnkTU2615.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

// A node of the argument reader's string list: a string and the next node.
struct UnkLuaNameNode_l08d620 {
    CRntString text;
    UnkLuaNameNode_l08d620* next;  // 0x30
};

// A list of strings filled by the argument reader's "S".
struct UnkLuaNameList_l08d620 : base::UnkVtableList<UnkLuaNameNode_l08d620> {
    UnkLuaNameList_l08d620() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLuaNameList_l08d620() {
        vtable = g_unk_7101a1a070 + 2;
        ClearDestroying();
    }
};

// A growable list of string ids (CRntVector's layout) whose growth moves the ids over, releasing the
// moved-from ones.
struct UnkIdList_l08d620 {
    CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdList_l08d620()
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(0xf),
          allocator(GetDefaultAllocator()) {}
    ~UnkIdList_l08d620() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    // Appends the id, taking it over.
    void EmplaceBack(CStrId&& id) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        if (old_capacity < new_capacity) {
            Reallocate(new_capacity);
            n = count;
        }
        CStrId::MoveConstruct(&data[n], id);
        ++count;
    }

private:
    // Allocates new_capacity ids and moves the ids over, freeing the old array.
    CStrId* MoveTo(u32 new_capacity) {
        CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)new_capacity * sizeof(CStrId), 8, flags));
        if (CStrId* old = data) {
            u64 j = 0;
            for (u32 i = 0; i < count; ++i, ++j, ++old) {
                CStrId::MoveConstruct(&p[j], *old);
                old->Reset();
            }
            allocator->Free(data);
        }
        return p;
    }

    void Reallocate(u32 new_capacity) {
        data = MoveTo(new_capacity);
        capacity = new_capacity;
    }
};

struct UnkAp_la6faf0;

// A callback: an object and a function to call on it, taken by value; its copy constructor makes a caller
// pass a copy's address.
struct UnkApCallback_la6faf0 {
    UnkAp_la6faf0* object;
    void (*function)(UnkAp_la6faf0*);
    UnkApCallback_la6faf0(UnkAp_la6faf0* o, void (*f)(UnkAp_la6faf0*)) : object(o), function(f) {}
    UnkApCallback_la6faf0(const UnkApCallback_la6faf0& other) : object(other.object), function(other.function) {}
};

// The existing declaration (fn_7100a6faf0.cpp) returns void; this caller uses the bool it returns.
bool fn_7100fb7a1c(f32 a, f32 b, void* manager, const CRntVector<CStrId>* names, u32 c, u32 d, void* e,
                   UnkApCallback_la6faf0 callback);

// The names manager (0xa0 bytes), created on first use.
static inline void* NamesManager() {
    void* manager = g_unk_717274ea80;
    if (!manager) {
        manager = AllocateObject(0xa0, 0x3f);
        fn_7100fb790c(manager);
        g_unk_717274ea80 = manager;
    }
    return manager;
}

int fn_710108d620(lua_State* L) {
    UnkLuaNameList_l08d620 names;
    const char* text;
    bool flag;
    f32 a;
    f32 b;
    if (!fn_71010c0270(L, "Sbffs", &names, &flag, &a, &b, &text))
        return fn_71010c0b40(L, "b", false);

    UnkIdList_l08d620 ids;
    for (UnkLuaNameNode_l08d620* node = names.head; node; node = node->next)
        ids.EmplaceBack(CStrId(node->text, true));
    void* manager = NamesManager();
    bool ok = fn_7100fb7a1c(a, b, manager, reinterpret_cast<const CRntVector<CStrId>*>(&ids), flag, 1,
                            const_cast<char*>(text), UnkApCallback_la6faf0(nullptr, nullptr));
    return fn_71010c0b40(L, "b", ok);
}
