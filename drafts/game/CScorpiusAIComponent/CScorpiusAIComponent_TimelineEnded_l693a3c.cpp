// CScorpiusAIComponent unit: a cutscene timeline has changed state. When the first linked cutscene ends the stage
// is entered; when the second does the stage is left, two model parts are swapped, the two husks become breakable
// and the owner and Samus go to their landmarks. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/CMagnetSurfaceHuskComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU0.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkScorpiusAnimation_l693a3c;

struct UnkScorpiusModelData_l693a3c {
    u8 pad_0x0[0x78];
    void* parts;  // 0x78
};

struct UnkScorpiusModel_l693a3c {
    u8 pad_0x0[0x138];
    UnkScorpiusModelData_l693a3c* data;  // 0x138
};

struct UnkScorpiusModelComponent_l693a3c {
    u8 pad_0x0[0x50];
    UnkScorpiusModel_l693a3c* model;  // 0x50
};

struct UnkScorpiusActor_l693a3c {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkScorpiusAnimation_l693a3c* animation;    // 0x220
    UnkScorpiusModelComponent_l693a3c* models;  // 0x228
    u8 pad_0x230[0x68];
    void* field_0x298;

    void vf_0xd0(const Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkScorpiusActor_l693a3c*, const Vector3&, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void vf_0xd8(const Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkScorpiusActor_l693a3c*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkScorpiusActor_l693a3c, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkScorpiusActor_l693a3c, field_0x298) == 0x298, "layout");

struct UnkScorpiusAI_l693a3c {
    u8 pad_0x0[0x30];
    UnkScorpiusActor_l693a3c* owner;  // 0x30
    u8 pad_0x38[0x30];
    Vector3* points;  // 0x68
    u32 point_count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x14c2c - 0x95];
    f32 blend;  // 0x14c2c
    u8 pad_0x14c30[0x14cd0 - 0x14c30];
    bool field_0x14cd0;
    u8 pad_0x14cd1[3];
    u32 field_0x14cd4;
    u8 pad_0x14cd8[0x18];
    f32 range[2];  // 0x14cf0
    u8 pad_0x14cf8[0x14d04 - 0x14cf8];
    f32 field_0x14d04;
    u8 pad_0x14d08[0x14d90 - 0x14d08];
    UnkResolvedLink<void> enter_cutscene;  // 0x14d90
    UnkResolvedLink<void> leave_cutscene;  // 0x14dd0
    u8 pad_0x14e10[0x14eb0 - 0x14e10];
    u8 callback[0x10];  // 0x14eb0

    u32 SegmentCount() const { return point_count - ((closed == 0) & (point_count != 0)); }
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l693a3c, range) == 0x14cf0, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l693a3c, enter_cutscene) == 0x14d90, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l693a3c, leave_cutscene) == 0x14dd0, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAI_l693a3c, callback) == 0x14eb0, "layout");

// The component a cutscene link leads to.
struct UnkScorpiusCutscene_l693a3c {
    u8 pad_0x0[0x148];
    CStrId name;  // 0x148

    CStrId Name() const { return name; }
};

struct UnkScorpiusTimelineEvent_l693a3c {
    u8 pad_0x0[0x18];
    CStrId timeline;  // 0x18
};

struct UnkScorpiusTunables_l693a3c {
    u8 pad_0x0[0x4c];
    f32 field_0x4c;
    f32 field_0x50;
};

// The kind-5 parameter block (game_s2/UnkParams.h) with the direction it carries.
struct UnkDirectionParams_l693a3c {
    void** vtable;
    f32 x, y, z;    // 0x8
    bool has_axis;  // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;
    u8 pad_0x3e[2];

    UnkDirectionParams_l693a3c() {
        field_0x1c = false;
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        has_axis = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
    }
};
static_assert(sizeof(UnkDirectionParams_l693a3c) == 0x40, "layout");

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704208[2];  // the two husks' names
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704200;
extern const u64 g_unk_710164a550;
void fn_7101199768(void* manager, void* entry);

static inline const UnkScorpiusTunables_l693a3c* Tunables() {
    return reinterpret_cast<const UnkScorpiusTunables_l693a3c*>(&g_tunable_char_class_scorpius_ai_component);
}

// Whether the event is about the cutscene the link leads to.
static inline bool IsAbout(const UnkScorpiusTimelineEvent_l693a3c* event, UnkResolvedLink<void>& link) {
    if (!link.Target())
        return false;
    auto* cutscene = static_cast<UnkScorpiusCutscene_l693a3c*>(fn_71004067a4(link.Target()));
    return cutscene && event->timeline == cutscene->Name();
}

