// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2550.h"
#include "game/UnkTU274.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// The two marker models' paths (elements of a static array of path ids).
extern char g_unk_71727be340[] __attribute__((visibility("hidden")));
extern char g_unk_71727be348[] __attribute__((visibility("hidden")));

// A marker: the scene node's header, then its node (switched off once created).
struct UnkSceneObj_b0258s : UnkSceneNode {
    UnkToggle node;  // 0x18
};

struct UnkMarkers_b0258s {
    UnkSceneObj_b0258s* first[20];   // 0x0
    UnkSceneObj_b0258s* second[20];  // 0xa0
    u32 field_0x140;
    u32 field_0x144;
    bool field_0x148;
};

void fn_7100dde0e4(UnkMarkers_b0258s* self) {
    for (u32 i = 0; i < 20; ++i) {
        UnkRenderManager* mgr = g_unk_7101d47300;
        UnkSceneNode* node = nullptr;
        fn_7100dde5d0(mgr->field_0x218, reinterpret_cast<const CFilePathStrId*>(g_unk_71727be340), &node,
                      &CStrId::Empty());
        fn_7100219ae0(mgr, node, 0);
        UnkSceneObj_b0258s* obj = static_cast<UnkSceneObj_b0258s*>(node);
        fn_71001f4c94(&obj->node, false);
        fn_71001f4338(&obj->node, false);
        self->first[i] = obj;
    }
    self->field_0x140 = 0;
    for (u32 i = 0; i < 20; ++i) {
        UnkRenderManager* mgr = g_unk_7101d47300;
        UnkSceneNode* node = nullptr;
        fn_7100dde5d0(mgr->field_0x218, reinterpret_cast<const CFilePathStrId*>(g_unk_71727be348), &node,
                      &CStrId::Empty());
        fn_7100219ae0(mgr, node, 0);
        UnkSceneObj_b0258s* obj = static_cast<UnkSceneObj_b0258s*>(node);
        fn_71001f4c94(&obj->node, false);
        fn_71001f4338(&obj->node, false);
        self->second[i] = obj;
    }
    self->field_0x144 = 0;
    self->field_0x148 = true;
}
