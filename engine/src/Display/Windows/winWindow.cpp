#include "Display/Windows/winWindow.h"
#include "Core/engine.h"

#include <stdexcept>

/* 
Use this for WNDCLASS (taken from WinUser.h) and https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-wndclassw:
typedef struct tagWNDCLASSW {
    UINT        style;
    WNDPROC     lpfnWndProc;
    int         cbClsExtra;
    int         cbWndExtra;
    HINSTANCE   hInstance;
    HICON       hIcon;
    HCURSOR     hCursor;
    HBRUSH      hbrBackground;
    LPCWSTR     lpszMenuName;
    LPCWSTR     lpszClassName;
} WNDCLASSW, *PWNDCLASSW, NEAR *NPWNDCLASSW, FAR *LPWNDCLASSW;

style options(taken from https://learn.microsoft.com/en-us/windows/win32/winmsg/window-class-styles#constants):
Constant, value, Description
CS_BYTEALIGNCLIENT, 0x1000, Aligns the window's client area on a byte boundary (in the x direction). This style affects the width of the window and its horizontal placement on the display.
CS_BYTEALIGNWINDOW, 0x2000, Aligns the window on a byte boundary (in the x direction). This style affects the width of the window and its horizontal placement on the display.
CS_CLASSDC, 0x0040, Allocates one device context to be shared by all windows in the class. Because window classes are process specific, it is possible for multiple threads of an application to create a window of the same class. It is also possible for the threads to attempt to use the device context simultaneously. When this happens, the system allows only one thread to successfully finish its drawing operation.
CS_DBLCLKS, 0x0008, Sends a double-click message to the window procedure when the user double-clicks the mouse while the cursor is within a window belonging to the class.
CS_DROPSHADOW, 0x00020000, Enables the drop shadow effect on a window. The effect is turned on and off through SPI_SETDROPSHADOW. Typically, this is enabled for small, short-lived windows such as menus to emphasize their Z-order relationship to other windows. Windows created from a class with this style must be top-level windows; they may not be child windows.
CS_GLOBALCLASS, 0x4000, Indicates that the window class is an application global class. For more information, see the "Application Global Classes" section of About Window Classes.
CS_HREDRAW, 0x0002, Redraws the entire window if a movement or size adjustment changes the width of the client area.
CS_NOCLOSE, 0x0200, Disables Close on the window menu.
CS_OWNDC, 0x0020, Allocates a unique device context for each window in the class.
CS_PARENTDC, 0x0080, Sets the clipping rectangle of the child window to that of the parent window so that the child can draw on the parent. A window with the CS_PARENTDC style bit receives a regular device context from the system's cache of device contexts. It does not give the child the parent's device context or device context settings. Specifying CS_PARENTDC enhances an application's performance.
CS_SAVEBITS, 0x0800, Saves, as a bitmap, the portion of the screen image obscured by a window of this class. When the window is removed, the system uses the saved bitmap to restore the screen image, including other windows that were obscured. Therefore, the system does not send WM_PAINT messages to windows that were obscured if the memory used by the bitmap has not been discarded and if other screen actions have not invalidated the stored image.
This style is useful for small windows (for example, menus or dialog boxes) that are displayed briefly and then removed before other screen activity takes place. This style increases the time required to display the window, because the system must first allocate memory to store the bitmap.
CS_VREDRAW, 0x0001, Redraws the entire window if a movement or size adjustment changes the height of the client area.

lpfnWndProc: A function pointer to the function that windows will call to handle the messages. I think this is only queued to execute if the program itself calls dispatch message or something like that but I am unsure why it was done this way seems stupid.

cbClsExtra: Documentation says "The number of extra bytes to allocate following the window-class structure. The system initializes the bytes to zero." but I don't know why I would want those bytes?

cbWndExtra: Againt documentation says "The number of extra bytes to allocate following the window instance. The system initializes the bytes to zero. If an application uses WNDCLASS to register a dialog box created by using the CLASS directive in the resource file, it must set this member to DLGWINDOWEXTRA." but I am not really sure what that means, persay, but since I plan on avoiding windows as much as I can and self implementing dialogs if I need them, I think I can ignore this?

hInstance: I think this is the instance that is the program, I think normally for a windows only application this would be passed in through main, but I think I can get it with GetModuleHandle(NULL);

hIcon: Is apparently a handle to the icon to use. And apparently must point to an icon resource, but it is not clear what or how to icon resource.

hCursor: HIcon but cursor

hbrBackground: bla bla bla, such and such bunch of limitations and exceptions, but importantly this can be NULL, if NULL we paint the background ourselves, which works well for me considering there really shouldn't be a background, a game is all rendered space plus 2d overlays, and the editor will likely be a small viewport rendered space and 2d menus / overlays (like UE5)

lpszMenuName: Documentation says "The resource name of the class menu, as the name appears in the resource file. If you use an integer to identify the menu, use the MAKEINTRESOURCE macro. If this member is NULL, windows belonging to this class have no default menu." Whatever that means?

lpszClassName: The name of the class.

Documentation says only these "have" to be set minimum:
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
*/

