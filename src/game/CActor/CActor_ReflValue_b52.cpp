// Copy of fn_7100407018 (src/game/CCentralUnitAIComponent/CCentralUnitAIComponent_Value_b49.cpp) in
// CActor's unit: reads the object behind the lazily resolved handle at +0x38 of the holder (source
// +0x8, state +0x30) as a reflected value of the type fn_7100229688 describes, holding a counted
// reference to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkResolvedLink.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkEnumType;
UnkEnumType* fn_7100229688();

struct UnkCountedActor_b52 : base::RefCounted {
    void* field_0x10;
};

struct UnkActorRef_b52 {
    UnkCountedActor_b52* ptr;
    ~UnkActorRef_b52() {
        if (ptr && --ptr->ref_count == 0)
            ptr->Delete();
    }
};

struct UnkActorHolder_b52;  // a UnkResolvedLink

UnkReflValue fn_710023b068(UnkActorHolder_b52* self) {
    auto* holder = reinterpret_cast<UnkResolvedLink<void>*>(self);
    if (holder->state == 1) {
        {
            UnkRefPtr fresh = fn_710023b580(holder->source);
            fn_7100234f78(&holder->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        holder->state = 2;
    }
    UnkActorRef_b52 ref;
    ref.ptr = nullptr;
    if (auto* p = static_cast<UnkCountedActor_b52*>(holder->handle.ptr)) {
        ++p->ref_count;
        ref.ptr = p;
    }
    auto* type = reinterpret_cast<const base::reflection::CType*>(fn_7100229688());
    UnkReflValue value;
    value.alloc_flags = 2;
    value.data = nullptr;
    value.type = nullptr;
    fn_71000a18d4(&value, type, &ref, 0);
    return value;
}
