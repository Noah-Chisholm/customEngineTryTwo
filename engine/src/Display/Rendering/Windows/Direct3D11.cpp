#include "Display/Rendering/Windows/Direct3D11.h"
#include "Display/Windows/winWindow.h"
#include "Core/stringID.h"
#include "ConsoleIO/commands.h"
#include "ConsoleIO/console.h"

#include <format>
#include <stdexcept>
#include <iterator>
#include <comdef.h>

Display::Rendering::Windows::Direct3D11Renderer::Direct3D11Renderer() {}

void Display::Rendering::Windows::Direct3D11Renderer::performService() { // populate and clear buffers, enqueue GPU commands
    HRESULT result;
    switch (curMode)
    {
    case Display::Rendering::Windows::Direct3D11Renderer::ERendererRenderMode::solidBGFillTest: {
        float colorArr[] = { solidBGFillTestColor.r(), solidBGFillTestColor.g(), solidBGFillTestColor.b(), solidBGFillTestColor.a()};
        dispatcher->ClearRenderTargetView(renderTarget.Get(), colorArr);
        break;
    }
    default:
        break;
    }

    if (FAILED(result = presenter->Present(0, 0))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to present the next frame. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }
    
}

void Display::Rendering::Windows::Direct3D11Renderer::registerCommands() { // I will be using commands to run rendering tests
	// Draw triangle (x1, y1, x2, y2, x3, y3) normalized input between 0 and 1
	// Set background color (colorEnum)
	// Later spawn cube (x, y, z, sx, sy, sz, rx, ry, rz, colorEnum) print id
	// After manipulate cube (id, x, y, z, sx, sy, sz, rx, ry, rz, colorEnum)
    ENUM_OPTIONS(renderModesStr, "solidBGFillTest");
    ConsoleIO::Command::SCommand switchRenderModeCommand{
        .base = "switchRendererMode",
        .desc = "Switches the current rendering test mode.",
        .params = {
            ConsoleIO::Command::SCommandParam {
                .name = "mode",
                .desc = "Rendering test mode.",
                .type = ConsoleIO::Command::EDataType::ENUM,
                .optional = false,
                .listable = false,
                .enumOptions = renderModesStr
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE {
            ERendererRenderMode newMode = ERendererRenderMode::Unknown;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "mode") newMode = static_cast<ERendererRenderMode>(ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::ENUM>(arg) + 1);
            }

            uint64 newModeVal = static_cast<uint64>(newMode);
            if (newModeVal < static_cast<uint64>(ERendererRenderMode::Beg) || newModeVal >= static_cast<uint64>(ERendererRenderMode::Unknown)) {
                ConsoleIO::log("Could not find a matching mode!", ConsoleIO::ELogType::ERROR_LOW);
            }
            else {
                curMode = newMode;
            }
        }
    };
    ConsoleIO::Console::registerCommand(switchRenderModeCommand);

    ConsoleIO::Command::SCommand setColorForsolidBGFillTestCommand{
        .base = "setSolidBGFillTestColor",
        .desc = "Sets the color for the solidBGFillTest, uses a linear RGB color, normalized to between 0.0 and 1.0 inclusive.",
        .params = {
            ConsoleIO::Command::SCommandParam {
                .name = "colorR",
                .desc = "The red channel of the new color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam {
                .name = "colorG",
                .desc = "The green channel of the new color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam {
                .name = "colorB",
                .desc = "The blue channel of the new color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "colorR") r = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorG") g = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorB") b = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            solidBGFillTestColor = Core::Math::SRGBA(r, g, b, 1.0f);
        }
    };
    ConsoleIO::Console::registerCommand(setColorForsolidBGFillTestCommand);
}

void Display::Rendering::Windows::Direct3D11Renderer::shutDown() { // Deallocate everything
    deallocate();
}

void Display::Rendering::Windows::Direct3D11Renderer::startShutDown() { // Stop processing, clear the GPU queue, etc...
    stopService();
}

