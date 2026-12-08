// CModelUpdaterComponent unit: advances the timed node fades, moving each named node toward its
// target position by a fade weight and dropping the nodes whose time has run out.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU253.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkBoneOwner;
bool fn_71001c1514(UnkBoneOwner* self, const u64* id, const base::math::Matrix44* m);

struct UnkFadeNode {
    f32 target[3];              // 0x0
    f32 fade_in;                // 0xc
    f32 hold;                   // 0x10
    f32 fade_out;               // 0x14
    base::global::CStrId name;  // 0x18
    f32 time;                   // 0x20
    UnkFadeNode* next;          // 0x28
};

struct UnkFadeNodeAllocator {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void Free(void* p);  // 0x48
};

struct UnkModelOwner {
    u8 pad_0x0[0x138];
    char* bones_0x138;
};

struct UnkModelUpdater_1732a8 {
    u8 pad_0x0[0x50];
    UnkModelOwner* owner_0x50;
    u8 pad_0x58[0xd0];
    s32 count_0x128;
    UnkFadeNode* head_0x130;
    UnkFadeNode* tail_0x138;
    UnkFadeNodeAllocator* allocator_0x140;
};

void fn_71011732a8(UnkModelUpdater_1732a8* self, f32 dt) {
    UnkFadeNode* node = self->head_0x130;
    while (node) {
        f32 fade_in = node->fade_in;
        f32 hold = node->hold;
        f32 old_time = node->time;
        f32 fade_out = node->fade_out;
        f32 time = old_time + dt;
        f32 fade_end = fade_in + hold;
        node->time = time;
        if (time > fade_end + fade_out) {
            UnkFadeNode* prev;
            UnkFadeNode* cur = nullptr;
            UnkFadeNode* next = self->head_0x130;
            do {
                if (!next)
                    return;
                prev = cur;
                cur = next;
                next = cur->next;
            } while (cur != node);
            if (!prev) {
                self->head_0x130 = next;
            } else {
                prev->next = next;
                if (self->tail_0x138 == node)
                    self->tail_0x138 = prev;
            }
            if (--self->count_0x128 == 0) {
                self->head_0x130 = nullptr;
                self->tail_0x138 = nullptr;
            }
            node->name.~CStrId();
            self->allocator_0x140->Free(node);
            node = next;
            continue;
        }

        f32 weight;
        if (time > fade_end) {
            weight = 1.0f;
            if (old_time > fade_in)
                weight = 1.0f - (time - fade_in - hold) / fade_out;
        } else {
            weight = 1.0f;
            if (!(time > fade_in))
                weight = time / fade_in;
        }

        base::math::Matrix44 bone;
        for (s32 i = 0; i < 16; i++)
            bone.m[i] = 0.0f;
        bone.m[15] = 1.0f;
        bone.m[10] = 1.0f;
        bone.m[5] = 1.0f;
        bone.m[0] = 1.0f;

        u64 bone_id = node->name.data->string.key;
        f32 x, y, z;
        if (self->owner_0x50) {
            fn_71001c1694(self->owner_0x50->bones_0x138, &bone_id, bone.m);
            x = bone.m[3];
            y = bone.m[7];
            z = bone.m[11];
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        base::math::Vector3 pos(x, y, z);
        pos = base::math::Vector3(weight * (node->target[0] - x) + x, y + weight * (node->target[1] - y),
                                  z + weight * (node->target[2] - z));

        base::math::Vector3 angle = fn_7100076acc(reinterpret_cast<const Transform*>(&bone));
        base::math::Matrix44 m = fn_71000791a8(pos, angle, base::math::Vector3(1.0f, 1.0f, 1.0f));
        u64 id = node->name.data->string.key;
        if (self->owner_0x50)
            fn_71001c1514(reinterpret_cast<UnkBoneOwner*>(self->owner_0x50->bones_0x138), &id, &m);
        node = node->next;
    }
}
