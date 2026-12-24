// Unit 2744 (gui/scripts/guimanager.lua): the GUI root's input for the frame: the pointer hovers, presses, drags and
// clicks objects, a touch clicks or cancels, and the queued button events and the two sticks are sent on to the
// focused object as GUI events. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkInputHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU39.h"
#include "game/nn/time.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiManager_71011b3840;

bool fn_71011cffe4(UnkGuiDisplayObject* object, UnkGuiDisplayObject* container);
void fn_71011b732c(UnkGuiRoot* root, UnkGuiDisplayObject* object, bool notify);
void fn_71011b7c28(UnkGuiRoot* root, const UnkLabelVec2* size, UnkGuiDisplayObject* object);
void fn_71011b7a80(UnkGuiRoot* root, const UnkLabelVec2* pos);  // Moves the object being dragged.

// The property a button event carries: where it came from.
extern const base::global::CStrId g_unk_7172a0d0d8 __attribute__((visibility("hidden")));

struct UnkFrameTimer_l1b3990 {
    u8 pad_0x0[0x2c];
    f32 total;  // 0x2c
};

struct UnkPointer_l1b3990 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool vf_0x28();  // available
    virtual void vf_0x30();
    virtual bool vf_0x38();  // pressed
    virtual void vf_0x40();
    virtual void vf_0x48(f32* x, f32* y);  // the position
};

struct UnkTouch_l1b3990 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool vf_0x28();  // available
    virtual void vf_0x30();
    virtual bool vf_0x38(u32 fingers);  // tapped
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual const UnkLabelVec2* vf_0x78();  // the position
};

struct UnkInputSource_l1b3990 {
    u8 pad_0x0[0x8];
    u32 kind;  // 0x8

    bool IsKeyboard() const { return (kind | 1) == 0xff; }
};

struct UnkInputHolder_l1b3990 {
    UnkInputSource_l1b3990* source;
    u8 pad_0x8[0x10];
    UnkPointer_l1b3990* pointer;  // 0x18
    u8 pad_0x20[0x8];
    UnkTouch_l1b3990* touch;  // 0x28
};

struct UnkInputEvent_l1b3990 {
    u32 button;
    u32 state;  // 1: pressed, 2: held, 3: released
    u32 field_0x8;
    f32 value;
    u32 source;
};
static_assert(sizeof(UnkInputEvent_l1b3990) == 0x14, "layout");

struct UnkInputEvents_l1b3990 {
    u8 pad_0x0[0x38];
    UnkInputEvent_l1b3990 events[120];  // 0x38
    u32 count;                          // 0x998

    u32 Count() const { return count; }
    const UnkInputEvent_l1b3990& operator[](u32 i) const { return events[static_cast<s32>(i)]; }
};
static_assert(__builtin_offsetof(UnkInputEvents_l1b3990, count) == 0x998, "layout");

struct UnkLayer_l1b3990 {
    CStrId id;
    u32 layer;  // 0x8
    u8 pad_0xc[0x1c];
    f32 width;  // 0x28
    f32 field_0x2c;
    f32 height;  // 0x30
    u8 pad_0x34[0x14];
};
static_assert(sizeof(UnkLayer_l1b3990) == 0x48, "layout");

struct UnkTextHolder_l1b3990 {
    u8 pad_0x0[0x5d0];
    const char* text;  // 0x5d0
};

static inline UnkInputHolder_l1b3990* Inputs() {
    UnkInputHolder* holder = g_unk_7101d47340;
    if (!holder) {
        holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return reinterpret_cast<UnkInputHolder_l1b3990*>(holder);
}

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

// The weak handle of a GUI object.
struct UnkObjectHandle_l1b3990 : UnkRefObject {
    UnkGuiDisplayObject* target;
};

// The object a weak handle refers to, or null.
static inline UnkGuiDisplayObject* TargetOf(const UnkObjectHandle_l1b3990* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkObjectHandle_l1b3990* GetObjectHandle(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkObjectHandle_l1b3990*>(GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object)));
}

static inline UnkObjectHandle_l1b3990* HandleOf(UnkGuiDisplayObject* object) {
    return object ? GetObjectHandle(object) : nullptr;
}

static inline f32 LengthSq(const UnkLabelVec2& v) {
    return v.x * v.x + v.y * v.y;
}

