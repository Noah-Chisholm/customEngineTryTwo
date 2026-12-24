#pragma once

#include "Display/window.h"
#include "Core/flagSet.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <string>
#include <queue>

namespace Display {
    namespace Windows {
        class WinWindow : public Display::Window {
        public:
            FlagSetEnum(TemplateStyle, AlignClientToByteBounds_CompletenessExposure, AlignWindowToByteBounds_CompletenessExposure, InstancesShareDeviceContext_CompletenessExposure, WindowsHandlesDoubleClick,
                EnableDropShadow_CompletenessExposure, ApplicationGlobalClass_CompletenessExposure, InvalidatePaintOnWidthChange_CompletenessExposure, InvalidatePaintOnHeightChange_CompletenessExposure,
                DisableTitleBarClose, PrivateWindowDeviceContext, AllowDrawOverParent, PreventInvalidationOfBackgroundWindows_CompletenessExposure);

            FlagSetEnum(WindowInstanceStyleExtended,
                AcceptFileDrops,
                ForceTaskbarEntry,
                RecessedBorder_CompletenessExposure,
                DoubleBufferChildWindows_CompletenessExposure,
                EnableContextHelp_CompletenessExposure,
                EnableChildControlNavigation_CompletenessExposure,
                DoubleBorder_CompletenessExposure,
                EnableLayeredWindow,
                RightToLeftLayout_CompletenessExposure,
                LeftSideScrollBar_CompletenessExposure,
                MultipleDocumentInterfaceChild_CompletenessExposure,
                PreventAutomaticActivation,
                PreventChildLayoutInheritance_CompletenessExposure,
                SuppressParentNotifications_CompletenessExposure,
                DisableRedirectionSurface,
                OverlappedWindow_CompletenessExposure,
                PaletteWindow_CompletenessExposure,
                RightAligned_CompletenessExposure,
                RightToLeftReading_CompletenessExposure,
                NonInteractive3DBorder_CompletenessExposure,
                ToolWindow,
                AlwaysOnTop,
                PaintAfterUnderlyingSiblings_CompletenessExposure,
                RaisedBorder_CompletenessExposure
            );

            FlagSetEnum(WindowInstanceStyle,
                ThinBorder,
                TitleBar,
                ChildWindow,
                ExcludeChildAreasFromPainting_CompletenessExposure,
                ExcludeSiblingAreasFromPainting_CompletenessExposure,
                InitiallyDisabled,
                DialogBorder_CompletenessExposure,
                StartControlGroup_CompletenessExposure,
                HorizontalScrollBar_CompletenessExposure,
                InitiallyMaximized,
                EnableMaximizeButton,
                InitiallyMinimized,
                EnableMinimizeButton,
                StandardDesktopWindow,
                PopupWindow,
                DecoratedPopupWindow,
                EnableWindowSystemMenu,
                EnableTabNavigation_CompletenessExposure,
                ResizableBorder,
                InitiallyVisible,
                VerticalScrollBar_CompletenessExposure
            );

            using WindowsEventCallback = WNDPROC;
            using HandleToExecutable = HINSTANCE;
            using winIconResourceHandle = HICON;
            using winCursorResourceHandle = HCURSOR;
            using winBrushResourceHandle = HBRUSH;
            using constWString = LPCWSTR;
            struct WindowTemplate {
                Core::FlagSet<TemplateStyle> style{};
                WindowsEventCallback eventHandlerCallback = nullptr;
                int32 extraTemplateBytes = 0; // Single for this Template
                int32 extraInstanceBytes = 0; // Multiple once for each instance of this template
                HandleToExecutable moduleInstance{};
                winIconResourceHandle icon{};
                winCursorResourceHandle cursor{};
                winBrushResourceHandle backgroundBrush{};
                constWString menuName{};
                constWString className{};

