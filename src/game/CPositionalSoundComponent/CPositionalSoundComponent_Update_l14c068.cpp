// CPositionalSoundComponent unit (tools/tu_map.py unit 2711): its update. While the listener is within the
// component's range of the owner, a looping sound (bLoop) follows the owner (or a model joint) and is stopped when
// it drifts out; a sound that doesn't loop is launched again after each fLaunchEvery.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/UnkSound.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkXformNode.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkPositionalSound_ovb56;
struct UnkSoundObject_b50;
struct UnkSoundMgr;
const char* CPositionalSoundComponent_PickRandomSoundPath(UnkPositionalSound_ovb56* self);

struct UnkPositionalUpdate_l14c068;
struct UnkPositionalSoundComponent_l14c618;
base::snd::SoundHandle fn_710114c618(UnkPositionalSoundComponent_l14c618* self, const CFilePathStrId& path, bool first);

struct UnkSoundOwner_l14c068 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkSoundModelHost_l14c068 {
    u8 pad_0x0[0x228];
    void* model;  // 0x228
};

struct UnkSoundHolder_l14c068 {
    u8 pad_0x0[0x10];
    UnkSoundModelHost_l14c068* host;  // 0x10
};

struct UnkPositionalUpdate_l14c068 {
    u8 pad_0x0[0x30];
    UnkSoundOwner_l14c068* owner;  // 0x30
    u8 pad_0x38[0x8];
    u8 field_0x40[0x30];
    f32 near;      // 0x70
    f32 range;     // 0x74
    f32 delay;     // 0x78
    u8 pad_0x7c[8];
    f32 timer;     // 0x84
    base::snd::SoundHandle handles[2];  // 0x88
    bool bLoop;    // 0xa8
    u8 pad_0xa9[7];
    CStrId joint;  // 0xb0
    u8 pad_0xb8[4];
    f32 fade;      // 0xbc
    f32 scaleX;    // 0xc0
    f32 scaleY;    // 0xc4
    UnkSoundHolder_l14c068* holder;  // 0xc8
};
static_assert(__builtin_offsetof(UnkPositionalUpdate_l14c068, holder) == 0xc8, "");

static inline UnkSound* GetSound_l14c068(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->ref->serial == handle->serial && handle->serial != -1)
        return handle->ref->object;
    return nullptr;
}

// Stops the sound of a handle (fading by the component's time) and empties the handle.
inline void Stop_l14c068(UnkPositionalUpdate_l14c068* self, base::snd::SoundHandle* handle) {
    if (UnkSound* sound = GetSound_l14c068(handle)) {
        fn_7100105a80(sound, self->fade, 0.0f);
        *handle = g_unk_7108b6c460;
    }
}

// Whether a picked sound path isn't the empty one.
static inline bool IsPath(const CRntString* path) {
    const CFilePathStrId& none = GameManagerIdTable().field_0x5f8;
    ++none.data->reads;
    return CRntString_KeysDiffer(path, &none.data->String());
}

