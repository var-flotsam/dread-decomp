// Unit 365 (navmesh::CNavMeshGenerator): builds one collision object, runs the later passes over it and
// hands it to the collision manager. Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "types.h"

extern char g_unk_7101a20ff0[];

struct UnkNavGenerator_ovb0229;
struct UnkTileOutlineList;

void fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b);

struct UnkNode30_l28f780 {
    u8 pad_0x0[0x30];
    UnkNode30_l28f780* next;  // 0x30
};

struct UnkListA_l28f780 : base::UnkVtableList<UnkNode30_l28f780> {
    UnkListA_l28f780() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkListA_l28f780() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        base::IAllocator* owner = allocator;
        for (UnkNode30_l28f780* node = head; node;) {
            UnkNode30_l28f780* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

struct UnkListB_l28f780 : base::UnkVtableList<UnkNode30_l28f780> {
    UnkListB_l28f780() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkListB_l28f780() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        base::IAllocator* owner = allocator;
        for (UnkNode30_l28f780* node = head; node;) {
            UnkNode30_l28f780* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

struct UnkPart_l28f780 {
    u8 data[0x40];
    UnkPart_l28f780() { fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(this)); }
    ~UnkPart_l28f780() { fn_7100123fb0(reinterpret_cast<UnkTileOutlineList*>(this)); }
};

void fn_71002896f0(UnkNavGenerator_ovb0229* self, u8* arg, UnkCollisionObject** out);
void fn_710028ad84(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l28f780* list);
void fn_710028f954(UnkNoArg, UnkCollisionObject* entry, UnkListA_l28f780* list, UnkPart_l28f780* part, void* extra);
void fn_7100290b20(UnkNoArg, UnkPart_l28f780* part, UnkListA_l28f780* a, UnkListB_l28f780* b, UnkListB_l28f780* c,
                   bool flag);

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

u32 fn_710028f780(UnkNavGenerator_ovb0229* self, u8* arg, u8* out) {
    UnkCollisionObject* entry;
    fn_71002896f0(self, arg, &entry);
    UnkListA_l28f780 list;
    UnkCollisionObject* object = entry;
    fn_710028ad84(self, object, &list);
    UnkPart_l28f780 part;
    fn_710028f954(UnkNoArg(), object, &list, &part, nullptr);
    fn_7100d46c60(Manager(), object);
    entry = nullptr;
    UnkListB_l28f780 list_b;
    UnkListB_l28f780 list_c;
    fn_7100290b20(UnkNoArg(), &part, &list, &list_b, &list_c, false);
    fn_710028e928(self, reinterpret_cast<u8*>(&part), reinterpret_cast<u8*>(&list_b), out);
    return 0;
}
