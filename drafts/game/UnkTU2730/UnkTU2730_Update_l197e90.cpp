// Unit 2730 (tools/tu_map.py): the cutscene manager's step: copies the current camera's position, direction
// and field of view, steps the player at +0x58, then runs the tracked targets twice. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCutsceneManager_l19818c;
struct UnkEventSource_b0188;
struct UnkEntityUpd_b0220;
void fn_710119818c(UnkCutsceneManager_l19818c* self);
void fn_7101198348(UnkEventSource_b0188* self);
void fn_7100d7b068(f32 dt, UnkEntityUpd_b0220* self, bool flag);
void fn_7100d7b1c0(void* entity, u32 index, f32 dt);

struct UnkCameraDef_l197e90 {
    u8 pad_0x0[0x80];
    f32 fov;  // 0x80
    u8 pad_0x84[0x30];
    base::math::Vector3 dir;  // 0xb4
};

struct UnkCamera_l197e90 {
    u8 pad_0x0[0x20];
    UnkXformNode node;  // 0x20
    u8 pad_node[0x130 - 0x20 - sizeof(UnkXformNode)];
    UnkCameraDef_l197e90* def;  // 0x130
};

struct UnkCameraHolder_l197e90 {
    u8 pad_0x0[0x40];
    UnkCamera_l197e90* camera;  // 0x40
};

struct UnkPlayer_l197e90 {
    u8 pad_0x0[0x68];
    s32 frames;  // 0x68
    u8 pad_0x6c[0xac];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0x394];
    u32 state;  // 0x4b0
    u8 pad_0x4b4[0x8];
    f32 offset;  // 0x4bc

    // The time of the frame nearest to the current one.
    f32 SnappedTime() const {
        const s32 frame = (frame_time + offset) * frames + 0.5f;
        return frame_time * static_cast<u32>(frame) - offset;
    }
};

void fn_710106b490(UnkPlayer_l197e90* player, f32 time);

struct UnkTargetNode_l197e90 {
    WeakHandle* handle;
    UnkTargetNode_l197e90* next;

    ~UnkTargetNode_l197e90() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

struct UnkTargetIter_l197e90 {
    UnkTargetNode_l197e90* node;

    UnkTargetNode_l197e90* operator->() const { return node; }
    UnkTargetIter_l197e90& operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const UnkTargetIter_l197e90& other) const { return node != other.node; }
};

struct UnkTargetList_l197e90 {
    void* vtable;
    u32 count;  // 0x8
    UnkTargetNode_l197e90* head;
    UnkTargetNode_l197e90* tail;
    base::IAllocator* allocator;
    u64 field_0x28;

    UnkTargetIter_l197e90 begin() { return UnkTargetIter_l197e90{head}; }
    UnkTargetIter_l197e90 end() { return UnkTargetIter_l197e90{nullptr}; }

    // Unlinks the node at `at`, destroys and frees it, and returns the one after it (the end when it is not in
    // the list).
    UnkTargetIter_l197e90 Erase(UnkTargetIter_l197e90 at) {
        UnkTargetNode_l197e90* last = nullptr;
        UnkTargetNode_l197e90* it = head;
        while (it) {
            UnkTargetNode_l197e90* prev = last;
            last = it;
            it = it->next;
            if (last == at.node) {
                if (prev) {
                    prev->next = it;
                    if (tail == at.node)
                        tail = prev;
                } else {
                    head = it;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                at->~UnkTargetNode_l197e90();
                allocator->Free(at.node);
                break;
            }
        }
        return UnkTargetIter_l197e90{it};
    }
};

struct UnkCutscene_l197e90 {
    u8 pad_0x0[0x58];
    UnkPlayer_l197e90* player;  // 0x58
    UnkTargetList_l197e90 targets;  // 0x60
    u8 pad_0x90[0x30];
    base::math::Vector3 cam_pos;  // 0xc0
    base::math::Vector3 cam_dir;  // 0xcc
    f32 cam_fov;                  // 0xd8
    u8 pad_0xdc[0xa35];
    bool snap_to_frames;  // 0xb11
};
static_assert(__builtin_offsetof(UnkCutscene_l197e90, snap_to_frames) == 0xb11, "layout");

void fn_7101197e90(UnkCutscene_l197e90* self, f32 time) {
    UnkCamera_l197e90* camera =
        static_cast<UnkCameraHolder_l197e90*>(fn_7100defcec(g_unk_7101d47310))->camera;
    self->cam_pos = fn_7100206154(&camera->node);
    self->cam_dir = camera->def->dir;
    self->cam_fov = camera->def->fov;

    const bool snap = self->snap_to_frames;
    UnkPlayer_l197e90* stepped = self->player;
    if (snap)
        time = stepped->SnappedTime();
    fn_710106b490(stepped, time);

    UnkPlayer_l197e90* player = self->player;
    if (!player)
        return;
    u32 state = player->state;
    if (state != 2 && state != 3 && state != 6)
        return;

    fn_710119818c(reinterpret_cast<UnkCutsceneManager_l19818c*>(self));
    UnkTargetIter_l197e90 it1 = self->targets.begin();
    while (it1 != self->targets.end()) {
        if (!it1->handle || !it1->handle->target) {
            it1 = self->targets.Erase(it1);
            continue;
        }
        fn_7100d7b068(time, reinterpret_cast<UnkEntityUpd_b0220*>(it1->handle->target), true);
        ++it1;
    }
    UnkTargetIter_l197e90 it2 = self->targets.begin();
    while (it2 != self->targets.end()) {
        if (!it2->handle || !it2->handle->target) {
            it2 = self->targets.Erase(it2);
            continue;
        }
        fn_7100d7b1c0(it2->handle->target, 1, time);
        ++it2;
    }
    fn_7101198348(reinterpret_cast<UnkEventSource_b0188*>(self));
}
