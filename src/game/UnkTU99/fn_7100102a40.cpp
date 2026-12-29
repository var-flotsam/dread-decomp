// Unit 99 of tools/tu_map.py (base::snd::CSoundSystemATK's range): fn_7100102a40 starts the sound of an
// id: it adds the id to the sound map at +0x4007d0 when missing, makes the id's sound from the engine heap
// (or resets the one it has), prepares it from the resource the request names and starts it, telling the
// sound thread what happened.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkAtkHeapHooks_l102a40.h"
#include "game/UnkSndIdPayload_l102a40.h"
#include "game/UnkSndMap_l102a40.h"
#include "game/UnkSndNode_l102a40.h"
#include "game/UnkSndResource_l102a40.h"
#include "game/UnkSndSys_l102a40.h"
#include "game/UnkTU58.h"
#include "game/UnkTU99.h"

using base::snd::UnkSoundSystemATK;

struct UnkSoundStart;
void fn_71000f43c0(void* sound);
void fn_71000f4488(void* self, void* target, u32 id, u64 a, u32 b, u32 c, u32 d);

struct UnkSndStartRequest_l102a40 {
    u32 id;  // 0x0
    u32 pad_0x4;
    u64 resource;  // 0x8
    u32 start_id;  // 0x10
    u32 pad_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 start_c;  // 0x24
    u32 pad_0x28;
    f32 start_b;  // 0x2c
    f32 start_a;  // 0x30
};

static inline UnkAtkHeapHooks_l102a40* Heap() { return reinterpret_cast<UnkAtkHeapHooks_l102a40*>(&g_unk_7108b69038); }

static inline void Notify(UnkSndSys_l102a40* self, s32 command, u32 id, u32 a, u32 b) {
    nn::os::GetCurrentThread();
    UnkSndIdPayload_l102a40 payload = {id, a, b};
    CSoundSystemATK_PushCommandToSecondQueue(reinterpret_cast<UnkSoundSystemATK*>(self), command, &payload);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100102a40(UnkSndSys_l102a40* self, const UnkSndStartRequest_l102a40* request) {
    UnkSndMap_l102a40<u32>& sounds = self->sounds;
    UnkSndNode_l102a40<u32>* node = sounds.Find(request->id);
    if (!node) {
        sounds.Add(request->id);
        node = sounds.Find(request->id);
        if (!node)
            return;
    }
    UnkSndMap_l102a40<u64>& resources = *self->resources;
    u64 key = request->resource;
    UnkSndResource_l102a40* resource = nullptr;
    if (resources.Contains(key))
        resource = static_cast<UnkSndResource_l102a40*>(resources.At(key));
    if (!resource) {
        Notify(self, 0, request->id, 1, 1);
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
    fn_71000f4488(node->value, g_unk_7108b6b600, resource->id, resource->handle, request->field_0x1c,
                  request->field_0x20, request->field_0x18);
    if (fn_71000f4ebc(static_cast<UnkSoundStart*>(node->value), request->start_id, request->start_c,
                      request->start_a, request->start_b)) {
        Notify(self, 3, request->id, resource->id, 1);
        return;
    }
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
}
