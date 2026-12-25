// Unit 99 (base::snd::CSoundSystemATK): starts the sound of an id with up to eight tracks, each looked up by
// its key. The sound is made on the engine heap when the id has none, and the sound thread is told what
// happened.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU58.h"
#include "game/UnkTU99.h"

using base::snd::UnkSoundSystemATK;

struct UnkSoundCommand;
struct UnkSoundStart;
void fn_71000f43c0(void* sound);
void fn_71000f44cc(void* self, void* target, UnkSoundCommand* command);

template <class K>
struct UnkSndNode_l102a40 {
    K key;                      // 0x0
    void* value;                // 0x8
    UnkSndNode_l102a40* next;   // 0x10: the list of all nodes
    UnkSndNode_l102a40* prev;   // 0x18
    UnkSndNode_l102a40* chain;  // 0x20: the next node of the bucket

    // The back link, through an accessor (its store may alias the map's own links).
    UnkSndNode_l102a40*& Prev() { return prev; }
};

template <class K>
struct UnkSndMap_l102a40 {
    typedef UnkSndNode_l102a40<K> Node;

    base::IAllocator* allocator;  // 0x0
    u32 flags;                      // 0x8
    u32 count;                      // 0xc
    Node** buckets;                 // 0x10
    u32 used;                       // 0x18
    u32 bucket_count;               // 0x1c
    u8 pad_0x20[0x18];
    Node* tail;  // 0x38
    Node* head;  // 0x40

    // The bucket of `key` (its low 32 bits modulo the bucket count); null while the map is unused.
    Node** BucketOf(K key) {
        if (!used)
            return nullptr;
        return static_cast<u32>(key) % bucket_count + buckets;
    }

    // The node of `key` in its bucket `bucket` (from BucketOf).
    static Node* FindIn(Node** bucket, K key) {
        if (!bucket)
            return nullptr;
        Node* n = *bucket;
        for (; n; n = n->chain) {
            if (n->key == key)
                break;
        }
        return n;
    }

    Node* Find(K key) { return FindIn(BucketOf(key), key); }

    bool Contains(K key) { return Find(key) != nullptr; }

    // The value of a key known to be there.
    void* At(K key) {
        Node* n = *BucketOf(key);
        while (n->key != key)
            n = n->chain;
        return n->value;
    }

    // Adds a node for `key` (its value null) at the head of its bucket `bucket` (from BucketOf) and at the
    // end of the list.
    void Add(const K& key) {
        Node** bucket = used ? static_cast<u32>(key) % bucket_count + buckets : nullptr;
        Node* old_head = *bucket;
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (n) {
            n->key = key;
            n->value = nullptr;
            n->next = nullptr;
            n->prev = nullptr;
            n->chain = nullptr;
        }
        n->chain = old_head;
        *bucket = n;
        Node** link = &head;
        if (!*link) {
            *link = n;
        } else if (tail) {
            n->Prev() = tail;
            link = &tail->next;
            *link = n;
        }
        tail = n;
        ++count;
    }
};
static_assert(sizeof(UnkSndMap_l102a40<u32>) == 0x48, "layout");

// The resource a request names: its handle and id.
struct UnkSndResource_l102a40 {
    u64 handle;  // 0x0
    u32 id;      // 0x8
};

struct UnkSndSys_l102a40 {
    u8 pad_0x0[0x4007d0];
    UnkSndMap_l102a40<u32> sounds;  // 0x4007d0
    u8 pad_0x400818[0x400880 - 0x400818];
    UnkSndMap_l102a40<u64>* resources;  // 0x400880
};
static_assert(__builtin_offsetof(UnkSndSys_l102a40, resources) == 0x400880, "layout");

// One track the request asks for: the key of its resource and how it is played.
struct UnkTrackRequest_l102d50 {
    u64 resource;  // 0x0
    u32 field_0x8;
    s32 start;  // 0xc
    s32 end;    // 0x10
};

struct UnkTracksRequest_l102d50 {
    u32 id;        // 0x0
    u32 start_id;  // 0x4
    f32 start_a;   // 0x8
    f32 start_b;   // 0xc
    u32 start_c;   // 0x10
    u32 track_count;
    UnkTrackRequest_l102d50 tracks[8];  // 0x18
};

#pragma pack(push, 4)
struct UnkTrack_l102d50 {
    u32 id = 0;
    u32 field_0x4 = 0;
    u64 handle = 0;  // 0x8
    u32 start = 0;   // 0x10
    u32 end = 0;
    u32 field_0x18 = 0;
    u32 field_0x1c = 0;
};
#pragma pack(pop)