// A counted reference to an object's weak handle.
struct UnkObjectRef_l1b3990 {
    UnkObjectHandle_l1b3990* handle;

    explicit UnkObjectRef_l1b3990(UnkObjectHandle_l1b3990* h) : handle(h) {
        if (!IsNull())
            ++handle->ref_count;
    }
    ~UnkObjectRef_l1b3990() {
        if (!IsNull()) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    bool IsNull() const { return handle == nullptr; }
    UnkGuiDisplayObject* Get() const { return IsNull() ? nullptr : handle->target; }
};

struct UnkEvent_l1b3990 : UnkGuiEvent {
    UnkEvent_l1b3990(UnkGuiDisplayObject* object, s32 kind, PropertyBag* bag) {
        fn_710120235c(this, object, &kind, bag);
    }
    ~UnkEvent_l1b3990() { fn_7101202488(this); }
    bool Handled() const { return unk_0x0[0x1a] != 0; }
};

struct UnkGuiInput_l1b3990 {
    u8 pad_0x0[0x40];
    UnkLayer_l1b3990* layers;  // 0x40
    CStrId* layer_ids;
    u32 layer_count;  // 0x50
    u8 pad_0x54[0x14];
    UnkGuiDisplayObject* root_object;  // 0x68
    u8 pad_0x70[0x230 - 0x70];
    UnkObjectHandle_l1b3990* focus;  // 0x230
    UnkObjectHandle_l1b3990* scope;  // 0x238
    u8 pad_0x240[0x2];
    bool dragging;  // 0x242
    u8 pad_0x243[0x9];
    f32 drag_delay;            // 0x24c
    UnkLabelVec2 last_pos;     // 0x250
    bool was_pressed;          // 0x258
    UnkObjectHandle_l1b3990* hovered;       // 0x260
    UnkObjectHandle_l1b3990* press_target;  // 0x268
    bool field_0x270;
    u8 pad_0x271[0x7];
    char field_0x278[0x60];        // a string buffer: what the input comes from
    UnkInputEvents_l1b3990 input;  // 0x2d8
    u8 pad_0xc74[0x8];
    UnkLabelVec2 prev_left;    // 0xc7c
    UnkLabelVec2 left;         // 0xc84
    f32 left_time;             // 0xc8c
    UnkLabelVec2 prev_right;   // 0xc90
    UnkLabelVec2 right;        // 0xc98
    f32 right_time;            // 0xca0
    f32 hold_time;             // 0xca4
    u8 keys[0xb0];             // 0xca8
    bool field_0xd58;
    u32 accept_button;  // 0xd5c
    u32 cancel_button;  // 0xd60
    u8 pad_0xd64[0xe30 - 0xd64];
    bool field_0xe30;

    UnkGuiRoot* Root() { return reinterpret_cast<UnkGuiRoot*>(this); }
    UnkGuiDisplayObject* Focused() const { return TargetOf(focus); }
    UnkGuiDisplayObject* Hovered() const { return TargetOf(hovered); }

    void Send(UnkGuiDisplayObject* object, s32 kind) {
        UnkEvent_l1b3990 event(object, kind, nullptr);
        fn_71011b6e0c(Root(), &event);
    }
    // Sends a direction; true when the object used it.
    bool SendDirection(UnkGuiDisplayObject* object, s32 kind) {
        UnkEvent_l1b3990 event(object, kind, nullptr);
        fn_71011b6e0c(Root(), &event);
        return event.Handled();
    }

    UnkLayer_l1b3990* FindLayer(u32 layer) {
        for (UnkLayer_l1b3990* it = layers; it != layers + layer_count; ++it)
            if (it->layer == layer)
                return it;
        return nullptr;
    }

    // The object under the root at `pos`, drawn on stage 2.
    UnkGuiDisplayObject* ObjectAt(const UnkLabelVec2& pos) {
        typedef UnkGuiDisplayObject* (*HitTest)(UnkGuiDisplayObject*, u32, const UnkLabelVec2*, bool, bool,
                                                bool);
        HitTest* vtable = reinterpret_cast<HitTest**>(root_object)[0];
        return vtable[0x210 / 8](root_object, 2, &pos, false, true, false);
    }