void Display::Rendering::Windows::Direct3D11Renderer::construct() {
    allocate();
}

void Display::Rendering::Windows::Direct3D11Renderer::allocate() { // allocate everything???
    Core::FlagSet<EResourceAllocatorFlags> flags({ EResourceAllocatorFlags::SingleThreadOptimized, EResourceAllocatorFlags::DebugEnabled });
    const D3D_FEATURE_LEVEL requestedLevels[] = { // Other than variable casing differences fairly understandable surprisingly
        D3D_FEATURE_LEVEL::D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL::D3D_FEATURE_LEVEL_11_0
    };

    HRESULT result;

    if (FAILED(result = D3D11CreateDevice(
        nullptr, // IDXGIAdapter * pAdapter - I want to considering using this but apparently I can leave it nullptr and it will be auto detected so I'll leave it like that for now.
        (D3D_DRIVER_TYPE) ERenderingBackend::Hardware,
        NULL,
        flags.getRawValue(),
        requestedLevels,
        (uint32) std::size(requestedLevels),
        D3D11_SDK_VERSION,
        &allocator,
        &selectedFeatureLevel,
        &dispatcher
    ))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Could not create Direct3D allocator and dispatcher. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    if (FAILED(result = allocator.As(&deviceManager))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to get the device manager. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    if (FAILED(result = deviceManager->GetAdapter(&deviceInfo))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to get the device information. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    if (FAILED(result = deviceInfo->GetParent(IID_PPV_ARGS(&deviceFactory)))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to get the device information. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    Display::Windows::WinWindow* window = Display::Windows::WinWindow::getServiceByID<Display::Windows::WinWindow>(Core::StringID("Main Window"));
    if (!window) {
        throw std::runtime_error("Could not get Window service using id \"Main Window\"!");
    }

    GPUFramePresenterSettings settings{};
    settings.width = 0;
    settings.height = 0;
    settings.format = DXGI_FORMAT_R8G8B8A8_UNORM;
    settings.isStereo = false;
    settings.antiAliasSettings = { .sampleCount = 1, .sampleQualityLevel = 0 };
    settings.bufferUsageFlags = Core::FlagSet<EPresenterBufferUsageFlags>({ EPresenterBufferUsageFlags::renderTargetOutput });
    settings.bufferCount = 2;
    settings.scaling = EPresenterScaleMethod::scaleToFill;
    settings.swapAction = EOnPresenterSwapAction::shareBufferNonPerserving;
    settings.alphaMode = EPresenterAlphaHandlingType::ignore;
    settings.flags = Core::FlagSet<EPresenterFlag>({});
    const DXGI_SWAP_CHAIN_DESC1 translatedSettings = settings.toNative();

    if (FAILED(result = deviceFactory->CreateSwapChainForHwnd(allocator.Get(), window->GetWindowHandle(), &translatedSettings, nullptr, nullptr, &presenter))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to create the swap chain. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    GPUSmartPointer<GPUTexture2D> buf;
    if (FAILED(result = presenter->GetBuffer(0, IID_PPV_ARGS(&buf)))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to get the buffer from the swap chain. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }

    D3D11_RENDER_TARGET_VIEW_DESC viewDesc{
        .Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,
        .ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D,
        .Texture2D = {
            .MipSlice = 0
        }
    };

    if (FAILED(result = allocator->CreateRenderTargetView(buf.Get(), &viewDesc, &renderTarget))) {
        _com_error e(result);
        throw std::runtime_error(std::format("Failed to create the view of the buffer from the swap chain. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
    }
    

}

void Display::Rendering::Windows::Direct3D11Renderer::deallocate() {
    if (dispatcher) dispatcher->ClearState();

    renderTarget.Reset();
    presenter.Reset();

    if (dispatcher) dispatcher->Flush();

    deviceFactory.Reset();
    deviceInfo.Reset();
    deviceManager.Reset();

    dispatcher.Reset();
    allocator.Reset();
}
