// Runs the game's own code for the slope of a floor (docs/systems/surfaces.md, "Check") on a PC, with no game files,
// and fails when that table is no longer what the code gives. The command is in that page.
#include <math.h>
#include <stdio.h>
#include <string.h>

struct UnkFloorMovement_ovb0048;
struct UnkFloorRef_ovb0048;
void fn_71010d1204(UnkFloorMovement_ovb0048* self, const UnkFloorRef_ovb0048* floor);

struct UnkAssignedSlot {
    const void* ptr;
};
// What the code takes from elsewhere: a counted reference's copy, a shape's type (slot 3), and the four virtuals that take the result.
void fn_71002a5d1c(UnkAssignedSlot* to, const UnkAssignedSlot* from) { to->ptr = from->ptr; }
struct Shape {
    virtual void vf_0x0() {}
    virtual void vf_0x8() {}
    virtual void vf_0x10() {}
    virtual int GetType() { return type; }
    int type = 0;
};
static bool at_limit, sloped;
static void TakeFloor(void*, const void*, bool) {}
static void Done(void*) {}
static void TakeAtLimit(void*, bool on) { at_limit = on; }
static void TakeSloped(void*, bool on) { sloped = on; }

int main() {
    static const struct {
        float degrees;
        bool sloped, at_limit;
    } cases[] = {
        {0.0f, false, false},  {11.2f, false, false}, {11.3f, true, false}, {44.9f, true, false},
        {44.96f, true, true},  {45.04f, false, true}, {45.1f, false, false}, {90.0f, false, false},
    };
    alignas(16) unsigned char movement[0x200] = {}, floor[0x48] = {}, owner[0x18] = {}, collider[0x160] = {};
    void* vtable[0x280 / 8] = {};
    vtable[0x228 / 8] = reinterpret_cast<void*>(TakeFloor);
    vtable[0x268 / 8] = reinterpret_cast<void*>(Done);
    vtable[0x270 / 8] = reinterpret_cast<void*>(TakeAtLimit);
    vtable[0x278 / 8] = reinterpret_cast<void*>(TakeSloped);
    Shape shape;
    auto point = [](unsigned char* at, const void* to) { memcpy(at, &to, sizeof(to)); };
    point(movement, vtable);
    point(floor, owner);
    point(owner + 0x10, collider);
    point(collider + 0x158, &shape);

    int wrong = 0;
    for (const auto& c : cases) {
        float a = c.degrees * 3.14159265f / 180.0f;
        float normal[3] = {sinf(a), cosf(a), 0.0f};
        memcpy(floor + 0x2c, normal, sizeof(normal));
        at_limit = sloped = false;
        fn_71010d1204(reinterpret_cast<UnkFloorMovement_ovb0048*>(movement),
                      reinterpret_cast<const UnkFloorRef_ovb0048*>(floor));
        bool ok = sloped == c.sloped && at_limit == c.at_limit;
        wrong += !ok;
        printf("%5.2f degrees: %s%s: %s\n", c.degrees, sloped ? "sloped" : "not sloped", at_limit ? ", at 45" : "",
               ok ? "ok" : "WRONG");
    }
    return wrong != 0;
}