    // Whether `object` takes input: it is shown, takes the focus and lies inside the scope, if there is one.
    bool TakesInput(UnkGuiDisplayObject* object) {
        if (!object || !fn_71011cde14(object)->field_0x3e || !object->field_0x181)
            return false;
        UnkGuiDisplayObject* container = TargetOf(scope);
        if (!container || container == object)
            return true;
        if (!fn_710009d50c(container->GetClass(), fn_71011d7b84()))
            container = nullptr;
        return fn_71011cffe4(object, container);
    }

    // Whether the pressed pointer has left its last position.
    bool HasMoved(const UnkLabelVec2& pos) const {
        if (!was_pressed)
            return false;
        f32 dx = last_pos.x - pos.x;
        f32 dy = last_pos.y - pos.y;
        return dx * dx + dy * dy > 0.25f;
    }

    void StopDragging() {
        if (UnkGuiDisplayObject* object = Hovered()) {
            UnkEvent_l1b3990 event(object, 0x1f, nullptr);
            fn_71011b6e0c(Root(), &event);
            if (Hovered())
                ResetRef(&hovered);
        }
        dragging = false;
    }

    void LeaveHovered() {
        if (UnkGuiDisplayObject* object = Hovered()) {
            Send(object, 0x1a);
            ResetRef(&hovered);
        }
        field_0x270 = false;
    }

    // Whether the game keeps the buttons for itself.
    bool IsBlocked() {
        if (field_0xe30)
            return false;
        if (fn_710002fb70(keys) && !field_0xd58)
            return true;
        if (fn_71012037dc(GetOwner()) == 1)
            return true;
        const char* text = reinterpret_cast<UnkTextHolder_l1b3990*>(g_unk_7101d47310)->text;
        return text && *text;
    }
};
static_assert(__builtin_offsetof(UnkGuiInput_l1b3990, hovered) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkGuiInput_l1b3990, input) == 0x2d8, "layout");
static_assert(__builtin_offsetof(UnkGuiInput_l1b3990, prev_left) == 0xc7c, "layout");
static_assert(__builtin_offsetof(UnkGuiInput_l1b3990, keys) == 0xca8, "layout");
static_assert(__builtin_offsetof(UnkGuiInput_l1b3990, field_0xe30) == 0xe30, "layout");

