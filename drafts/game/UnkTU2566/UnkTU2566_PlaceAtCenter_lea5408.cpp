// CMinimapManager::CTunableMinimapManager unit (tools/tu_map.py unit 2566): takes the centre of the map's
// rectangle, or of the rectangle of the id's record part at `index` when the record table holds one, and
// passes it, raised by 100, to fn_7100ea5584. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;

struct UnkPoint_lea5408 {
    f32 x;
    f32 y;
};

struct UnkRect_lea5408 {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    UnkPoint_lea5408 Center() const {
        UnkPoint_lea5408 center;
        center.x = (left + right) * 0.5f;
        center.y = (top + bottom) * 0.5f;
        return center;
    }
};

struct UnkKeyHolder_lea5408 {
    u8 pad_0x0[0x30];
    u32 id_lo;
    u32 id_hi;
};

struct UnkRecordPart_lea5408 {
    u8 pad_0x0[0x10];
    UnkRect_lea5408 rect;  // 0x10
    u8 pad_0x20[0x558];
};

struct UnkRecordNode_lea5408 {
    void* key;
    u32 count;
    UnkRecordPart_lea5408 parts[4];  // 0xc
    u8 pad_0x15ec[0xc];
    UnkRecordNode_lea5408* next;  // 0x15f8
};

struct UnkMinimapManager_lea5408 {
    u8 pad_0x0[0xd63d30];
    UnkRect_lea5408 rect;  // 0xd63d30
    u8 pad_0xd63d40[0xd64210 - 0xd63d40];
    u8 buckets[8];     // 0xd64210
    u32 bucket_count;  // 0xd64218
    u32 modulus;       // 0xd6421c
};
static_assert(__builtin_offsetof(UnkMinimapManager_lea5408, buckets) == 0xd64210, "buckets");
static_assert(__builtin_offsetof(UnkRecordNode_lea5408, next) == 0x15f8, "next");

void fn_7100ea5584(UnkMinimapManager_lea5408* self, u32 mode, const UnkPoint_lea5408* at, const CStrId* id,
                   u32 index);

void fn_7100ea5408(UnkMinimapManager_lea5408* self, u32 mode, const CStrId* id, u32 index) {
    UnkPoint_lea5408 at = self->rect.Center();
    if (id->data != &g_string_pool->empty && self->bucket_count) {
        auto* key = reinterpret_cast<UnkKeyHolder_lea5408*>(id->data);
        u32 bucket = (key->id_lo ^ key->id_hi) % self->modulus;
        if (bucket < self->bucket_count) {
            UnkRecordNode_lea5408* node = *reinterpret_cast<UnkRecordNode_lea5408**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(self->buckets), bucket));
            for (; node; node = node->next) {
                if (node->key != id->data)
                    continue;
                if (index + 1 > node->count) {
                    u32 missing = index + 1 - node->count;
                    UnkRecordPart_lea5408* part = &node->parts[node->count];
                    do {
                        fn_7100eb7680(part);
                        --missing;
                        ++part;
                    } while (missing != 0);
                    node->count = index + 1;
                }
                at = node->parts[index].rect.Center();
                break;
            }
        }
    }
    at.y -= 100.0f;
    fn_7100ea5584(self, mode, &at, id, index);
}
