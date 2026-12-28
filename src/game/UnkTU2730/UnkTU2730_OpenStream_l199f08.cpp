// Unit 2730: returns a counted reference to the pack loaded from a path, reusing one the pack manager already
// lists or creating, loading and listing a new one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkPackRef_b0163.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkRefObj_b0188 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
};

static inline void Release(UnkRefObj_b0188* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

static inline void Retain(UnkRefObj_b0188* o) {
    __atomic_fetch_add(&o->ref_count, 1, __ATOMIC_SEQ_CST);
}

struct UnkRefPtr_b0188 {
    UnkRefObj_b0188* ref;

    // CLEANUP(steering): fixed-store: the moved-into reference cleared before it takes the object
    UnkRefPtr_b0188(UnkRefPtr_b0188&& o) {
        __builtin_memset(&ref, 0, sizeof(ref));
        if (UnkRefObj_b0188* p = o.ref) {
            __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST);
            if (UnkRefObj_b0188* old = ref)
                Release(old);
            ref = p;
        }
    }
    // CLEANUP(steering): fixed-store: through UnkRefPtr_b0188, whose move clears the reference first
    ~UnkRefPtr_b0188() {
        if (UnkRefObj_b0188* p = ref)
            Release(p);
    }
};

void fn_710119a9bc(base::global::CRntVector<UnkRefPtr_b0188>* v, u32 n);

struct UnkCutsceneStream_l0673fc;
void fn_71010673fc(UnkCutsceneStream_l0673fc* self);

struct UnkPack_l199f08 : UnkRefObj_b0188 {
    u8 pad_0xc[0x304];
    CFilePathStrId path;  // 0x310
};
static_assert(__builtin_offsetof(UnkPack_l199f08, path) == 0x310, "layout");

bool fn_7101067698(UnkPack_l199f08* self, const CFilePathStrId& path);

struct UnkPackManager_b0163 {
    u8 pad_0x0[0xe0];
    base::global::CRntVector<UnkRefPtr_b0188> packs;  // 0xe0
};

// Holds a count on one pack while it points at it.
struct UnkPackHold_l199f08 {
    UnkRefObj_b0188* ref;

    explicit UnkPackHold_l199f08(UnkRefObj_b0188* p) : ref(p) {
        if (p)
            Retain(p);
    }
    void Reset(UnkRefObj_b0188* p) {
        if (p)
            Retain(p);
        if (UnkRefObj_b0188* old = ref)
            Release(old);
        ref = p;
    }
    // A new reference of the caller's own to the same pack.
    UnkPackRef_b0163 Share() const {
        UnkPackRef_b0163 result;
        result.ptr = nullptr;
        if (UnkRefObj_b0188* p = ref) {
            Retain(p);
            if (UnkPackRefTarget_b0163* old = result.ptr)
                Release(reinterpret_cast<UnkRefObj_b0188*>(old));
            result.ptr = reinterpret_cast<UnkPackRefTarget_b0163*>(p);
        }
        return result;
    }
    ~UnkPackHold_l199f08() {
        if (UnkRefObj_b0188* p = ref)
            Release(p);
    }
};

// The listed pack loaded from `path`, or nullptr.
static inline UnkPack_l199f08* FindPack(const CFilePathStrId& path) {
    UnkPackManager_b0163* manager = static_cast<UnkPackManager_b0163*>(g_unk_7101d47330);
    for (UnkRefPtr_b0188& item : manager->packs) {
        UnkPack_l199f08* pack = static_cast<UnkPack_l199f08*>(item.ref);
        // The ids are compared as whole words.
        if (reinterpret_cast<const u64&>(pack->path) == reinterpret_cast<const u64&>(path))
            return pack;
    }
    return nullptr;
}

static inline void Append(base::global::CRntVector<UnkRefPtr_b0188>* v, UnkRefObj_b0188* p) {
    u32 n = v->count;
    u32 new_capacity = v->capacity;
    if (new_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_710119a9bc(v, new_capacity);
    UnkRefPtr_b0188& slot = v->data[v->count];
    slot.ref = nullptr;
    if (p) {
        Retain(p);
        if (UnkRefObj_b0188* old = slot.ref)
            Release(old);
        slot.ref = p;
    }
    ++v->count;
}

UnkPackRef_b0163 fn_7101199f08(UnkPackManager_b0163* self, const CFilePathStrId& path) {
    UnkPackHold_l199f08 pack(FindPack(path));
    if (!pack.ref) {
        UnkPack_l199f08* created = static_cast<UnkPack_l199f08*>(AllocateObject(0x528, 5));
        fn_71010673fc(reinterpret_cast<UnkCutsceneStream_l0673fc*>(created));
        pack.Reset(created);
        if (!fn_7101067698(created, path))
            return UnkPackRef_b0163{nullptr};
        Append(&self->packs, created);
    }
    fn_710109d0a0();
    return pack.Share();
}
