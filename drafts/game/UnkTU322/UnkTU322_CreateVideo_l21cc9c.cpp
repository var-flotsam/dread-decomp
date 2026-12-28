// Unit 322 (no reliable name): creates a player's media object for a path, tags it "int", adds the
// widget that shows it and returns the reference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrPair.h"
#include "game/UnkPathKey.h"
#include "types.h"

struct UnkRefObj_l21cc9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

static inline void RefAdd(UnkRefObj_l21cc9c* o) { __atomic_fetch_add(&o->ref_count, 1, __ATOMIC_SEQ_CST); }
static inline void RefRelease(UnkRefObj_l21cc9c* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

struct UnkRef {
    UnkRefObj_l21cc9c* ptr;
    UnkRef() : ptr(nullptr) {}
    ~UnkRef() {
        if (ptr)
            RefRelease(ptr);
    }
};

// A plain counted handle: Set takes a reference of the new object and drops the held one.
struct UnkRefHandle {
    UnkRefObj_l21cc9c* ptr;
    void Set(UnkRefObj_l21cc9c* p) {
        if (ptr == p)
            return;
        if (p)
            RefAdd(p);
        if (ptr)
            RefRelease(ptr);
        ptr = p;
    }
};

struct UnkPlayer;
struct UnkMedia324;
struct UnkCd80Player_b0246;
struct UnkCd80Ref_b0246;

UnkRef fn_710021cab8(UnkPlayer* player, const UnkPathKey& path, u32 a, u32 b);
void fn_710021f2a8(UnkRefObj_l21cc9c* obj, const char* name);
void fn_710021cd80(UnkCd80Player_b0246* self, UnkCd80Ref_b0246* ref);
u32 fn_710021f858(UnkMedia324* self);

UnkRef fn_710021cc9c(UnkPlayer* self, const UnkStrPair_0x10* path, u32 a, bool b) {
    UnkRef result = fn_710021cab8(self, *reinterpret_cast<const UnkPathKey*>(path), a, b);
    UnkRefObj_l21cc9c* obj = result.ptr;
    fn_710021f2a8(obj, "int");
    // The widget call borrows a counted reference; it is dropped through obj once the call returns.
    UnkRefHandle widget_ref;
    widget_ref.ptr = nullptr;
    widget_ref.Set(obj);
    fn_710021cd80(reinterpret_cast<UnkCd80Player_b0246*>(self), reinterpret_cast<UnkCd80Ref_b0246*>(&widget_ref));
    if (obj)
        RefRelease(obj);
    fn_710021f858(reinterpret_cast<UnkMedia324*>(result.ptr));
    return result;
}