// The manager's object of this name.
static inline UnkScorpiusActor_l693a3c* FindLandmark(const char* name) {
    UnkGameManager* manager = g_unk_7101d47310;
    u32 value = g_unk_71727bebb8;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    alignas(8) u32 kind = value;
    return static_cast<UnkScorpiusActor_l693a3c*>(fn_7100deba8c(manager, &id, &kind));
}

static inline void MakeBreakable(const CStrId& name) {
    u64 key = name.data->Key();
    UnkGameManager* manager = g_unk_7101d47310;
    alignas(8) u32 kind = g_unk_71727bebb8;
    UnkWeakTarget* target = fn_7100debbc8(manager, &key, &kind);
    fn_7100925348(reinterpret_cast<UnkMagnetSurfaceHusk_b48*>(fn_7100692bb0(target)), true);
}

// The patrol's range, from the path's first and last points and the side the owner faces.
static inline void UpdateRange(UnkScorpiusAI_l693a3c* self) {
    u32 last = self->SegmentCount();
    if (last != 0) {
        f32* out = self->range;
        Vector3 end = self->points[last];
        Vector3 start = self->points[0];
        if (self->owner->transform.GetMatrix().m[2] > 0.0f) {
            out[0] = start.x + Tunables()->field_0x50;
            out[1] = end.x - Tunables()->field_0x4c;
        } else {
            out[0] = end.x - Tunables()->field_0x50;
            out[1] = start.x + Tunables()->field_0x4c;
        }
    }
}

void fn_7100693a3c(UnkScorpiusAI_l693a3c* self, const UnkScorpiusTimelineEvent_l693a3c* event, s32 state) {
    if (state != 2)
        return;

    if (IsAbout(event, self->enter_cutscene)) {
        if (self->owner->animation) {
            self->field_0x14d04 = 0.0f;
            self->blend = 0.0f;
        }
        self->field_0x14cd0 = true;
        fn_71006935a4(reinterpret_cast<CScorpiusAIComponent*>(self), true, false);
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164a550, false);
        fn_7101199768(g_unk_7101d47330, self->callback);
    }

    if (IsAbout(event, self->leave_cutscene)) {
        fn_7100692c8c(reinterpret_cast<CScorpiusAIComponent*>(self), true, false);
        if (UnkScorpiusModel_l693a3c* model = self->owner->models->model) {
            u64 shown = 0x771d79f0dfb117cf;
            u64 hidden = 0xbdf1cd4cf595f96b;
            fn_7100199420(model->data->parts, &shown, true);
            fn_7100199420(model->data->parts, &hidden, false);
        }
        MakeBreakable(g_unk_7172704208[0]);
        MakeBreakable(g_unk_7172704208[1]);
        UpdateRange(self);
        self->field_0x14cd4 = 0;
        if (self->owner->animation)
            fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(self),
                          reinterpret_cast<const UnkScorpiusKey_b59a4*>(&g_unk_7172704200), true, 0.0f, -1.0f);
        if (UnkScorpiusActor_l693a3c* landmark = FindLandmark("LM_ScorpiusAfterDeactivateOCCutscene")) {
            self->owner->vf_0xd0(landmark->transform.GetTranslation(), true);
            self->owner->vf_0xd8(landmark->transform.GetAngle(), true);
        }
        UnkScorpiusActor_l693a3c* landmark = FindLandmark("LM_ScorpiusAfterDeactivateOCCutsceneSamus");
        UnkScorpiusActor_l693a3c* samus =
            reinterpret_cast<UnkScorpiusActor_l693a3c*>(fn_7100dec788(g_unk_7101d47310));
        if (landmark && samus) {
            samus->vf_0xd0(landmark->transform.GetTranslation(), true);
            samus->vf_0xd8(landmark->transform.GetAngle(), true);
        }
        self->field_0x14cd0 = true;
        UnkScorpiusActor_l693a3c* owner = self->owner;
        if (owner && owner->field_0x298) {
            void* target = owner->field_0x298;
            UnkDirectionParams_l693a3c params;
            const base::math::Matrix44& matrix = owner->transform.GetMatrix();
            Vector3 axis(matrix.m[2], matrix.m[6], matrix.m[10]);
            params.x = axis.x;
            params.y = axis.y;
            params.z = axis.z;
            params.has_axis = true;
            fn_71006f4b0c(target, &params, 0);
        }
        fn_7101199768(g_unk_7101d47330, self->callback);
    }
}
