// CSpawnPointComponent's unit (2704): assigns a holder of a (key, reflected value) pair, held inline
// (state 1) or referred to (state 2), from another one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkBoundObj;
struct UnkAssignedRecord_a1ba4;

// Where a value's payload is: behind the pointer when held by reference or too large, else in place.
static inline void* PayloadOf(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

// Releases the payload a value owns.
static inline void DestroyPayload(UnkReflValue* v) {
    if (v->type) {
        bool released = fn_7100deabe4(g_unk_7101d47310);
        void* payload = PayloadOf(v);
        if (released) {
            fn_7100232124(static_cast<UnkBoundObj*>(payload));
        } else if (payload) {
            fn_710007c0e4(static_cast<base::global::CRntFile*>(payload));
            fn_7100083c00(payload);
        }
    }
}

// The holder when its state is 2: it refers to a key and a value elsewhere.
struct UnkKeyedValueRef_l12f4a0 {
    u32* key;             // 0x0
    UnkReflValue* value;  // 0x8
};

// The holder when its state is 1: it holds the key and the value itself.
struct UnkKeyedValue_l12f4a0 {
    u32 key;             // 0x0
    UnkReflValue value;  // 0x8
    u32 state;           // 0x20

    u32& Key() { return state == 2 ? *reinterpret_cast<UnkKeyedValueRef_l12f4a0*>(this)->key : key; }
    UnkReflValue& Value() { return state == 2 ? *reinterpret_cast<UnkKeyedValueRef_l12f4a0*>(this)->value : value; }
};
static_assert(__builtin_offsetof(UnkKeyedValue_l12f4a0, state) == 0x20, "layout");

UnkKeyedValue_l12f4a0* fn_710112f4a0(UnkKeyedValue_l12f4a0* self, const UnkKeyedValue_l12f4a0* other) {
    UnkReflValue* dst;
    const UnkReflValue* src;
    switch (other->state) {
    case 1:
        self->Key() = other->key;
        dst = &self->Value();
        DestroyPayload(dst);
        src = &other->value;
        break;
    case 2: {
        const UnkKeyedValueRef_l12f4a0* ref = reinterpret_cast<const UnkKeyedValueRef_l12f4a0*>(other);
        self->Key() = *ref->key;
        src = ref->value;
        dst = &self->Value();
        DestroyPayload(dst);
        break;
    }
    default:
        return self;
    }
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(dst), reinterpret_cast<const UnkAssignedRecord_a1ba4*>(src));
    return self;
}
