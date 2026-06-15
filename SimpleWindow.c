# define WINDOWS 1
# define LINUX 2


# define TARGET_OS WINDOWS
#if TARGET_OS == LINUX
#include <X11/Xlib.h>
#include <unistd.h>
#elif TARGET_OS == WINDOWS
#include <windows.h>
#endif

#if TARGET_OS == WINDOWS

int APIENTRY WinMain (  HINSTANCE hInst,
                        HINSTANCE hPrevInst,
                        LPSTR lpCmdLine,
                        int nCmdShow 
                        ){
    WNDCLASS wc;
    MSG msg;
    HWND hWND;
    ZeroMemory(&wc, sizeof(WNDCLASS));

    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = (WNDPROC) DefWindowProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL,IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BACKGROUND);
    wc.lpszClassName = "MyBasicWindow";

    RegisterClass(&wc);

    hWND = CreateWindow("MyBasicWindow",
        "My First Basic Window!!",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        0,
        CW_USEDEFAULT,
        0,
        NULL,
        NULL,
        hInst,
        NULL
    );
    ShowWindow(hWND,nCmdShow);
    UpdateWindow(hWND);
    while(GetMessage(&msg,NULL,0,0))
    {
        DispatchMessage(&msg);
    }
    return 0 ;
}

#elif TARGET_OS == LINUX


int main(void)
{
    Display *display = XOpenDisplay(NULL);
    if (!display)
        return 1;

    int screen = DefaultScreen(display);

    Window window = XCreateSimpleWindow(
        display,
        RootWindow(display, screen),
        100, 100,      // x, y
        400, 300,      // width, height
        1,             // border width
        BlackPixel(display, screen),
        WhitePixel(display, screen)
    );

    XSelectInput(display, window, ExposureMask | KeyPressMask);
    XMapWindow(display, window);

    XEvent event;
    int running = 1;

    while (running) {
        XNextEvent(display, &event);

        if (event.type == KeyPress) {
            running = 0; // Close when any key is pressed
        }
    }

    XDestroyWindow(display, window);
    XCloseDisplay(display);

    return 0;
}

#endif