void fn_71011b3990(UnkGuiManager_71011b3840* manager, f32 dt) {
    auto* self = reinterpret_cast<UnkGuiInput_l1b3990*>(manager);
    f32 now = reinterpret_cast<UnkFrameTimer_l1b3990*>(g_unk_7101d47328)->total;

    bool accepted = false;
    UnkPointer_l1b3990* pointer = Inputs()->pointer;
    if (pointer && pointer->vf_0x28()) {
        UnkLayer_l1b3990* layer = self->FindLayer(1);
        UnkLabelVec2 pos = {0.0f, 0.0f};
        pointer->vf_0x48(&pos.x, &pos.y);
        f32 x = pos.x;
        f32 y = pos.y;
        pos.x = x * layer->width;
        pos.y = y * layer->height;
        if (pointer->vf_0x38()) {
            if (!self->HasMoved(pos)) {
                self->last_pos.x = pos.x;
                self->last_pos.y = pos.y;
                if (self->Hovered() && self->dragging) {
                    fn_71011b7a80(self->Root(), &pos);
                } else {
                    UnkGuiDisplayObject* object = self->ObjectAt(pos);
                    if (self->TakesInput(object)) {
                        self->field_0x270 = true;
                        if (object == self->Hovered()) {
                            if (object->pad_0x182) {
                                self->drag_delay -= dt;
                                if (self->drag_delay <= 0.0f)
                                    fn_71011b7c28(self->Root(), &pos, object);
                            }
                        } else if (!self->was_pressed || TargetOf(self->press_target) == object) {
                            fn_71011b732c(self->Root(), object, true);
                            if (self->Hovered() && self->Hovered()->pad_0x182)
                                self->drag_delay = 0.0f;
                        } else {
                            self->LeaveHovered();
                        }
                        if (UnkGuiDisplayObject* hovered = self->Hovered())
                            self->Send(hovered, 0x1b);
                    } else {
                        self->LeaveHovered();
                    }
                }
                if (!self->was_pressed)
                    AssignRef(&self->press_target, HandleOf(self->Hovered()));
            }
        } else if (self->was_pressed) {
            if (UnkGuiDisplayObject* hovered = self->Hovered())
                self->Send(hovered, 0x1a);
            if (self->dragging) {
                self->StopDragging();
            } else if (self->field_0x270 && self->Hovered()) {
                self->Send(self->Hovered(), 0x1c);
                if (self->Hovered())
                    ResetRef(&self->hovered);
                self->field_0x270 = false;
                accepted = true;
            }
            ResetRef(&self->press_target);
        }
        self->was_pressed = pointer->vf_0x38();
    }

    UnkGuiDisplayObject* focused = self->Focused();
    UnkInputEvents_l1b3990& input = self->input;
    if (focused) {
        typedef void (*TakeEvents)(UnkGuiDisplayObject*, UnkInputEvents_l1b3990*);
        reinterpret_cast<TakeEvents**>(focused)[0][0xc8 / 8](focused, &input);
    }
    u32 count = input.Count();
    if (focused)
        focused = self->Focused();  // it may have given the focus away
    UnkObjectRef_l1b3990 focus(focused ? GetObjectHandle(focused) : GetObjectHandle(self->root_object));

    bool cancelled = false;
    UnkTouch_l1b3990* touch = Inputs()->touch;
    if (touch && touch->vf_0x28()) {
        if (!pointer && touch->vf_0x38(1)) {
            UnkLayer_l1b3990* layer = self->FindLayer(1);
            f32 x = touch->vf_0x78()->x * layer->width;
            f32 y = touch->vf_0x78()->y * layer->height;
            UnkLabelVec2 pos = {x, y};
            UnkGuiDisplayObject* object = self->ObjectAt(pos);
            if (self->TakesInput(object)) {
                fn_71011b6bbc(self->Root(), object, true);
                self->Send(object, 0x1c);
            }
        } else if (touch->vf_0x38(2)) {
            self->Send(focus.Get(), 0x12);
            cancelled = true;
            accepted = true;
        }
    }

    bool vertical = false;
    bool horizontal = false;
    bool held = false;
    if (!focus.IsNull()) {
        for (u32 i = 0; i != count; ++i) {
            if (!focus.Get())
                break;
            if (self->Focused() && focus.Get() != self->Focused())
                break;
            if (self->IsBlocked())
                break;
            const UnkInputEvent_l1b3990& event = input[i];
            if (event.button == 0x800000)
                self->left.y = event.value;
            if (event.button == 0x400000)
                self->left.x = event.value;
            if (event.button == 0x2000000)
                self->right.y = event.value;
            if (event.button == 0x1000000)
                self->right.x = event.value;

            switch (event.state) {
            case 2:
                if (event.button == 0x2000)
                    held = true;
                break;
            case 1: {
                u32 button = event.button;
                if (button == self->accept_button) {
                    if (!accepted) {
                        UnkInputSource_l1b3990* source = Inputs()->source;
                        if (source && source->IsKeyboard()) {
                            PropertyBag bag;
                            fn_7100aa3b9c(&bag, g_unk_7172a0d0d8, event.source);
                            UnkEvent_l1b3990 with_source(focus.Get(), 0x11, &bag);
                            fn_71011b6e0c(self->Root(), &with_source);
                        } else {
                            self->Send(focus.Get(), 0x11);
                        }
                        cancelled = true;
                        accepted = true;
                    }
                } else if (button == self->cancel_button) {
                    if (!cancelled) {
                        self->Send(focus.Get(), 0x12);
                        cancelled = true;
                        accepted = true;
                    }
                } else {
                    switch (button) {
                    case 0x4:
                        if (!accepted && !cancelled) {
                            UnkInputSource_l1b3990* source = Inputs()->source;
                            if (source && source->IsKeyboard()) {
                                PropertyBag bag;
                                fn_7100aa3b9c(&bag, g_unk_7172a0d0d8, event.source);
                                UnkEvent_l1b3990 with_source(focus.Get(), 0x22, &bag);
                                fn_71011b6e0c(self->Root(), &with_source);
                            } else {
                                self->Send(focus.Get(), 0x22);
                            }
                            accepted = true;
                        }
                        break;
                    case 0x8:
                        if (!accepted && !cancelled) {
                            UnkInputSource_l1b3990* source = Inputs()->source;
                            if (source && source->IsKeyboard()) {
                                PropertyBag bag;
                                fn_7100aa3b9c(&bag, g_unk_7172a0d0d8, event.source);
                                UnkEvent_l1b3990 with_source(focus.Get(), 0x21, &bag);
                                fn_71011b6e0c(self->Root(), &with_source);
                            } else {
                                self->Send(focus.Get(), 0x21);
                            }
                            accepted = true;
                        }
                        break;
                    case 0x10:
                        if (!horizontal)
                            horizontal = self->SendDirection(focus.Get(), 6);
                        break;
                    case 0x20:
                        if (!horizontal)
                            horizontal = self->SendDirection(focus.Get(), 5);
                        break;
                    case 0x40:
                        if (!vertical)
                            vertical = self->SendDirection(focus.Get(), 7);
                        break;
                    case 0x80:
                        if (!vertical)
                            vertical = self->SendDirection(focus.Get(), 8);
                        break;
                    case 0x100:
                        self->Send(focus.Get(), 0x13);
                        break;
                    case 0x200:
                        self->Send(focus.Get(), 0x14);
                        break;
                    case 0x100000:
                        self->Send(focus.Get(), 0x15);
                        break;
                    case 0x200000:
                        self->Send(focus.Get(), 0x16);
                        break;
                    case 0x400:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x17);
                        break;
                    case 0x800:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x18);
                        break;
                    case 0x2000:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x23);
                        break;
                    case 0x1000:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x24);
                        break;
                    case 0x10000:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x27);
                        break;
                    case 0x20000:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x28);
                        break;
                    case 0x40000:
                        if (!accepted && !cancelled)
                            self->Send(focus.Get(), 0x29);
                        break;
                    }
                }
                break;
            }
            case 3: {
                bool ignored = accepted | (event.button != self->accept_button);
                if (!ignored) {
                    self->Send(focus.Get(), 0x2a);
                    cancelled = true;
                    accepted = true;
                }
                break;
            }
            }
        }
    }

    // A button held with the stick at rest is sent once it has been held long enough.
    if (held && LengthSq(self->left) < 0.5625f) {
        f32 delay = StringBuffer_Differs(self->field_0x278, "Keyboard") ? 0.4f : 0.000001f;
        if (!(self->hold_time >= delay)) {
            self->hold_time += dt;
            if (self->hold_time >= delay)
                self->Send(focus.Get(), 0x25);
        }
    } else {
        self->hold_time = 0.0f;
    }

    if (!horizontal && !vertical) {
        if (now - self->left_time > 0.2f || LengthSq(self->prev_left) <= 0.0225f) {
            if (LengthSq(self->left) > 0.09f) {
                f32 x = self->left.x;
                f32 y = self->left.y;
                self->left_time = now;
                if (__builtin_fabsf(x) > __builtin_fabsf(y)) {
                    if (x > 0.0f)
                        self->Send(focus.Get(), 0xe);
                    else if (x < 0.0f)
                        self->Send(focus.Get(), 0xd);
                } else {
                    if (y > 0.0f)
                        self->Send(focus.Get(), 0xf);
                    else if (y < 0.0f)
                        self->Send(focus.Get(), 0x10);
                }
            }
        }
    }
    if (now - self->right_time > 0.2f || LengthSq(self->prev_right) <= 0.045f) {
        if (LengthSq(self->right) > 0.09f) {
            f32 x = self->right.x;
            f32 y = self->right.y;
            self->right_time = now;
            if (y > 0.0f) {
                if (focus.IsNull())
                    self->Send(nullptr, 0xb);
                else
                    self->Send(focus.handle->target, 0xb);
            } else if (y < 0.0f) {
                if (focus.IsNull())
                    self->Send(nullptr, 0xc);
                else
                    self->Send(focus.handle->target, 0xc);
            } else if (x > 0.0f) {
                if (focus.IsNull())
                    self->Send(nullptr, 0xa);
                else
                    self->Send(focus.handle->target, 0xa);
            } else if (x < 0.0f) {
                if (focus.IsNull())
                    self->Send(nullptr, 9);
                else
                    self->Send(focus.handle->target, 9);
            }
        }
    }
}