using namespace Display::Windows;

Display::Windows::WinWindow::WinWindow() {
}

void WinWindow::createWindow() {
    WindowTemplate defaultTemplate;
    defaultTemplate.className = defaultClassName.c_str();
    defaultTemplate.eventHandlerCallback = &WinWindow::QueueEvent;
    defaultTemplate.moduleInstance = moduleInstance;
    
    WNDCLASSW translatedTemplate = defaultTemplate.toNative();
    if (RegisterClassW(&translatedTemplate) == 0) {
        DWORD errorCode = GetLastError();
        
        throw std::runtime_error(
            "Could not register window class. Error: " +
            std::to_string(errorCode)
        );
    }

    Core::FlagSet<WindowInstanceStyleExtended> extendedStyleFlags;
    DWORD translatedExtendedStyle = 0;

    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::AcceptFileDrops)) translatedExtendedStyle |= WS_EX_ACCEPTFILES;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::ForceTaskbarEntry)) translatedExtendedStyle |= WS_EX_APPWINDOW;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::RecessedBorder_CompletenessExposure))translatedExtendedStyle |= WS_EX_CLIENTEDGE;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::DoubleBufferChildWindows_CompletenessExposure)) translatedExtendedStyle |= WS_EX_COMPOSITED;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::EnableContextHelp_CompletenessExposure)) translatedExtendedStyle |= WS_EX_CONTEXTHELP;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::EnableChildControlNavigation_CompletenessExposure)) translatedExtendedStyle |= WS_EX_CONTROLPARENT;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::DoubleBorder_CompletenessExposure)) translatedExtendedStyle |= WS_EX_DLGMODALFRAME;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::EnableLayeredWindow)) translatedExtendedStyle |= WS_EX_LAYERED;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::RightToLeftLayout_CompletenessExposure)) translatedExtendedStyle |= WS_EX_LAYOUTRTL;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::LeftSideScrollBar_CompletenessExposure)) translatedExtendedStyle |= WS_EX_LEFTSCROLLBAR;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::MultipleDocumentInterfaceChild_CompletenessExposure)) translatedExtendedStyle |= WS_EX_MDICHILD;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::PreventAutomaticActivation)) translatedExtendedStyle |= WS_EX_NOACTIVATE;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::PreventChildLayoutInheritance_CompletenessExposure)) translatedExtendedStyle |= WS_EX_NOINHERITLAYOUT;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::SuppressParentNotifications_CompletenessExposure)) translatedExtendedStyle |= WS_EX_NOPARENTNOTIFY;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::DisableRedirectionSurface)) translatedExtendedStyle |= WS_EX_NOREDIRECTIONBITMAP;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::OverlappedWindow_CompletenessExposure)) translatedExtendedStyle |= WS_EX_OVERLAPPEDWINDOW;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::PaletteWindow_CompletenessExposure)) translatedExtendedStyle |= WS_EX_PALETTEWINDOW;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::RightAligned_CompletenessExposure)) translatedExtendedStyle |= WS_EX_RIGHT;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::RightToLeftReading_CompletenessExposure)) translatedExtendedStyle |= WS_EX_RTLREADING;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::NonInteractive3DBorder_CompletenessExposure)) translatedExtendedStyle |= WS_EX_STATICEDGE;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::ToolWindow)) translatedExtendedStyle |= WS_EX_TOOLWINDOW;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::AlwaysOnTop)) translatedExtendedStyle |= WS_EX_TOPMOST;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::PaintAfterUnderlyingSiblings_CompletenessExposure)) translatedExtendedStyle |= WS_EX_TRANSPARENT;
    if (extendedStyleFlags.hasFlag(WindowInstanceStyleExtended::RaisedBorder_CompletenessExposure)) translatedExtendedStyle |= WS_EX_WINDOWEDGE;

    Core::FlagSet<WindowInstanceStyle> styleFlags(WindowInstanceStyle::StandardDesktopWindow);
    DWORD translatedStyle = 0;

    if (styleFlags.hasFlag(WindowInstanceStyle::ThinBorder)) translatedStyle |= WS_BORDER;
    if (styleFlags.hasFlag(WindowInstanceStyle::TitleBar)) translatedStyle |= WS_CAPTION;
    if (styleFlags.hasFlag(WindowInstanceStyle::ChildWindow)) translatedStyle |= WS_CHILD;
    if (styleFlags.hasFlag(WindowInstanceStyle::ExcludeChildAreasFromPainting_CompletenessExposure)) translatedStyle |= WS_CLIPCHILDREN;
    if (styleFlags.hasFlag(WindowInstanceStyle::ExcludeSiblingAreasFromPainting_CompletenessExposure)) translatedStyle |= WS_CLIPSIBLINGS;
    if (styleFlags.hasFlag(WindowInstanceStyle::InitiallyDisabled)) translatedStyle |= WS_DISABLED;
    if (styleFlags.hasFlag(WindowInstanceStyle::DialogBorder_CompletenessExposure)) translatedStyle |= WS_DLGFRAME;
    if (styleFlags.hasFlag(WindowInstanceStyle::StartControlGroup_CompletenessExposure)) translatedStyle |= WS_GROUP;
    if (styleFlags.hasFlag(WindowInstanceStyle::HorizontalScrollBar_CompletenessExposure)) translatedStyle |= WS_HSCROLL;
    if (styleFlags.hasFlag(WindowInstanceStyle::InitiallyMaximized)) translatedStyle |= WS_MAXIMIZE;
    if (styleFlags.hasFlag(WindowInstanceStyle::EnableMaximizeButton)) translatedStyle |= WS_MAXIMIZEBOX;
    if (styleFlags.hasFlag(WindowInstanceStyle::InitiallyMinimized)) translatedStyle |= WS_MINIMIZE;
    if (styleFlags.hasFlag(WindowInstanceStyle::EnableMinimizeButton)) translatedStyle |= WS_MINIMIZEBOX;
    if (styleFlags.hasFlag(WindowInstanceStyle::StandardDesktopWindow)) translatedStyle |= WS_OVERLAPPEDWINDOW;
    if (styleFlags.hasFlag(WindowInstanceStyle::PopupWindow)) translatedStyle |= WS_POPUP;
    if (styleFlags.hasFlag(WindowInstanceStyle::DecoratedPopupWindow)) translatedStyle |= WS_POPUPWINDOW;
    if (styleFlags.hasFlag(WindowInstanceStyle::EnableWindowSystemMenu)) translatedStyle |= WS_SYSMENU;
    if (styleFlags.hasFlag(WindowInstanceStyle::EnableTabNavigation_CompletenessExposure)) translatedStyle |= WS_TABSTOP;
    if (styleFlags.hasFlag(WindowInstanceStyle::ResizableBorder)) translatedStyle |= WS_THICKFRAME;
    if (styleFlags.hasFlag(WindowInstanceStyle::InitiallyVisible)) translatedStyle |= WS_VISIBLE;
    if (styleFlags.hasFlag(WindowInstanceStyle::VerticalScrollBar_CompletenessExposure)) translatedStyle |= WS_VSCROLL;

    additionalData.selfPtr = this;

    shouldQueue = true;

    myHandle = CreateWindowExW(
        translatedExtendedStyle,                              // Optional window styles.
        defaultClassName.c_str(),                     // Window class
        applicationNameW.c_str(),    // Window text
        translatedStyle,            // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,

        NULL,       // Parent window    
        NULL,       // Menu
        moduleInstance,  // Instance handle
        &additionalData        // Additional application data
    );

    if (myHandle == NULL)
    {
        UnregisterClassW(defaultClassName.c_str(), moduleInstance);
        throw std::runtime_error("Could not create a window using the win32 API.");
    }

    showWindow();
}