// A file-path id built from a string.
struct UnkPathId_l14c068 : base::global::FilePathStrIdBase {
    explicit UnkPathId_l14c068(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkPathId_l14c068() { reinterpret_cast<CFilePathStrId*>(this)->~CFilePathStrId(); }
};

// Starts the sound of a path; `first` tells the looping sound from the repeated one.
static inline void Start(UnkPositionalUpdate_l14c068* self, base::snd::SoundHandle* handle, const CRntString* path, bool first) {
    UnkPathId_l14c068 id(*path);
    *handle = fn_710114c618(reinterpret_cast<UnkPositionalSoundComponent_l14c618*>(self),
                            reinterpret_cast<const CFilePathStrId&>(id), first);
}

// Hands the sound of a handle the component's settings.
static inline void Follow(UnkPositionalUpdate_l14c068* self, const base::snd::SoundHandle* handle) {
    if (UnkSound* sound = GetSound_l14c068(handle))
        fn_7100106024(sound, self->field_0x40);
}

static inline const CRntString* PickPath(UnkPositionalUpdate_l14c068* self) {
    return reinterpret_cast<const CRntString*>(
        CPositionalSoundComponent_PickRandomSoundPath(reinterpret_cast<UnkPositionalSound_ovb56*>(self)));
}

// A position, by value.
struct UnkVec_l14c068 {
    f32 x, y, z;
};
static inline UnkVec_l14c068 Position(const UnkSoundOwner_l14c068* owner) { return {owner->x, owner->y, owner->z}; }
inline f32 DistanceSq_l14c068(const UnkVec_l14c068& a, const base::math::Vector3& b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return x * x + y * y + z * z;
}

// Whether the listener is within the component's range of the owner, and the square of how far away it is.
inline bool InRange_l14c068(UnkPositionalUpdate_l14c068* self, const base::math::Vector3& listener, f32* square) {
    UnkSoundOwner_l14c068* owner = self->owner;
    if (!owner)
        return false;
    f32 x = owner->x;
    if (fabsf(listener.x - x) > self->range * self->scaleX)
        return false;
    f32 y = owner->y;
    if (fabsf(listener.y - y) > self->range * self->scaleY)
        return false;
    *square = DistanceSq_l14c068(Position(owner), listener);
    return !(*square > self->range * self->range);
}

// Moves the looping sound.
inline void SetPosition_l14c068(UnkPositionalUpdate_l14c068* self, const base::math::Vector3& position) {
    if (UnkSound* playing = GetSound_l14c068(&self->handles[0]))
        fn_7100105ebc(reinterpret_cast<UnkLoopSound_l9459b8*>(playing),
                      reinterpret_cast<const base::math::CVector3D&>(position));
}
void fn_710114c068(UnkPositionalUpdate_l14c068* self, f32 dt) {
    if (!self->owner)
        return;
    base::math::Vector3 listener(0.0f, 0.0f, 0.0f);
    base::math::Vector3 aux(0.0f, 0.0f, 0.0f);
    fn_7100108084(g_unk_7101d4d820, reinterpret_cast<const base::math::CVector3D*>(&listener),
                  reinterpret_cast<const base::math::CVector3D*>(&aux), reinterpret_cast<const base::math::CVector3D*>(&aux));

    f32 square;
    if (InRange_l14c068(self, listener, &square)) {
        f32 distance = sqrtf(square);
        base::snd::SoundHandle* handle = &self->handles[0];
        bool loop = self->bLoop;
        UnkSound* sound = GetSound_l14c068(handle);
        if (loop) {
            if (sound) {
                if (self->joint.data == &g_string_pool->empty) {
                    base::math::Vector3 position(self->owner->x, self->owner->y, self->owner->z);
                    SetPosition_l14c068(self, position);
                } else if (self->holder && self->holder->host && self->holder->host->model) {
                    base::math::Vector3 position(0.0f, 0.0f, 0.0f);
                    u64 key = self->joint.data->Key();
                    fn_710117364c(self->holder->host->model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&position));
                    SetPosition_l14c068(self, position);
                }
                if (distance > self->range)
                    Stop_l14c068(self, handle);
            } else if (self->range < self->near) {
                self->timer -= self->delay;
                const CRntString* path = PickPath(self);
                if (IsPath(path)) {
                    Start(self, &self->handles[0], path, true);
                    Follow(self, &self->handles[0]);
                }
            } else if (distance < self->range) {
                const CRntString* path = PickPath(self);
                if (IsPath(path)) {
                    Start(self, &self->handles[0], path, true);
                    Follow(self, &self->handles[0]);
                }
            }
        } else {
            if (sound)
                Stop_l14c068(self, handle);
            if (self->delay > 0.0f) {
                self->timer += dt;
                if (self->timer >= self->delay) {
                    if (self->range < self->near) {
                        self->timer -= self->delay;
                        const CRntString* path = PickPath(self);
                        if (IsPath(path)) {
                            Start(self, &self->handles[1], path, false);
                            Follow(self, &self->handles[1]);
                        }
                    } else if (distance <= self->range) {
                        self->timer -= self->delay;
                        const CRntString* path = PickPath(self);
                        if (IsPath(path)) {
                            Start(self, &self->handles[1], path, false);
                            Follow(self, &self->handles[1]);
                        }
                    }
                }
            }
        }
    } else {
        Stop_l14c068(self, &self->handles[0]);
    }
}
