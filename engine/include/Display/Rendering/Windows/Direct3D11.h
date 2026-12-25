#pragma once

#include "Core/servicing.h"
#include "Core/flagSet.h"
#include "Core/math.h"
#include "Display/Rendering/geometry.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

namespace Display {
	namespace Rendering {
		namespace Windows {
			class Direct3D11Renderer : public Core::Service {
			public:
				enum class ERendererRenderMode {
					Beg,
					solidBGFillTest,
					renderSingleTriangleTest,
					Unknown
				};

				using GPUResourceAllocator = ID3D11Device;
				using GPUCommandDispatcher = ID3D11DeviceContext;
				using GPUFramePresenter = IDXGISwapChain1;
				using GPURenderTargetAccessor = ID3D11RenderTargetView;
				using GPUDeviceInfoAccessor = IDXGIAdapter;
				using GPUDeviceManager = IDXGIDevice;
				using GPUDeviceFactory = IDXGIFactory2;
				using GPUTexture2D = ID3D11Texture2D;

				enum class ERenderingBackend {
					Hardware = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_HARDWARE,
					CPUFaster = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_WARP,
					CPUSlow = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_REFERENCE,
					CPUCustom = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_SOFTWARE,
					NonRendering = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_NULL,
					Custom = D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_UNKNOWN
				};

				struct GPUFramePresenterAntiAliasSettings {
					uint32 sampleCount;
					uint32 sampleQualityLevel;

					DXGI_SAMPLE_DESC  toNative() const {
						return DXGI_SAMPLE_DESC{
							.Count = sampleCount,
							.Quality = sampleQualityLevel
						};
					}
				};

				FlagSetEnum(EPresenterBufferUsageFlags, renderTargetOutput, shaderInput, unorderedAccess);

				enum class EPresenterScaleMethod {
					scaleToFill = DXGI_SCALING::DXGI_SCALING_STRETCH, // Scales to fill all space
					noScaling = DXGI_SCALING::DXGI_SCALING_NONE, // Does not scale and will render what there is to render, aligned with an edge specifed by the window
					scaleToFit = DXGI_SCALING::DXGI_SCALING_ASPECT_RATIO_STRETCH // Scale to fit preserving aspect ratio, any remaining blank space will be filled with black.
				};

				enum class EOnPresenterSwapAction {
					createCopyNonPerserving = DXGI_SWAP_EFFECT::DXGI_SWAP_EFFECT_DISCARD,
					createCopyPreserve = DXGI_SWAP_EFFECT::DXGI_SWAP_EFFECT_SEQUENTIAL,
					shareBufferPreserve = DXGI_SWAP_EFFECT::DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL,
					shareBufferNonPerserving = DXGI_SWAP_EFFECT::DXGI_SWAP_EFFECT_FLIP_DISCARD
				};

				enum class EPresenterAlphaHandlingType {
					unspecified = DXGI_ALPHA_MODE::DXGI_ALPHA_MODE_UNSPECIFIED,
					engineComputed = DXGI_ALPHA_MODE::DXGI_ALPHA_MODE_PREMULTIPLIED,
					uncomputed = DXGI_ALPHA_MODE::DXGI_ALPHA_MODE_STRAIGHT,
					ignore = DXGI_ALPHA_MODE::DXGI_ALPHA_MODE_IGNORE
				};

				FlagSetEnum(EPresenterFlag, doNotAutoRotate, enableDisplayModeChange, enableGDILegacyRendering, requireContentProction, restrictSharedResourceAccess, restrictScreenCaptureAndRemoteViews, enableCPUGPUSync, isOverlay, enableFullScreen, enableYUVColorFormat, requireHardwareProtection, allowScreenTearing, restrictToVR/*, ignoreColorSettings //Intellisense can't find this member?*/);

