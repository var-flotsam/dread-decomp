// Unit 2578 (no reflected class): appends an id to the sound-id manager's list at +0xb0 unless it is still playing
// or listed already, loading it first when needed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "game/UnkSoundIdInstance.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU324.h"
#include "types.h"

class CFilePathStrId;
struct UnkMedia324;
struct UnkMediaObject;
bool fn_7100f00af4(UnkStruct_0x128* self, u32 channel, const CFilePathStrId* path, bool flag);
u32 fn_710021f2a8(UnkMediaObject* obj, const char* name);
u32 fn_710021f858(UnkMedia324* self);

namespace {

// A counted reference: a copy starts out empty and then takes the other's instance.
struct SoundRef {
    UnkSoundIdInstance* ptr;

    static void Retain(UnkSoundIdInstance* p) { __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST); }
    static void Release(UnkSoundIdInstance* p) {
        __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
        if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
            p->vf_0x10();
    }

    SoundRef() : ptr(nullptr) {}
    SoundRef(const SoundRef& other) : ptr(nullptr) { *this = other; }
    ~SoundRef() {
        if (ptr)
            Release(ptr);
    }
    SoundRef& operator=(const SoundRef& other) {
        UnkSoundIdInstance* p = other.ptr;
        if (ptr != p) {
            if (p)
                Retain(p);
            if (ptr)
                Release(ptr);
            ptr = p;
        }
        return *this;
    }
};

struct SoundEntry {
    u32 key;
    SoundRef ref;

    SoundEntry(u32 key, const SoundRef& ref) : key(key), ref(ref) {}
};

struct SoundNode {
    SoundEntry entry;
    SoundNode* next;

    explicit SoundNode(const SoundEntry& entry) : entry(entry), next(nullptr) {}
};

struct SoundList : base::UnkLinkedList<SoundNode> {
    SoundNode* Find(u32 key) {
        for (SoundNode* n = head; n; n = n->next)
            if (n->entry.key == key)
                return n;
        return nullptr;
    }

    SoundRef Get(u32 key) {
        if (SoundNode* n = Find(key))
            return n->entry.ref;
        return SoundRef();
    }

    void Add(SoundEntry entry) {
        void* mem = allocator->Allocate(sizeof(SoundNode), 8, flags);
        if (mem)
            PushBack(new (mem) SoundNode(entry));
    }
};

struct UnkSoundHashNode {
    u32 key;
    u8 pad_0x4[0x2c];
    UnkSoundHashNode* next;
};

}  // namespace

struct UnkSoundIds_lf014e8 {
    u8 pad_0x0[0x10];
    UnkSoundHashNode** buckets;  // 0x10
    u32 entry_count;        // 0x18
    u32 bucket_count;       // 0x1c
    u8 pad_0x20[0x30];
    SoundList loaded;  // 0x50
    u8 pad_0x78[8];
    SoundList playing;  // 0x80
    u8 pad_0xa8[8];
    SoundList pending;  // 0xb0
    u8 pad_0xd8[0x4a];
    bool enabled;  // 0x122

    bool IsKnown(u32 id) {
        if (entry_count == 0)
            return false;
        u32 index = id % bucket_count;
        UnkSoundHashNode** bucket = &buckets[index];
        if (!bucket)
            return false;
        for (UnkSoundHashNode* n = *bucket; n; n = n->next)
            if (n->key == id)
                return true;
        return false;
    }

    // Whether the instance playing under `id` has not finished yet.
    bool IsPlaying(u32 id) {
        if (SoundNode* n = playing.Find(id)) {
            SoundRef ref = n->entry.ref;
            u32 state = ref.ptr->state;
            return state != 0xa && state != 0xc;
        }
        return false;
    }
};
static_assert(__builtin_offsetof(UnkSoundIds_lf014e8, loaded) == 0x50, "loaded");
static_assert(__builtin_offsetof(UnkSoundIds_lf014e8, pending) == 0xb0, "pending");
static_assert(__builtin_offsetof(UnkSoundIds_lf014e8, enabled) == 0x122, "enabled");

bool fn_7100f014e8(UnkStruct_0x128* manager, u32 channel) {
    UnkSoundIds_lf014e8* self = reinterpret_cast<UnkSoundIds_lf014e8*>(manager);
    if (!self->enabled)
        return false;

    if (self->IsPlaying(channel) || self->pending.Find(channel))
        return true;
    if (!self->IsKnown(channel))
        return false;

    if (!self->loaded.Find(channel) && !fn_7100f00af4(manager, channel, nullptr, false))
        return false;

    SoundRef ref = self->loaded.Get(channel);
    fn_710021f2a8(reinterpret_cast<UnkMediaObject*>(ref.ptr), "int");
    fn_710021f858(reinterpret_cast<UnkMedia324*>(ref.ptr));
    fn_710021f950(reinterpret_cast<UnkMedia324*>(ref.ptr));
    SoundEntry entry(channel, ref);
    self->pending.Add(entry);
    return true;
}
