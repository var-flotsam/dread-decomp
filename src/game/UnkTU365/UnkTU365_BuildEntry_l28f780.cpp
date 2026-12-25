// Unit 365 (navmesh::CNavMeshGenerator): builds one collision object, runs the later passes over it and
// hands it to the collision manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "types.h"

struct UnkNavGenerator_ovb0229;
struct UnkTileOutlineList;

struct UnkListA_l28f780 : base::UnkVtableList<UnkNode30_l291390> {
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
        for (UnkNode30_l291390* node = head; node;) {
            UnkNode30_l291390* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

struct UnkListB_l28f780 : base::UnkVtableList<UnkNode30_l291390> {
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
        for (UnkNode30_l291390* node = head; node;) {
            UnkNode30_l291390* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

void fn_71002896f0(UnkNavGenerator_ovb0229* self, u8* arg, UnkCollisionObject** out);
void fn_710028ad84(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l28f780* list);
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
    UnkPart_l291390 part;
    fn_710028f954(UnkNoArg(), object, &list, &part, nullptr);
    fn_7100d46c60(Manager(), object);
    entry = nullptr;
    UnkListB_l28f780 list_b;
    UnkListB_l28f780 list_c;
    fn_7100290b20(UnkNoArg(), &part, &list, &list_b, &list_c, false);
    fn_710028e928(self, reinterpret_cast<u8*>(&part), reinterpret_cast<u8*>(&list_b), out);
    return 0;
}