				struct GPUFramePresenterSettings {
					uint32 width; // Frame resolution - 0 to get res from screen.
					uint32 height; // Frame resolution - 0 to get res from screen.
					DXGI_FORMAT format; // Fairly self explanitory it is a enumeration that describes what format a pixel is represented with, this enum has over a 100 entries and is not worth renaming. https://learn.microsoft.com/en-us/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format
					bool isStereo; // I don't know what stereo is in this case, but from the looks of things I can probably leave this false
					GPUFramePresenterAntiAliasSettings antiAliasSettings;
					Core::FlagSet<EPresenterBufferUsageFlags> bufferUsageFlags;
					uint32 bufferCount;
					EPresenterScaleMethod scaling;
					EOnPresenterSwapAction swapAction;
					EPresenterAlphaHandlingType alphaMode;
					Core::FlagSet<EPresenterFlag> flags;


					DXGI_SWAP_CHAIN_DESC1  toNative() const {
						DXGI_USAGE translatedBufferUsageFlags = 0;
						if (bufferUsageFlags.hasFlag(EPresenterBufferUsageFlags::renderTargetOutput)) translatedBufferUsageFlags |= DXGI_USAGE_RENDER_TARGET_OUTPUT;
						if (bufferUsageFlags.hasFlag(EPresenterBufferUsageFlags::shaderInput)) translatedBufferUsageFlags |= DXGI_USAGE_SHADER_INPUT;
						if (bufferUsageFlags.hasFlag(EPresenterBufferUsageFlags::unorderedAccess)) translatedBufferUsageFlags |= DXGI_USAGE_UNORDERED_ACCESS;

						uint32 translatedFlags = 0;
						if (flags.hasFlag(EPresenterFlag::allowScreenTearing)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
						if (flags.hasFlag(EPresenterFlag::doNotAutoRotate)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_NONPREROTATED;
						if (flags.hasFlag(EPresenterFlag::enableCPUGPUSync)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
						if (flags.hasFlag(EPresenterFlag::enableDisplayModeChange)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
						if (flags.hasFlag(EPresenterFlag::enableFullScreen)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_FULLSCREEN_VIDEO;
						if (flags.hasFlag(EPresenterFlag::enableGDILegacyRendering)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_GDI_COMPATIBLE;
						if (flags.hasFlag(EPresenterFlag::enableYUVColorFormat)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_YUV_VIDEO;
						//if (flags.hasFlag(EPresenterFlag::ignoreColorSettings)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_USE_DEFAULT_COLOR_SPACE; intellisense can't find this member?
						if (flags.hasFlag(EPresenterFlag::isOverlay)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_FOREGROUND_LAYER;
						if (flags.hasFlag(EPresenterFlag::requireContentProction)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_RESTRICTED_CONTENT;
						if (flags.hasFlag(EPresenterFlag::requireHardwareProtection)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_HW_PROTECTED;
						if (flags.hasFlag(EPresenterFlag::restrictSharedResourceAccess)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_RESTRICT_SHARED_RESOURCE_DRIVER;
						if (flags.hasFlag(EPresenterFlag::restrictScreenCaptureAndRemoteViews)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_DISPLAY_ONLY;
						if (flags.hasFlag(EPresenterFlag::restrictToVR)) translatedFlags |= DXGI_SWAP_CHAIN_FLAG::DXGI_SWAP_CHAIN_FLAG_RESTRICTED_TO_ALL_HOLOGRAPHIC_DISPLAYS;

						return DXGI_SWAP_CHAIN_DESC1{
							.Width = width,
							.Height = height,
							.Format = format,
							.Stereo = isStereo,
							.SampleDesc = antiAliasSettings.toNative(),
							.BufferUsage = translatedBufferUsageFlags,
							.BufferCount = bufferCount,
							.Scaling = (DXGI_SCALING)scaling,
							.SwapEffect = (DXGI_SWAP_EFFECT)swapAction,
							.AlphaMode = (DXGI_ALPHA_MODE)alphaMode,
							.Flags = (uint32)translatedFlags
						};
					}
				};

				struct GPUFramePresenterFullScreenSettings { //TODO translate this
					DXGI_RATIONAL            RefreshRate;
					DXGI_MODE_SCANLINE_ORDER ScanlineOrdering;
					DXGI_MODE_SCALING        Scaling;
					BOOL                     Windowed;

					DXGI_SWAP_CHAIN_FULLSCREEN_DESC toNative() const {
						return DXGI_SWAP_CHAIN_FULLSCREEN_DESC{
							.RefreshRate = RefreshRate,
							.ScanlineOrdering = ScanlineOrdering,
							.Scaling = Scaling,
							.Windowed = Windowed
						};
					}
				};

				enum class EResourceAllocatorFlags {
					SingleThreadOptimized = D3D11_CREATE_DEVICE_SINGLETHREADED,
					DebugEnabled = D3D11_CREATE_DEVICE_DEBUG,
					PreventThreadOptimizations = D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS,
					BGRAColors = D3D11_CREATE_DEVICE_BGRA_SUPPORT,
					DebugShadersEnabled = D3D11_CREATE_DEVICE_DEBUGGABLE,
					PreventExternalSettingsModification = D3D11_CREATE_DEVICE_PREVENT_ALTERING_LAYER_SETTINGS_FROM_REGISTRY,
					DisableTimeOuts = D3D11_CREATE_DEVICE_DISABLE_GPU_TIMEOUT,
				};

				template <typename T>
				using GPUSmartPointer = Microsoft::WRL::ComPtr<T>;

				Direct3D11Renderer();
			protected:
				void performService() override;
				void registerCommands() override;
				void shutDown() override;
				void startShutDown() override;
				void construct() override;
			private:
				void allocate();
				void deallocate();

				GPUSmartPointer<GPUResourceAllocator> allocator;
				GPUSmartPointer<GPUCommandDispatcher> dispatcher;
				GPUSmartPointer<GPUFramePresenter> presenter;
				GPUSmartPointer<GPURenderTargetAccessor> renderTarget;
				GPUSmartPointer<GPUDeviceInfoAccessor> deviceInfo;
				GPUSmartPointer<GPUDeviceManager> deviceManager;
				GPUSmartPointer<GPUDeviceFactory> deviceFactory;
				D3D_FEATURE_LEVEL selectedFeatureLevel;
				D3D11_VIEWPORT viewPort{
					.TopLeftX = 0.0f,
					.TopLeftY = 0.0f,
					.Width = 0.0f,
					.Height = 0.0f,
					.MinDepth = 0.0f,
					.MaxDepth = 1.0f
				};

				ERendererRenderMode curMode = ERendererRenderMode::solidBGFillTest;

				// solidBGFillTestVars
				Core::Math::SRGBA solidBGFillTestColor = Core::Math::LinearColor::Black;

				// renderSingleTriangleTestVars
				static inline GPUSmartPointer<ID3D11VertexShader> vertShader = nullptr;
				static inline GPUSmartPointer<ID3D11PixelShader> colorShader = nullptr;
				static inline GPUSmartPointer<ID3D11InputLayout> vertexInputLayout = nullptr;
				static inline GPUSmartPointer<ID3D11Buffer> vertexBuffer = nullptr;
				static inline Geometery::CPUVertex triVerts[3] = {
					{
						.location{ -0.5f, -0.5f, 0.5f },
						.color{ 1.0f, 0.0f, 0.0f, 1.0f }
					},
					{
						.location{ 0.0f, 0.5f, 0.5f },
						.color{ 0.0f, 1.0f, 0.0f, 1.0f }
					},
					{
						.location{ 0.5f, -0.5f, 0.5f },
						.color{ 0.0f, 0.0f, 1.0f, 1.0f }
					}
				};
				void updateGPUFromCPUTriVerts();
			};
		}
	}
}