// A list of up to eight tracks with its count in front.
struct UnkTrackList_l102d50 {
    u32 count = 0;
    // Storage for the tracks; only the first `count` are constructed.
    u8 storage[8 * sizeof(UnkTrack_l102d50)];

    UnkTrack_l102d50* Data() { return reinterpret_cast<UnkTrack_l102d50*>(storage); }

    // Adds an empty track at the end.
    UnkTrack_l102d50& Add() {
        UnkTrack_l102d50* track = new (&Data()[count]) UnkTrack_l102d50();
        ++count;
        return *track;
    }
};

// The engine heap as the sounds use it: a sub-allocator, a hook after each allocation (which may replace
// the result) and one before each free.
struct UnkAtkHeapHooks_l102a40 {
    u64 field_0x0;
    base::UnkSubAllocator allocator;  // 0x8
    u8 heap[8];                       // 0x40
    void* last;                       // 0x48
    void (*on_alloc)(void* arg, UnkAtkHeapHooks_l102a40* heap);  // 0x50
    void* on_alloc_arg;                                          // 0x58
    void (*on_free)(void* arg, UnkAtkHeapHooks_l102a40* heap);   // 0x60
    void* on_free_arg;                                           // 0x68
};

static inline UnkAtkHeapHooks_l102a40* Heap() { return reinterpret_cast<UnkAtkHeapHooks_l102a40*>(&g_unk_7108b69038); }

// A command's payload for the second queue: an id and two words.
struct UnkSndIdPayload_l102a40 {
    u32 id;
    u32 a;
    u32 b;
};

static inline void Notify(UnkSndSys_l102a40* self, s32 command, u32 id, u32 a, u32 b) {
    nn::os::GetCurrentThread();
    UnkSndIdPayload_l102a40 payload = {id, a, b};
    CSoundSystemATK_PushCommandToSecondQueue(reinterpret_cast<UnkSoundSystemATK*>(self), command, &payload);
}

void fn_7100102d50(UnkSndSys_l102a40* self, const UnkTracksRequest_l102d50* request) {
    UnkSndMap_l102a40<u32>& sounds = self->sounds;
    UnkSndNode_l102a40<u32>* node = sounds.Find(request->id);
    if (!node) {
        sounds.Add(request->id);
        node = sounds.Find(request->id);
        if (!node)
            return;
    }
    if (node->value) {
        fn_71000f4414(node->value);
    } else {
        nn::os::GetCurrentThread();
        UnkAtkHeapHooks_l102a40* heap = Heap();
        heap->last = fn_71000813e4(&heap->allocator, 0x178, 8, 0xb);
        if (heap->on_alloc)
            heap->on_alloc(heap->on_alloc_arg, heap);
        void* sound = heap->last;
        fn_71000f43c0(sound);
        node->value = sound;
        if (!sound)
            return;
        Notify(self, 0, request->id, 1, 0);
    }

    u32 count = request->track_count;
    if (count == 0)
        return;
    UnkTrackList_l102d50 tracks;
    if (count > 8)
        return;
    s32 first_id = -1;
    while (tracks.count < count) {
        const UnkTrackRequest_l102d50& wanted = request->tracks[tracks.count];
        u64 key = wanted.resource;
        UnkSndResource_l102a40* resource = nullptr;
        if (self->resources->Contains(key))
            resource = static_cast<UnkSndResource_l102a40*>(self->resources->At(key));
        if (!resource) {
            Notify(self, 0, request->id, 1, 1);
            return;
        }
        UnkTrack_l102d50& track = tracks.Add();
        track.handle = key;
        track.id = resource->id;
        track.field_0x18 = wanted.field_0x8;
        track.start = wanted.start < 0 ? 0 : wanted.start;
        track.end = wanted.end < 0 ? 0 : wanted.end;
        if (first_id == -1)
            first_id = resource->id;
    }

    fn_71000f44cc(node->value, g_unk_7108b6b600, reinterpret_cast<UnkSoundCommand*>(&tracks));
    if (!fn_71000f4ebc(static_cast<UnkSoundStart*>(node->value), request->start_id, request->start_c,
                       request->start_a, request->start_b)) {
        void* sound = node->value;
        nn::os::GetCurrentThread();
        if (sound) {
            fn_71000f4414(sound);
            UnkAtkHeapHooks_l102a40* heap = Heap();
            if (heap->on_free)
                heap->on_free(heap->on_free_arg, heap);
            fn_7100081420(&heap->allocator, sound);
        }
        Notify(self, 0, request->id, 1, 1);
        return;
    }
    Notify(self, 3, request->id, first_id, 1);
}