void WinWindow::showWindow() {
    ShowWindow(myHandle, SW_SHOW);
}

void WinWindow::handleEvents() {
    MSG msg{};

    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) { // Queue the next messages
        if (msg.message == WM_QUIT) { // handle thread messages
            Core::Engine::requestShutDown();
            //msgQueue.push(SQueuedWinMessage{msg.message, msg.wParam, msg.lParam});
        }
        else { // let  most messages to the normal game loop
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // Drain the queue
    SQueuedWinMessage toHandle;
    while (!msgQueue.empty()) {
        toHandle = msgQueue.front();
        switch (toHandle.eventCode) {
        case WM_CLOSE:
            Core::Engine::requestShutDown();
            break;
        }
        msgQueue.pop();
    }
}

void WinWindow::minimizeWindow() {
    ShowWindow(myHandle, SW_MINIMIZE);
}

void WinWindow::shutDown() {
    DestroyWindow(myHandle);
    myHandle = nullptr;
    UnregisterClassW(defaultClassName.c_str(), moduleInstance);
}

void WinWindow::startShutDown() {
    shouldQueue = false;
    EnableWindow(myHandle, false);
    stopService();
}

void Display::Windows::WinWindow::construct() {
    createWindow();
}

WinWindow::winEventReturn_t __stdcall WinWindow::QueueEvent(windowHandle handle, uint32 eventCode, winEventCode_t codesOrHandles, winEventPointer_t pointer)
{
    if (eventCode == WM_NCCREATE) { // handle create and other pre data init
        const CREATESTRUCTW* creationData =
            reinterpret_cast<const CREATESTRUCTW*>(pointer);

        SetWindowLongPtrW(handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(creationData->lpCreateParams));
    }
    else if (eventCode == WM_NCDESTROY) {
        SetWindowLongPtrW(handle, GWLP_USERDATA, 0);
    }
    else if (eventCode == WM_GETMINMAXINFO) {
        // Use default min and max
    }
    else { // otherwise treat missing data as an error.
        SWindowAdditionalData* engineWindowData = reinterpret_cast<SWindowAdditionalData*>(GetWindowLongPtrW(handle, GWLP_USERDATA));
        if (!engineWindowData) {
            ConsoleIO::log("Could not get the engine window service from the window handle.", ConsoleIO::ELogType::ERROR_HIGH);
            return DefWindowProcW(handle, eventCode, codesOrHandles, pointer);
        }
        WinWindow* engineWindowObject = engineWindowData->selfPtr;
        if (!engineWindowObject || !engineWindowObject->shouldQueue) {
            if (!engineWindowObject) ConsoleIO::log("The engine window service has already been destroyed. No longer queueing windows messages!", ConsoleIO::ELogType::WARNING_HIGH);
            return DefWindowProcW(handle, eventCode, codesOrHandles, pointer);
        }
        SQueuedWinMessage toPush;
        toPush.eventCode = eventCode;
        toPush.codesOrHandles = codesOrHandles;
        toPush.pointer = pointer;
        if (eventCode == WM_CLOSE) { // defer any remaining events the engine wishes to handle
            engineWindowObject->msgQueue.push(toPush);
            return 0;
        }
    } // otherwise let windows handle it.

    return DefWindowProcW(handle, eventCode, codesOrHandles, pointer);
}

const Display::Windows::WinWindow::windowHandle Display::Windows::WinWindow::GetWindowHandle()
{
    return myHandle;
}
