// Unit 181 (no reliable name): a sampler description's descriptor id. Descriptions are cached by a
// 64-bit key packed from their modes; a new one builds its NVN sampler and registers it in the
// sampler pool under the next free id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPairArrays.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A sampler description (0x68 bytes), also the cached value.
struct UnkSamplerDesc {
    u64 field_0x0;
    u32 field_0x8;
    s32 min_filter;    // 0xc
    s32 mag_filter;    // 0x10
    s32 wrap_s;        // 0x14
    s32 wrap_t;        // 0x18
    s32 wrap_r;        // 0x1c
    s32 compare;       // 0x20
    u32 border;        // 0x24
    f32 lod_bias;      // 0x28
    f32 lod_min;       // 0x2c
    f32 lod_max;       // 0x30
    f32 anisotropy;    // 0x34
    s32 nvn_wrap[3];   // 0x38
    f32 border_color[4];  // 0x44
    u32 id;            // 0x54
    u64 key;           // 0x58
    bool registered;   // 0x60
    u8 pad_0x61[0x7];
};
static_assert(sizeof(UnkSamplerDesc) == 0x68, "UnkSamplerDesc layout");

// The cache: values and keys in two arrays that share a count, a capacity and a growth step.
struct UnkSamplerCache {
    UnkSamplerDesc* values;
    u64* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    // The description cached under `key`, or the end of the array.
    UnkSamplerDesc* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }

    // Grows both arrays (the old contents are copied bitwise).
    void Grow(u32 new_capacity) {
        UnkSamplerDesc* new_values = static_cast<UnkSamplerDesc*>(
            allocator->Allocate((u64)new_capacity * sizeof(UnkSamplerDesc), 8, flags));
        u64* new_keys = static_cast<u64*>(allocator->Allocate((u64)new_capacity * sizeof(u64), 8, flags));
        if (UnkSamplerDesc* old = values) {
            UnkSamplerDesc* to = new_values;
            const UnkSamplerDesc* from = old;
            const u32 n = count;
            for (u32 i = 0; i < n; ++i, ++to, ++from)
                *to = *from;
            allocator->Free(old);
        }
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count * sizeof(u64));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = new_capacity;
    }

    void Add(const u64& key, const UnkSamplerDesc& value) {
        if (count == capacity) {
            const u32 new_capacity = count + step;
            if (count < new_capacity)
                Grow(new_capacity);
        }
        new (&keys[count]) u64(key);
        UnkSamplerDesc* all = values;
        const u32 n = count;
        all[n] = value;
        count = n + 1;
    }
};

extern base::UnkPairArrays g_unk_716e2a9708;  // the cache; its first array holds the descriptions
extern s32 g_unk_716e2a76e0;   // the next sampler id
extern u32 g_unk_716e2a76dc;   // the highest sampler id given out
extern u8 g_unk_716e2a76b8[];  // the sampler pool

void* fn_7100153de0();

// NVN entry points.
extern void (*g_unk_716e29b388)(void* builder);
extern void (*g_unk_716e29b390)(void* builder, s32 min, s32 mag);
extern void (*g_unk_716e29b398)(void* builder, s32 s, s32 t, s32 r);
extern void (*g_unk_716e29b3a0)(void* builder, f32 min, f32 max);
extern void (*g_unk_716e29b3a8)(void* builder, f32 bias);
extern void (*g_unk_716e29b3b8)(void* builder, const f32* color);
extern void (*g_unk_716e29b3d0)(void* builder, f32 anisotropy);
extern void (*g_unk_716e29b3d8)(void* builder, s32 reduction);
extern void (*g_unk_716e29b3b0)(void* builder, s32 mode, s32 func);
extern void (*g_unk_716e29b448)(void* sampler, void* builder);
extern void (*g_unk_716e29b008)(void* pool, u32 id, void* sampler);
extern void (*g_unk_716e29b450)(void* sampler);

// A level's biased whole part, in five bits.
static inline u64 LevelBits(f32 level) {
    return static_cast<u64>(level + 15.0f) & 31;
}

// A description's key: its levels and its modes, packed.
static inline u64 SamplerKey(const UnkSamplerDesc* d) {
    const u64 levels = LevelBits(d->lod_bias) << 45 | LevelBits(d->lod_min) << 50 | LevelBits(d->lod_max) << 55 |
                       static_cast<u64>(d->anisotropy) << 60;
    const u64 modes = (u64)(d->min_filter & 7) | (u64)(d->mag_filter & 1) << 3 | (u64)(d->wrap_s & 3) << 4 |
                      (u64)(d->wrap_t & 3) << 6 | (u64)(d->wrap_r & 3) << 8 | (u64)(d->compare & 7) << 10 |
                      (u64)d->border << 13;
    return levels | modes;
}

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// Turns the depth compare on with the function `compare` stands for; 1 leaves it off.
static inline void SetCompare(void* builder, s32 compare) {
    s32 func = 8;
    switch (compare) {
    case 1:
        return;
    case 2:
        func = 3;
        break;
    case 3:
        func = 6;
        break;
    case 4:
        func = 2;
        break;
    case 5:
        func = 4;
        break;
    case 6:
        func = 5;
        break;
    case 7:
        func = 7;
        break;
    }
    CallNvn(g_unk_716e29b3b0, builder, 1, func);
}

u32 fn_710015e9fc(UnkSamplerDesc* desc) {
    desc->registered = false;
    desc->key = SamplerKey(desc);

    UnkSamplerCache& cache = reinterpret_cast<UnkSamplerCache&>(g_unk_716e2a9708);
    UnkSamplerDesc* found = cache.Find(desc->key);
    if (found != &cache.values[cache.count])
        return found->id;

    void* builder = fn_7100153de0();
    CallNvn(g_unk_716e29b388, builder);
    CallNvn(g_unk_716e29b390, builder, desc->min_filter, desc->mag_filter);
    CallNvn(g_unk_716e29b398, builder, desc->nvn_wrap[0], desc->nvn_wrap[1], desc->nvn_wrap[2]);
    CallNvn(g_unk_716e29b3a0, builder, desc->lod_min, desc->lod_max);
    CallNvn(g_unk_716e29b3a8, builder, desc->lod_bias);
    CallNvn(g_unk_716e29b3b8, builder, static_cast<const f32*>(desc->border_color));
    CallNvn(g_unk_716e29b3d0, builder, desc->anisotropy);
    CallNvn(g_unk_716e29b3d8, builder, 0);
    SetCompare(builder, desc->compare);

    u8 sampler[0x60];
    CallNvn(g_unk_716e29b448, static_cast<void*>(sampler), builder);
    u32 id = g_unk_716e2a76e0;
    desc->id = id;
    CallNvn(g_unk_716e29b008, g_unk_716e2a76b8, id, sampler);
    CallNvn(g_unk_716e29b450, sampler);

    cache.Add(desc->key, *desc);
    g_unk_716e2a76e0++;
    if (g_unk_716e2a76dc < desc->id)
        g_unk_716e2a76dc = desc->id;
    return desc->id;
}
