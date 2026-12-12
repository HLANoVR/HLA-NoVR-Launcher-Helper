// From the build directory, compile with -lX11 and run via NOVR_PRIVATE_XVFB=1 xvfb-run -a ./test-x11.
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
int main() {
    if (!getenv("NOVR_PRIVATE_XVFB"))
        return 2;
    Display *d = XOpenDisplay(nullptr);
    assert(d);
    Window root = DefaultRootWindow(d);
    auto create = [&](const char *name) {
        Window w = XCreateSimpleWindow(d, root, 0, 0, 80, 40, 0, 0, 0);
        XStoreName(d, w, name);
        XSelectInput(d, w, KeyPressMask | KeyReleaseMask);
        XMapWindow(d, w);
        return w;
    };
    Window other = create("Other");
    Window game = create("Half-Life: Alyx");
    XSetInputFocus(d, other, RevertToParent, CurrentTime);
    XSync(d, False);
    assert(system("./HLA-NoVR-Launcher-Helper exec") == 0);
    XSync(d, False);
    assert(XPending(d) == 2);
    for (int i = 0; i < 2; ++i) {
        XEvent e;
        XNextEvent(d, &e);
        assert(e.xkey.window == game && e.type == (i ? KeyRelease : KeyPress));
        assert(e.xkey.keycode == XKeysymToKeycode(d, XK_Pause));
    }
    Window focus;
    int revert;
    XGetInputFocus(d, &focus, &revert);
    assert(focus == other);
    XDestroyWindow(d, game);
    XSync(d, False);
    assert(system("./HLA-NoVR-Launcher-Helper exec") != 0);
    assert(XPending(d) == 0);
    puts("Scoped Pause events passed");
}
