// sound::CMusicManager::CTunableMusicManager's unit: builds a request for each of a music definition's
// parts that plays on slot 0 or 1 and hands it to that slot, optionally stopping every slot first.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkTU2640.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CStrId;

struct UnkMusicSlots_b0019;
struct UnkIdObject_lfd9aa0;

// One part of a music definition (0x50 bytes).
struct UnkMusicPart_fd95c4 {
    u32 slot;  // the slot it plays on
    u8 pad_0x4[0x4];
    UnkPathVec_b0019 paths;  // 0x8
    f32 field_0x30;
    f32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    bool field_0x4c;
};
static_assert(sizeof(UnkMusicPart_fd95c4) == 0x50, "UnkMusicPart_fd95c4 layout");

// A music definition: its parts.
struct UnkMusicDef_fd95c4 {
    UnkMusicPart_fd95c4* parts;
    u32 count;
};

// The manager as this function reads it.
struct UnkTunableMusic_fd95c4 {
    u8 pad_0x0[0x250];
    u32 slot_count;  // 0x250
};

// A request's file list: grows by 10, freed with the request.
struct UnkRequestFiles_fd95c4 : UnkPathVec_b0019 {
    UnkRequestFiles_fd95c4() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~UnkRequestFiles_fd95c4() { Free(); }
};

// A music request (0x60 bytes).
struct UnkMusicRequest_fd95c4 {
    u32 channel = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0;
    f32 field_0x10 = 0;
    f32 field_0x14 = 1.0f;
    u32 field_0x18 = 0;
    u32 field_0x1c = 0;
    u32 field_0x20 = 0;
    u8 field_0x24 = 0;
    bool field_0x25 = false;
    bool field_0x26 = true;
    UnkRequestFiles_fd95c4 files;  // 0x28
    u64 field_0x50 = 0;
    CStrId name{"", true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_fd95c4) == 0x60, "UnkMusicRequest_fd95c4 layout");

void fn_7100fd5d7c(UnkMusicSlots_b0019* self, u32 index, const u64* id);
void fn_7100fd54c4(UnkMusicSlots_b0019* self, u32 index, const UnkMusicRequest_fd95c4* request, const u32* flags);

// Assigns a file path id (CStrId's assignment, on the file-path pool).
inline void AssignPath_fd95c4(UnkPooledId<&g_file_path_pool>& dst, const UnkPooledId<&g_file_path_pool>& src) {
    using base::global::StringPoolEntry;
    using base::global::StringPool;
    if (dst.data != src.data) {
        StringPoolEntry* d = src.data;
        StringPool* pool = g_file_path_pool;
        if (d != &pool->empty)
            ++d->ref_count;
        if (dst.data != &pool->empty) {
            --dst.data->ref_count;
            if (dst.data->ref_count == 0)
                StringPool_Release(pool, dst.data);
        }
        dst.data = d;
    }
}

// Appends a default record and returns it.
static inline UnkPathRecord_b0019& AddPath_fd95c4(UnkPathVec_b0019& v) {
    u32 n = v.count + 1;
    fn_7100456980(&v, n);
    for (u32 i = v.count; i < n; ++i)
        fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&v.data[i]));
    v.count = n;
    UnkPathRecord_b0019* end = &v.data[n];
    return n ? end[-1] : *end;
}

bool fn_7100fd95c4(UnkTunableMusic_fd95c4* self, UnkMusicDef_fd95c4* def, u32 channel, const u32* flags,
                   u32 field_0x4, u32 field_0x20, u64 field_0x50, f32 field_0xc, f32 field_0x10) {
    if (*flags & 4) {
        for (u32 i = 0; i < self->slot_count; ++i)
            fn_7100fd8720(reinterpret_cast<UnkMusicSlotOwner_fd8720*>(self), i);
    }

    bool played = false;
    for (u64 i = 0; i < def->count; ++i) {
        const UnkMusicPart_fd95c4& part = def->parts[i];
        if (part.slot > 1)
            continue;

        UnkMusicRequest_fd95c4 request;
        request.name = *fn_7100fed648(reinterpret_cast<UnkIdObject_lfd9aa0*>(def));
        u32 mode = field_0x4;
        if (mode == 0)
            mode = part.field_0x48;
        request.field_0x4 = mode;
        request.field_0x10 = !(field_0x10 < 0.0f) ? field_0x10 : part.field_0x30;
        request.field_0xc = !(field_0xc < 0.0f) ? field_0xc : part.field_0x34;
        request.field_0x8 = part.field_0x38;
        request.field_0x14 = part.field_0x3c;
        request.field_0x18 = part.field_0x40;
        request.channel = channel;
        request.field_0x25 = part.field_0x4c;
        request.field_0x20 = field_0x20;
        request.field_0x50 = field_0x50;
        for (u64 j = 0; j < part.paths.count; ++j) {
            const UnkPathRecord_b0019* paths = part.paths.data;
            UnkPathRecord_b0019& path = AddPath_fd95c4(request.files);
            AssignPath_fd95c4(path.id, paths[j].id);
            path.field_0x8.z = paths[j].field_0x8.z;
            path.field_0x8.x = paths[j].field_0x8.x;
            path.field_0x8.y = paths[j].field_0x8.y;
        }
        auto* slots = reinterpret_cast<UnkMusicSlots_b0019*>(self);
        fn_7100fd5d7c(slots, part.slot, reinterpret_cast<const u64*>(&request.name));
        u32 play_flags = *flags;
        fn_7100fd54c4(slots, part.slot, &request, &play_flags);
        played = true;
    }
    return played;
}
