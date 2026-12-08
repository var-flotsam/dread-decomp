// Unit 2578 (no reflected class): queues an id on the sound-id manager's pending list (+0xb0) unless it is
// already playing or queued, loading its media first when needed. Names and layouts are placeholders.
#include "game/UnkSoundIdInstance.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU324.h"
#include "types.h"

struct UnkPathId;
struct UnkMedia324;
bool fn_7100f00af4(UnkStruct_0x128* self, u32 id, UnkPathId* path, bool flag);
void fn_710021f2a8(UnkMedia324* self, const char* type_name);
u32 fn_710021f858(UnkMedia324* self);

namespace {

struct SoundRef {
    UnkSoundIdInstance* ptr;

    static void Retain(UnkSoundIdInstance* p) { __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST); }
    static void Release(UnkSoundIdInstance* p) {
        __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
        if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
            p->vf_0x10();
    }

    SoundRef() : ptr(nullptr) {}
    SoundRef(const SoundRef& other) : ptr(other.ptr) {
        if (ptr)
            Retain(ptr);
    }
    ~SoundRef() {
        if (UnkSoundIdInstance* p = ptr)
            Release(p);
    }
    SoundRef& operator=(const SoundRef& other) {
        UnkSoundIdInstance* p = other.ptr;
        if (p) {
            Retain(p);
            if (UnkSoundIdInstance* old = ptr)
                Release(old);
            ptr = p;
        }
        return *this;
    }
    UnkMedia324* Media() const { return reinterpret_cast<UnkMedia324*>(ptr); }
};

struct SoundNode {
    u32 key;
    SoundRef ref;
    SoundNode* next;
};

struct SoundList {
    u32 count;
    SoundNode* head;
    SoundNode* tail;

    SoundNode* Find(u32 key) {
        for (SoundNode* n = head; n; n = n->next)
            if (n->key == key)
                return n;
        return nullptr;
    }
};

struct UnkHashNode {
    u32 key;
    u8 pad_0x4[0x2c];
    UnkHashNode* next;
};

struct UnkAllocator {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* Alloc(u64 size, u64 align, u32 heap);
};

}  // namespace

struct UnkStruct_0x128 {
    u8 pad_0x0[0x10];
    UnkHashNode** buckets;  // 0x10
    u32 entry_count;        // 0x18
    u32 bucket_count;       // 0x1c
    u8 pad_0x20[0x30];
    SoundList loaded;  // 0x50
    u8 pad_0x68[0x18];
    SoundList playing;  // 0x80
    u8 pad_0x98[0x18];
    SoundList pending;  // 0xb0
    UnkAllocator* allocator;  // 0xc8
    u32 heap;                 // 0xd0
    u8 pad_0xd4[0x4e];
    bool enabled;  // 0x122

    bool IsKnown(u32 id) {
        if (entry_count == 0)
            return false;
        UnkHashNode** bucket = &buckets[id % bucket_count];
        if (!bucket)
            return false;
        for (UnkHashNode* n = *bucket; n; n = n->next)
            if (n->key == id)
                return true;
        return false;
    }

    void PushPending(u32 id, SoundRef ref) { AppendPending(id, ref); }

    void AppendPending(u32 id, SoundRef ref) {
        SoundNode* node = static_cast<SoundNode*>(allocator->Alloc(sizeof(SoundNode), 8, heap));
        if (node) {
            node->key = id;
            node->ref.ptr = nullptr;
            node->ref = ref;
            node->next = nullptr;
            if (pending.count) {
                pending.tail->next = node;
                node->next = nullptr;
                pending.count++;
                pending.tail = node;
            } else {
                pending.head = pending.tail = node;
                pending.count = 1;
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkStruct_0x128, loaded) == 0x50, "loaded");
static_assert(__builtin_offsetof(UnkStruct_0x128, pending) == 0xb0, "pending");
static_assert(__builtin_offsetof(UnkStruct_0x128, enabled) == 0x122, "enabled");

bool fn_7100f014e8(UnkStruct_0x128* self, u32 channel) {
    if (!self->enabled)
        return false;

    for (SoundNode* n = self->playing.head; n; n = n->next) {
        if (n->key == channel) {
            u32 state;
            {
                SoundRef ref = n->ref;
                state = ref.ptr->state;
            }
            if (state != 0xc && state != 0xa)
                return true;
            break;
        }
    }

    if (self->pending.Find(channel))
        return true;
    if (!self->IsKnown(channel))
        return false;

    SoundNode* loaded = self->loaded.Find(channel);
    if (!loaded) {
        if (!fn_7100f00af4(self, channel, nullptr, false))
            return false;
        loaded = self->loaded.Find(channel);
    }

    SoundRef ref = loaded ? loaded->ref : SoundRef();
    fn_710021f2a8(ref.Media(), "int");
    fn_710021f858(ref.Media());
    fn_710021f950(ref.Media());
    self->PushPending(channel, ref);
    return true;
}
