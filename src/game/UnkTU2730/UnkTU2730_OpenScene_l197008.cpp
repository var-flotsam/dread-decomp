// Unit 2730 (the cutscene manager): stops the current scene and makes the one loaded from a path current, a listed
// one or (when asked) one created here, starts it under an id and returns a counted reference to it. Empty when the
// player is dead or nothing was found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkPackRef_b0163.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkMaskedId;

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

struct UnkCutsceneStream_l0673fc;
void fn_71010673fc(UnkCutsceneStream_l0673fc* self);

struct UnkPack_l199f08 : UnkRefObj_b0188 {
    u8 pad_0xc[0x304];
    CFilePathStrId path;  // 0x310
};
static_assert(__builtin_offsetof(UnkPack_l199f08, path) == 0x310, "layout");

bool fn_7101067698(UnkPack_l199f08* self, const CFilePathStrId& path);
void fn_710106be24(UnkPack_l199f08* self, const UnkMaskedId& id);

// A counted reference to a pack.
struct UnkPackHold_l197008 {
    UnkRefObj_b0188* ref;

    explicit UnkPackHold_l197008(UnkRefObj_b0188* p) : ref(p) {
        if (p)
            Retain(p);
    }
    template <class T>
    void Set(T* p) {
        if (ref != p) {
            if (p)
                Retain(p);
            if (UnkRefObj_b0188* old = ref)
                Release(old);
            ref = p;
        }
    }
    ~UnkPackHold_l197008() {
        if (UnkRefObj_b0188* p = ref)
            Release(p);
    }
};

struct UnkPackManager_b0163;

// What this function reads of the manager.
struct UnkPackManagerView_l197008 {
    u8 pad_0x0[0x58];
    UnkPackHold_l197008 current;  // 0x58
    u8 pad_0x60[0xe0 - 0x60];
    base::global::CRntVector<UnkPack_l199f08*> packs;  // 0xe0
};

struct UnkPlayerLife_l197008 {
    u8 pad_0x0[0x54];
    f32 life;
};

// A reference to the listed pack loaded from `path`, or an empty one.
static inline UnkPackHold_l197008 FindPack(const CFilePathStrId& path) {
    UnkPackManagerView_l197008* manager = static_cast<UnkPackManagerView_l197008*>(g_unk_7101d47330);
    for (UnkPack_l199f08* pack : manager->packs) {
        // The ids are compared as whole words.
        if (reinterpret_cast<const u64&>(pack->path) == reinterpret_cast<const u64&>(path))
            return UnkPackHold_l197008(pack);
    }
    return UnkPackHold_l197008(nullptr);
}

// A new reference of the caller's own to `p`.
static inline UnkPackRef_b0163 Share(UnkRefObj_b0188* p) {
    UnkPackRef_b0163 result;
    result.ptr = nullptr;
    if (p) {
        Retain(p);
        if (UnkPackRefTarget_b0163* old = result.ptr)
            Release(reinterpret_cast<UnkRefObj_b0188*>(old));
        result.ptr = reinterpret_cast<UnkPackRefTarget_b0163*>(p);
    }
    return result;
}

UnkPackRef_b0163 fn_7101197008(UnkPackManager_b0163* self, const CFilePathStrId& path, const UnkMaskedId& id,
                               bool create) {
    UnkPackManagerView_l197008* manager = reinterpret_cast<UnkPackManagerView_l197008*>(self);
    if (manager->current.ref)
        fn_710106838c(manager->current.ref);

    UnkGameManager* game = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(game);
    bool keeps_running = fn_7100deabe4(game) || fn_7100deac04(game);
    if (player && !keeps_running) {
        UnkPlayerLife_l197008* life = reinterpret_cast<UnkPlayerLife_l197008*>(player->ammo);
        if (life && life->life <= 0.0f)
            return UnkPackRef_b0163{nullptr};
    }

    if (create) {
        UnkPack_l199f08* created = static_cast<UnkPack_l199f08*>(AllocateObject(0x528, 5));
        fn_71010673fc(reinterpret_cast<UnkCutsceneStream_l0673fc*>(created));
        if (fn_7101067698(created, path))
            manager->current.Set(created);
    } else {
        UnkPackHold_l197008 found = FindPack(path);
        manager->current.Set(found.ref);
    }

    if (!manager->current.ref)
        return UnkPackRef_b0163{nullptr};
    fn_710106be24(static_cast<UnkPack_l199f08*>(manager->current.ref), id);
    return Share(manager->current.ref);
}
