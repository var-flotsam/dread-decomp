// Unit 1115 (the registry of objects, as src/game/UnkTU1115/UnkTU1115_Registry_ovb0255.cpp): creates an
// object with the given name and id, appends it to the registry's objects and files it by id in the
// index.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkLeftoverReg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkQueryTag_b50.h"
#include "game/UnkRegistry_b0255.h"
#include "game/UnkTU1115.h"
#include "types.h"

struct UnkQueryEntry_b50;

// The holder and tag as the unit's other file declares this function.
struct UnkQueryHolder_b50;

void CreateAndRegisterObjectByNameAndId(UnkQueryHolder_b50* holder, UnkQueryTag_b50 tag, void* data, u32 mode) {
    auto* self = reinterpret_cast<UnkRegistry_b0255*>(holder);
    const auto* name = static_cast<const base::global::CStrId*>(data);
    u32 id = mode;
    UnkRegObj_b0255* obj = new (AllocateObject(sizeof(UnkRegObj_b0255), 4))
        UnkRegObj_b0255(self, *name, id, g_unk_7101a6b7f0);
    self->objects.PushBack(obj);
    AppendU32KeyU64ValueToSmallDictionary(&self->index, &id, reinterpret_cast<UnkQueryEntry_b50* const*>(&obj));
}
