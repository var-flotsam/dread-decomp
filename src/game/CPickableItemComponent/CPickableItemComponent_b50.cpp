// In the CPickableItemComponent unit (unit 1493, name from reflection): fn_71009d0184 runs the base
// step (fn_71009cd5c4), clears +0x1b4, registers the object with the game manager under the id
// g_unk_717273ffc0 (fn_7100de9540) and hands the member at +0x168 a counted copy of the owner's
// (+0x18) name id at +0x30 (fn_71009d023c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU56.h"
#include "reflected/CPickableItemComponent.h"
#include "types.h"

extern base::global::CStrId g_unk_717273ffc0 __attribute__((visibility("hidden")));
void fn_71009cd5c4(char*);
struct UnkRefl_fn_71009d023c;
extern template bool base::reflection::refl_InitPropertyBlackboardIds<UnkRefl_fn_71009d023c>(
    base::reflection::PropertyBlackboardIds*, const base::global::CStrId&);

void fn_71009d0184(char* self) {
    CPickableItemComponent* component = reinterpret_cast<CPickableItemComponent*>(self);
    fn_71009cd5c4(self);
    component->elapsed_time = 0.0f;
    fn_7100de9540(g_unk_7101d47310, g_unk_717273ffc0, reinterpret_cast<UnkWeakTarget*>(self));
    base::reflection::PropertyBlackboardIds* m = &component->blackboard_ids;
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(
            reinterpret_cast<UnkActor*>(component->owner)->field_0x30);
    {
        union Id {
            base::global::CStrId id;
            Id() {}
            ~Id() { id.~CStrId(); }
        } u;
        u.id.data = d;
        if (&g_string_pool->empty != d)
            ++d->ref_count;
        base::reflection::refl_InitPropertyBlackboardIds<UnkRefl_fn_71009d023c>(
            m, u.id);
    }
}

// fn_71009d377c: whether the player's inventory (+0x270) holds the item named by the id at +0x98,
// when the flag at +0x129 is set (built through a string-id handle, fn_7100ae986c).
struct UnkPlayer;
struct UnkInventory;
struct UnkStrIdHandle;
using base::global::CStrId;
void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

struct UnkPlayer_71009d377c {
    u8 pad_0x0[0x270];
    UnkInventory* field_0x270;  // 0x270
};

struct UnkPickableItem_71009d377c {
    u8 pad_0x0[0x98];
    base::global::CStrId field_0x98;  // 0x98
    u8 pad_0xa0[0x89];
    u8 field_0x129;  // 0x129
};

bool fn_71009d377c(char* self) {
    UnkPickableItem_71009d377c* item = reinterpret_cast<UnkPickableItem_71009d377c*>(self);
    UnkPlayer_71009d377c* player = reinterpret_cast<UnkPlayer_71009d377c*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !item->field_0x129)
        return false;
    UnkInventory* inventory = player->field_0x270;
    alignas(CGameBBPropID) char storage[sizeof(CGameBBPropID)];
    CGameBBPropID& q = *reinterpret_cast<CGameBBPropID*>(storage);
    fn_7100ae986c(reinterpret_cast<UnkStrIdHandle*>(&q), item->field_0x98);
    bool r = fn_71011428bc(inventory, q);
    q.id.~CStrId();
    return r;
}

// Unit 1493 (CPickableItemComponent): reads an item description from a file: two values, six strings
// and a flag for fn_71009cfe98, then, while the file has data left, two flags, a handle by name and a
// value. Names and layouts are placeholders.
using base::global::CRntFile;

// A handle built in place from an id by fn_7100ae986c, released when it goes out of scope.
class UnkStrIdHandleTemp_l9cfbf0 {
public:
    explicit UnkStrIdHandleTemp_l9cfbf0(const CStrId& id) { fn_7100ae986c(get(), id); }
    ~UnkStrIdHandleTemp_l9cfbf0() { get()->id.~CStrId(); }
    UnkStrIdHandle* get() { return reinterpret_cast<UnkStrIdHandle*>(storage); }
    const UnkStrIdHandle& value() { return *get(); }

private:
    alignas(UnkStrIdHandle) char storage[sizeof(UnkStrIdHandle)];
};

struct UnkItemDesc_l9cfe98;
void CPickableItemComponent_SetIdsStringsAndKind(UnkItemDesc_l9cfe98* self, f32 value_0xa8, f32 value_0x50, const char* id_0x98,
                   const char* kind, const char* id_0xa0, const char* id_0xb8, const char* string_0xc0,
                   const char* string_0xf0, bool flag);

struct UnkPickableItem_l9cfbf0 {
    u8 pad_0x0[0xac];
    u32 field_0xac;
    u8 pad_0xb0[0xf0];
    UnkStrIdHandle field_0x1a0;
    u8 field_0x1b0;
    u8 field_0x1b1;
    bool field_0x1b2;
};
static_assert(__builtin_offsetof(UnkPickableItem_l9cfbf0, field_0x1a0) == 0x1a0, "layout");

static inline bool HasData(const CRntFile* file) {
    return file->position < file->size;
}

bool CPickableItemComponent_ReadItemDataFromFile(UnkPickableItem_l9cfbf0* self, CRntFile* file) {
    const char* id_0x98;
    f32 value_0xa8 = 0.0f;
    f32 value_0x50 = 0.0f;
    const char* kind;
    const char* id_0xa0;
    const char* id_0xb8;
    const char* string_0xc0;
    const char* string_0xf0;
    bool flag;
    CRntFile_Seek(file, 0, 0);
    CRntFile_ReadCString(file, &id_0x98);
    CRntFile_Read(file, &value_0xa8, 4, 1);
    CRntFile_Read(file, &value_0x50, 4, 1);
    CRntFile_ReadCString(file, &kind);
    CRntFile_ReadCString(file, &id_0xa0);
    CRntFile_ReadCString(file, &id_0xb8);
    CRntFile_ReadCString(file, &string_0xc0);
    CRntFile_ReadCString(file, &string_0xf0);
    CRntFile_Read(file, &flag, 1, 1);
    CPickableItemComponent_SetIdsStringsAndKind(reinterpret_cast<UnkItemDesc_l9cfe98*>(self), value_0xa8, value_0x50, id_0x98, kind,
                  id_0xa0, id_0xb8, string_0xc0, string_0xf0, flag);

    if (HasData(file)) {
        u8 value;  // unset in the original: the read fills it
        CRntFile_Read(file, &value, 1, 1);
        self->field_0x1b1 = value;
    }
    if (HasData(file)) {
        u8 value = 0;
        CRntFile_Read(file, &value, 1, 1);
        self->field_0x1b0 = value;
    }
    if (HasData(file)) {
        const char* name;
        CRntFile_ReadCString(file, &name);
        self->field_0x1a0 = UnkStrIdHandleTemp_l9cfbf0(CStrId(name, true)).value();
    }
    if (HasData(file))
        CRntFile_Read(file, &self->field_0xac, 4, 1);
    self->field_0x1b2 = false;
    return true;
}
