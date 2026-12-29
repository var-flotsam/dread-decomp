// Reflected setters that select an object's source by id: the current one if it already has the
// id, else the first listed source with it (none for id -1 or when no source has it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CNavMeshItemStage.h"
#include "game/UnkSourceDesc.h"
#include "game/UnkSourceList.h"

using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;
using base::reflection::UnkReflValue;

struct UnkSource {
    u8 pad_0x0[0x40];
    UnkSourceDesc* desc;
};

struct UnkSourceList;

struct UnkOwner {
    u8 pad_0x0[0x148];
    UnkSourceList sources;
    u8 pad_0x154[0x2c];
    UnkSource* current;
};

UnkReflValue fn_71009c2d74(void*, char* obj, UnkReflValue* const* args) {
    UnkOwner* self = static_cast<UnkOwner*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    u64 id = *refl_ArgValue<u64>(args[0]);
    if (!self->current || self->current->desc->id != id) {
        UnkSource* found = nullptr;
        if (id != u64(-1)) {
            for (u32 i = 0; i < self->sources.count; ++i) {
                UnkSource* src = fn_71009c0bf0(&self->sources, i);
                if (src && src->desc->id == id) {
                    found = src;
                    break;
                }
            }
        }
        fn_71009bfda8(self, found);
    }
    return refl_EmptyValue();
}

struct UnkSourceArg;

// Passes the argument (null when it has no type) to the first listed source with that id.
UnkReflValue fn_71009c28b8(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    UnkOwner* self = static_cast<UnkOwner*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkSourceArg* value = arg->type ? const_cast<UnkSourceArg*>(refl_ArgValue<UnkSourceArg>(arg)) : nullptr;
    u64 id = g_unk_717273ee10->id;
    if (id != u64(-1)) {
        for (u32 i = 0; i < self->sources.count; ++i) {
            UnkSource* src = fn_71009c0bf0(&self->sources, i);
            if (src && src->desc->id == id) {
                CNavMeshItemStage_AppendIdEntry(src, value);
                break;
            }
        }
    }
    return refl_EmptyValue();
}
