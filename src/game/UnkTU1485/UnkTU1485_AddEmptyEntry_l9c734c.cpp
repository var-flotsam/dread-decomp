// UnkTU1485: constructor that appends one entry (the empty string id, flag set) to its entry list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CNavMeshItemStage.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101a88c10[];

struct UnkEntry_l9c734c {
    CStrId id;
    bool flag;

    UnkEntry_l9c734c(const CStrId& id_, bool flag_) : id(id_), flag(flag_) {}
};

struct UnkList_l9c734c {
    u32 field_0x0;
    u32 count;
    alignas(UnkEntry_l9c734c) u8 storage[sizeof(UnkEntry_l9c734c)];

    UnkEntry_l9c734c* Entries() { return reinterpret_cast<UnkEntry_l9c734c*>(storage); }

    void Add(const CStrId& id, bool flag) {
        new (&Entries()[count]) UnkEntry_l9c734c(id, flag);
        ++count;
    }
};

struct UnkObject_l9c734c {
    void* vtable;
    u8 pad_0x8[0x40];
    UnkList_l9c734c list;
};

static_assert(__builtin_offsetof(UnkObject_l9c734c, list.count) == 0x4c);

struct UnkChild_9b7ddc;
struct UnkChildOwner;

void fn_71009c734c(UnkChild_9b7ddc* child, u32 index, void* arg, UnkChildOwner* owner) {
    fn_71009c5a24(child, index, arg, owner);
    UnkObject_l9c734c* self = reinterpret_cast<UnkObject_l9c734c*>(child);
    self->vtable = g_unk_7101a88c10 + 0x10;
    self->list.Add(CStrId(CStrId::Empty()), true);
}