                WNDCLASSW toNative() const {
                    uint32 translatedStyle = 0;
                    if (style.hasFlag(TemplateStyle::AlignClientToByteBounds_CompletenessExposure)) translatedStyle |= CS_BYTEALIGNCLIENT;
                    if (style.hasFlag(TemplateStyle::AlignWindowToByteBounds_CompletenessExposure)) translatedStyle |= CS_BYTEALIGNWINDOW;
                    if (style.hasFlag(TemplateStyle::InstancesShareDeviceContext_CompletenessExposure)) translatedStyle |= CS_CLASSDC;
                    if (style.hasFlag(TemplateStyle::WindowsHandlesDoubleClick)) translatedStyle |= CS_DBLCLKS;
                    if (style.hasFlag(TemplateStyle::EnableDropShadow_CompletenessExposure)) translatedStyle |= CS_DROPSHADOW;
                    if (style.hasFlag(TemplateStyle::ApplicationGlobalClass_CompletenessExposure)) translatedStyle |= CS_GLOBALCLASS;
                    if (style.hasFlag(TemplateStyle::InvalidatePaintOnWidthChange_CompletenessExposure)) translatedStyle |= CS_HREDRAW;
                    if (style.hasFlag(TemplateStyle::InvalidatePaintOnHeightChange_CompletenessExposure)) translatedStyle |= CS_VREDRAW;
                    if (style.hasFlag(TemplateStyle::DisableTitleBarClose)) translatedStyle |= CS_NOCLOSE;
                    if (style.hasFlag(TemplateStyle::PrivateWindowDeviceContext)) translatedStyle |= CS_OWNDC;
                    if (style.hasFlag(TemplateStyle::AllowDrawOverParent)) translatedStyle |= CS_PARENTDC;
                    if (style.hasFlag(TemplateStyle::PreventInvalidationOfBackgroundWindows_CompletenessExposure)) translatedStyle |= CS_SAVEBITS;
                    return WNDCLASSW{
                        .style = translatedStyle,
                        .lpfnWndProc = eventHandlerCallback,
                        .cbClsExtra = extraTemplateBytes,
                        .cbWndExtra = extraInstanceBytes,
                        .hInstance = moduleInstance,
                        .hIcon = icon,
                        .hCursor = cursor,
                        .hbrBackground = backgroundBrush,
                        .lpszMenuName = menuName,
                        .lpszClassName = className
                    };
                }
            };

            WinWindow();

            WinWindow(const WinWindow&) = delete;
            WinWindow& operator=(const WinWindow&) = delete;

            WinWindow(WinWindow&&) = delete;
            WinWindow& operator=(WinWindow&&) = delete;

            using windowHandle = HWND;
            const windowHandle GetWindowHandle();
        protected:
            virtual void createWindow() override;
            virtual void showWindow() override;
            virtual void handleEvents() override;
            virtual void minimizeWindow() override;
            void shutDown() override;
            void startShutDown() override;
            void construct() override;
        private:
            using winEventCode_t = WPARAM;
            using winEventPointer_t = LPARAM;
            using winEventReturn_t = LRESULT;

            struct SQueuedWinMessage {
                uint32 eventCode;
                winEventCode_t codesOrHandles;
                winEventPointer_t pointer;
            };

            struct SWindowAdditionalData {
                WinWindow* selfPtr;
            };

            std::queue<SQueuedWinMessage> msgQueue;

            static winEventReturn_t __stdcall QueueEvent(windowHandle handle, uint32 eventCode, winEventCode_t codesOrHandles, winEventPointer_t pointer);
            static inline const HandleToExecutable moduleInstance = GetModuleHandleW(NULL);

            const std::wstring defaultClassName = std::wstring(applicationName.begin(), applicationName.end()) + L"_CLASS";
            const std::wstring applicationNameW = std::wstring(applicationName.begin(), applicationName.end());
            windowHandle myHandle = nullptr;
            SWindowAdditionalData additionalData{};
            bool shouldQueue = false;
        };
    }
}