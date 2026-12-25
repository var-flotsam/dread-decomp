// sound::CMusicManager::CTunableMusicManager's unit: submits a music request to a slot, either replacing the slot's
// current request or stacking it, and stops the slot's other nodes as the mask says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkEntryArray_b0019.h"
#include "game/UnkMask.h"
#include "game/UnkMusicRequest_b0019.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

struct UnkMgr_0xf18;
struct UnkRequest_7100fd16ec;
struct UnkMusicSlots_b0019;
struct UnkMusicMgr_lfd5ecc;

void fn_7100fd4544(UnkMgr_0xf18*, u32, UnkRequest_7100fd16ec*, __attribute__((noescape)) const UnkMask* kind);
void fn_7100fd5a90(UnkMusicSlots_b0019* self, u32 index, UnkMask mask);
void fn_7100fd5c10(UnkMusicSlots_b0019* self, u32 index, UnkMusicRequest_b0019* request, void* unused, bool replace);
void fn_7100fd613c(UnkMusicSlots_b0019* self, u32 index, bool immediate);
void fn_7100fd5ecc(UnkMusicMgr_lfd5ecc* self, u32 index, bool hold, f32 time);
UnkPathVec_b0019* fn_7100fdd4fc(UnkPathVec_b0019* self, const UnkPathVec_b0019* other);

struct UnkSlotArray_b0019 {
    UnkMusicSlot_0x38* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    inline UnkMusicSlot_0x38& operator[](u32 index) {
        if (autoGrow && count <= index) {
            u32 n = capacity;
            if (capacity <= index && step != 0)
                n = (index / step + 1) * step;
            auto* v = reinterpret_cast<base::global::CRntVector<UnkMusicSlot_0x38>*>(this);
            fn_7100fde040(v, n);
            fn_7100fde040(v, index + 1);
            for (u32 i = count; i < index + 1; ++i)
                new (&data[i]) UnkMusicSlot_0x38();
            count = index + 1;
        }
        return data[index];
    }
};

// A reference to a pooled string that is counted when assigned.
struct UnkNameRef_fd54c4 {
    base::global::StringPoolEntry* data;

    bool IsEmpty() const { return data == &g_string_pool->empty; }

    UnkNameRef_fd54c4& operator=(const UnkNameRef_fd54c4& other) {
        if (data != other.data) {
            base::global::StringPool* pool = g_string_pool;
            base::global::StringPoolEntry* empty = &pool->empty;
            if (other.data != empty)
                ++other.data->ref_count;
            if (data != empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = other.data;
        }
        return *this;
    }
};

// The first 0x27 bytes of a request (a base class, so a copy leaves the tail padding alone).
struct UnkReqHeader_fd54c4 {
    s32 kind;  // 0x0
    u8 pad_0x4[0xc];
    f32 time;  // 0x10
    u8 pad_0x14[0x14];
};

struct UnkMusicReq_fd54c4 : UnkReqHeader_fd54c4 {
    UnkPathVec_b0019 paths;  // 0x28
    u64 field_0x50;
    UnkNameRef_fd54c4 name;  // 0x58
};
static_assert(sizeof(UnkMusicReq_fd54c4) == 0x60, "UnkMusicReq_fd54c4 layout");

struct UnkMusicMgr_fd54c4 {
    u8 pad_0x0[0xb8];
    UnkEntryArray_b0019 entries;  // 0xb8
    u8 pad_0xd0[0x10];
    UnkSlotArray_b0019 slots;  // 0xe0
    u8 pad_0xf8[0xf10 - 0xf8 - 8];
    bool field_0xf08;
};

void fn_7100fd54c4(UnkMusicMgr_fd54c4* self, u32 index, UnkMusicReq_fd54c4* req, const UnkMask* mask) {
    if (req->paths.count == 0)
        return;
    UnkMusicReq_fd54c4* current = reinterpret_cast<UnkMusicReq_fd54c4*>(&self->entries[index]);
    UnkMusicSlots_b0019* slots = reinterpret_cast<UnkMusicSlots_b0019*>(self);
    UnkMusicRequest_b0019* req_in = reinterpret_cast<UnkMusicRequest_b0019*>(req);
    bool named = !current->name.IsEmpty();
    if (named && current->paths.count != 0) {
        UnkPathRecord_b0019* old_path = current->paths.data;
        if (old_path->id.data == PathAt(req->paths, 0).id.data || current->name.data == req->name.data) {
            if (current->kind > req->kind) {
                goto stack_request;
            }
            UnkMusicReq_fd54c4* target = reinterpret_cast<UnkMusicReq_fd54c4*>(&self->entries[index]);
            static_cast<UnkReqHeader_fd54c4&>(*target) = *req;
            fn_7100fdd4fc(&target->paths, &req->paths);
            target->field_0x50 = req->field_0x50;
            target->name = req->name;
            if (current->kind < req->kind)
                fn_7100fd5a90(slots, index, UnkMask(1u << req->kind));
            fn_7100fd4544(reinterpret_cast<UnkMgr_0xf18*>(self), index, reinterpret_cast<UnkRequest_7100fd16ec*>(req), mask);
            return;
        }
    }
    if (self->field_0xf08 && !(mask->bits & 2) && req->kind != 8) {
        goto stack_request;
    }
    if (named) {
        if (!(mask->bits & 2) && req->kind < current->kind) {
            goto stack_request;
        }
        if ((!(mask->bits & 0x20) && req->kind < current->kind) || (mask->bits & 0x14))
            fn_7100fd5d7c(slots, index, reinterpret_cast<const u64*>(&current->name));
        else
            fn_7100fd5c10(slots, index, reinterpret_cast<UnkMusicRequest_b0019*>(current), nullptr, false);
        fn_7100fd5ecc(reinterpret_cast<UnkMusicMgr_lfd5ecc*>(self), index, (mask->bits & 0x34) == 0x20, req->time);
    }
    if (self->slots[index].count != 0) {
        UnkMusicReq_fd54c4* last = static_cast<UnkMusicReq_fd54c4*>(self->slots[index].tail);
        if (last->name.data == req->name.data) {
            fn_7100fd613c(slots, index, true);
            return;
        }
    }
    fn_7100fd4544(reinterpret_cast<UnkMgr_0xf18*>(self), index, reinterpret_cast<UnkRequest_7100fd16ec*>(req), mask);
    return;

stack_request:  // shared by the three cases that stack the request over the slot's current one
    fn_7100fd5c10(slots, index, req_in, nullptr, true);
}
