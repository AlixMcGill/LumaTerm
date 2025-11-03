#include <X11/X.h>
#include <iostream>
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <unistd.h>
#include <stdbool.h>

int main() {
    std::cout << "Hello From Luma Term!" << std::endl;

    Display* display = XOpenDisplay(NULL);
    if (!display) return 1;

    int screen = DefaultScreen(display);

    Window window = XCreateSimpleWindow(
            display, 
            RootWindow(display, screen), 
            100, 100, 800, 600, // x and y pos and width and height
            1, BlackPixel(display, screen), BlackPixel(display, screen)
            );

    Atom wm_delete = XInternAtom(display, "WM_DELETE_WINDOW", false);
    XSetWMProtocols(display, window, &wm_delete, 1);

    XSelectInput(display, window, ExposureMask | KeyPressMask);
    XMapWindow(display, window);

    bool running = true;
    XEvent event;

    while (running) {
        XNextEvent(display, &event);
        switch (event.type) {
            case Expose:
                // redraw the window
                break;
            case KeyPress:
                // handle input here
                break;
            case ClientMessage:
                if ((Atom)event.xclient.data.l[0] == wm_delete) {
                    // User closed the application
                    running = false;
                }
                break;
        }
    }

    XDestroyWindow(display, window);
    XCloseDisplay(display);

    return 0;
}
