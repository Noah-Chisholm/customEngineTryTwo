#include "Display/Rendering/Windows/Direct3D11.h"
#include "Display/Windows/winWindow.h"
#include "Core/stringID.h"
#include "ConsoleIO/commands.h"
#include "ConsoleIO/console.h"
#include "Display/Rendering/geometry.h"

#include <format>
#include <stdexcept>
#include <iterator>
#include <comdef.h>
#include <d3dcompiler.h>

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
    case ERendererRenderMode::renderSingleTriangleTest: {
        dispatcher->OMSetRenderTargets(1, renderTarget.GetAddressOf(), nullptr);

        GPUSmartPointer<ID3D11Resource> resource;
        renderTarget->GetResource(&resource);

        GPUSmartPointer<ID3D11Texture2D> texture;
        if (FAILED(result = resource.As(&texture))) {
            _com_error e(result);
            throw std::runtime_error(std::format("Failed to get texture from the render target. Error (0x{:08X}):\n {}", result, e.ErrorMessage()));
        }
        
        D3D11_TEXTURE2D_DESC desc;
        texture->GetDesc(&desc);

        dispatcher->RSSetViewports(1, &viewPort);
        dispatcher->IASetInputLayout(vertexInputLayout.Get());

        dispatcher->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        dispatcher->VSSetShader(vertShader.Get(), nullptr, 0);
        dispatcher->PSSetShader(colorShader.Get(), nullptr, 0);
        ID3D11Buffer* const buffers[]{ vertexBuffer.Get() };
        const UINT stride = sizeof(Geometery::GPUVertex);
        const UINT offset = 0;

        dispatcher->IASetVertexBuffers(0, 1, buffers, &stride, &offset);
        Core::Math::SRGBA bgColor = Core::Math::SRGBA::average({ triVerts[0].color, triVerts[1].color, triVerts[2].color });
        bgColor.invert();
        float colorArr[] = { bgColor.r(), bgColor.g(), bgColor.b(), bgColor.a() };
        dispatcher->ClearRenderTargetView(renderTarget.Get(), colorArr);
        dispatcher->Draw(3, 0);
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
    ENUM_OPTIONS(renderModesStr, "solidBGFillTest", "renderSingleTriangleTest");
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
            if (newModeVal <= static_cast<uint64>(ERendererRenderMode::Beg) || newModeVal >= static_cast<uint64>(ERendererRenderMode::Unknown)) {
                ConsoleIO::log("Could not find a matching mode!", ConsoleIO::ELogType::ERROR_LOW);
            }
            else {
                curMode = newMode;
                switch (curMode)
                {
                    break;
                case Display::Rendering::Windows::Direct3D11Renderer::ERendererRenderMode::renderSingleTriangleTest: {
                    static GPUSmartPointer<ID3DBlob> vertShaderBlob = nullptr;
                    static GPUSmartPointer<ID3DBlob> colorShaderBlob = nullptr;
                    GPUSmartPointer<ID3DBlob> errorBlob;
                    HRESULT result;
                    if (!vertShaderBlob) {
                        if (FAILED(result = D3DCompileFromFile(LR"(D:\projects\cplusplus\customEngineTryTwo\engine\engineAssets\solidColorTest.hlsl)", nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, vertShaderBlob.GetAddressOf(), errorBlob.ReleaseAndGetAddressOf()))) {
                            _com_error e(result);
                            throw std::runtime_error(std::format("Failed to compile VSMain from \"D:\\projects\\cplusplus\\customEngineTryTwo\\engine\\engineAssets\\solidColorTest.hlsl\". Error (0x{:08X}):\n{}\nCompile Errors:\n{}", result, e.ErrorMessage(), errorBlob ? static_cast<const char*>(errorBlob->GetBufferPointer()) : "No compiler diagnostics provided."));
                        }
                    }
                    if (!colorShaderBlob) {
                        if (FAILED(result = D3DCompileFromFile(LR"(D:\projects\cplusplus\customEngineTryTwo\engine\engineAssets\solidColorTest.hlsl)", nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, colorShaderBlob.GetAddressOf(), errorBlob.ReleaseAndGetAddressOf()))) {
                            _com_error e(result);
                            throw std::runtime_error(std::format("Failed to compile PSMain from \"D:\\projects\\cplusplus\\customEngineTryTwo\\engine\\engineAssets\\solidColorTest.hlsl\". Error (0x{:08X}):\n{}\nCompile Errors:\n{}", result, e.ErrorMessage(), errorBlob ? static_cast<const char*>(errorBlob->GetBufferPointer()) : "No compiler diagnostics provided."));
                        }
                    }
                    if (!vertShader) allocator->CreateVertexShader(vertShaderBlob->GetBufferPointer(), vertShaderBlob->GetBufferSize(), nullptr, vertShader.GetAddressOf());
                    if (!colorShader) allocator->CreatePixelShader(colorShaderBlob->GetBufferPointer(), colorShaderBlob->GetBufferSize(), nullptr, colorShader.GetAddressOf());
                    static const D3D11_INPUT_ELEMENT_DESC positionDesc{
                        .SemanticName = "POSITION",
                        .SemanticIndex = 0,
                        .Format = DXGI_FORMAT_R32G32B32_FLOAT,
                        .InputSlot = 0,
                        .AlignedByteOffset = offsetof(Geometery::GPUVertex, location),
                        .InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA,
                        .InstanceDataStepRate = 0
                    };

                    static const D3D11_INPUT_ELEMENT_DESC colorDesc{
                        .SemanticName = "COLOR",
                        .SemanticIndex = 0,
                        .Format = DXGI_FORMAT_R32G32B32A32_FLOAT,
                        .InputSlot = 0,
                        .AlignedByteOffset = offsetof(Geometery::GPUVertex, color),
                        .InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA,
                        .InstanceDataStepRate = 0
                    };

                    static const D3D11_INPUT_ELEMENT_DESC inputDescs[]{
                        positionDesc,
                        colorDesc
                    };

                    if (!vertexInputLayout) if (FAILED(allocator->CreateInputLayout(inputDescs, static_cast<UINT>(std::size(inputDescs)), vertShaderBlob->GetBufferPointer(), vertShaderBlob->GetBufferSize(), vertexInputLayout.GetAddressOf()))) {
                        _com_error e(result);
                        throw std::runtime_error(std::format("Failed to create input layout for position in GPUVertex. Error (0x{:08X}):\n{}", result, e.ErrorMessage()));
                    }

                    static const D3D11_BUFFER_DESC bufferDesc{
                        .ByteWidth = sizeof(Geometery::GPUVertex) * 3,
                        .Usage = D3D11_USAGE_DEFAULT,
                        .BindFlags = D3D11_BIND_VERTEX_BUFFER,
                        .CPUAccessFlags = 0,
                        .MiscFlags = 0,
                        .StructureByteStride = 0
                    };

                    Geometery::GPUVertex gpuVerts[3]{
                        triVerts[0].toGPU(),
                        triVerts[1].toGPU(),
                        triVerts[2].toGPU()
                    };

                    D3D11_SUBRESOURCE_DATA initialData{
                        .pSysMem = gpuVerts,
                        .SysMemPitch = 0,
                        .SysMemSlicePitch = 0
                    };

                    if (!vertexBuffer) if (FAILED(result = allocator->CreateBuffer(&bufferDesc, &initialData, vertexBuffer.GetAddressOf()))) {
                        _com_error e(result);
                        throw std::runtime_error(std::format("Failed to create vertex buffer for renderSingleTriangleTest. Error (0x{:08X}):\n{}", result, e.ErrorMessage()));
                    }
                    break;
                }
                case Display::Rendering::Windows::Direct3D11Renderer::ERendererRenderMode::Beg:
                case Display::Rendering::Windows::Direct3D11Renderer::ERendererRenderMode::Unknown:
                default:
                    ConsoleIO::log("Invalid mode slipped through validation!", ConsoleIO::ELogType::ERROR_LOW);
                    curMode = ERendererRenderMode::solidBGFillTest;
                case Display::Rendering::Windows::Direct3D11Renderer::ERendererRenderMode::solidBGFillTest:
                    // No set up needed for solidBGFillTest
                    break;
                }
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

    ConsoleIO::Command::SCommand setVertOneForRenderSingleTriangleTest{
        .base = "setVertOneForRenderSingleTriangleTest",
        .desc = "Sets the values for the first vertex of the render single triangle test the coords are normalized between -1.0 and 1.0 and the color channels are between 0 and 1.0 both are inclusive.",
        .params = {
            ConsoleIO::Command::SCommandParam{
                .name = "xPos",
                .desc = "The x screen position of the vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos",
                .desc = "The y screen position of the vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorR",
                .desc = "The red channel of the new vertex color. Default 1.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorG",
                .desc = "The green channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorB",
                .desc = "The blue channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE{
            float r = 1.0f;
            float g = 0.0f;
            float b = 0.0f;
            float x = -0.5f;
            float y = -0.5f;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "colorR") r = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorG") g = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorB") b = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos") x = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos") y = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            x = std::clamp(x, -1.0f, 1.0f);
            y = std::clamp(y, -1.0f, 1.0f);
            triVerts[0].color = Core::Math::SRGBA(r, g, b, 1.0f);
            triVerts[0].location = Core::Math::SVector3F(x, y, triVerts[0].location.z);
            updateGPUFromCPUTriVerts();
        }
    };
    ConsoleIO::Console::registerCommand(setVertOneForRenderSingleTriangleTest);

    ConsoleIO::Command::SCommand setVertTwoForRenderSingleTriangleTest{
        .base = "setVertTwoForRenderSingleTriangleTest",
        .desc = "Sets the values for the second vertex of the render single triangle test the coords are normalized between -1.0 and 1.0 and the color channels are between 0 and 1.0 both are inclusive.",
        .params = {
            ConsoleIO::Command::SCommandParam{
                .name = "xPos",
                .desc = "The x screen position of the vertex. Default 0.0",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos",
                .desc = "The y screen position of the vertex. Default 0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorR",
                .desc = "The red channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorG",
                .desc = "The green channel of the new vertex color. Default 1.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorB",
                .desc = "The blue channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE{
            float r = 0.0f;
            float g = 1.0f;
            float b = 0.0f;
            float x = 0.0f;
            float y = 0.5f;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "colorR") r = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorG") g = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorB") b = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos") x = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos") y = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            x = std::clamp(x, -1.0f, 1.0f);
            y = std::clamp(y, -1.0f, 1.0f);
            triVerts[1].color = Core::Math::SRGBA(r, g, b, 1.0f);
            triVerts[1].location = Core::Math::SVector3F(x, y, triVerts[1].location.z);
            updateGPUFromCPUTriVerts();
        }
    };
    ConsoleIO::Console::registerCommand(setVertTwoForRenderSingleTriangleTest);

    ConsoleIO::Command::SCommand setVertThreeForRenderSingleTriangleTest{
        .base = "setVertThreeForRenderSingleTriangleTest",
        .desc = "Sets the values for the third vertex of the render single triangle test the coords are normalized between -1.0 and 1.0 and the color channels are between 0 and 1.0 both are inclusive.",
        .params = {
            ConsoleIO::Command::SCommandParam{
                .name = "xPos",
                .desc = "The x screen position of the vertex. Default 0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos",
                .desc = "The y screen position of the vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorR",
                .desc = "The red channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorG",
                .desc = "The green channel of the new vertex color. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorB",
                .desc = "The blue channel of the new vertex color. Default 1.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE{
            float r = 0.0f;
            float g = 0.0f;
            float b = 1.0f;
            float x = 0.5f;
            float y = -0.5f;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "colorR") r = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorG") g = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorB") b = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos") x = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos") y = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            x = std::clamp(x, -1.0f, 1.0f);
            y = std::clamp(y, -1.0f, 1.0f);
            triVerts[2].color = Core::Math::SRGBA(r, g, b, 1.0f);
            triVerts[2].location = Core::Math::SVector3F(x, y, triVerts[2].location.z);
            updateGPUFromCPUTriVerts();
        }
    };
    ConsoleIO::Console::registerCommand(setVertThreeForRenderSingleTriangleTest);

    ConsoleIO::Command::SCommand setAllVertsForRenderSingleTriangleTest{
        .base = "setAllVertsForRenderSingleTriangleTest",
        .desc = "Sets the values for all of the verticies of the render single triangle test the coords are normalized between -1.0 and 1.0 and the color channels are between 0 and 1.0 both are inclusive.",
        .params = {
            ConsoleIO::Command::SCommandParam{
                .name = "xPos1",
                .desc = "The x screen position of the first vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos1",
                .desc = "The y screen position of the first vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "xPos2",
                .desc = "The x screen position of the second vertex. Default 0.0",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos2",
                .desc = "The y screen position of the second vertex. Default 0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "xPos3",
                .desc = "The x screen position of the third vertex. Default 0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "yPos3",
                .desc = "The y screen position of the third vertex. Default -0.5",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorR",
                .desc = "The red channel of the new color for all verticies. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorG",
                .desc = "The green channel of the new color for all verticies. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            },
            ConsoleIO::Command::SCommandParam{
                .name = "colorB",
                .desc = "The blue channel of the new color for all verticies. Default 0.0f",
                .type = ConsoleIO::Command::EDataType::FLOAT,
                .optional = true,
                .listable = false,
            }
        },
        .toCall = COMMAND_CALLBACK_SIGNATURE{
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            float x1 = -0.5f;
            float y1 = -0.5f;
            float x2 = 0.0f;
            float y2 = 0.5f;
            float x3 = 0.5f;
            float y3 = -0.5f;
            for (const ConsoleIO::Command::SCommandArgument& arg : params) {
                if (arg.name == "colorR") r = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorG") g = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "colorB") b = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos1") x1 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos1") y1 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos2") x2 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos2") y2 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "xPos3") x3 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
                if (arg.name == "yPos3") y3 = ConsoleIO::Command::unpackCommandArgument<ConsoleIO::Command::EDataType::FLOAT>(arg);
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            x1 = std::clamp(x1, -1.0f, 1.0f);
            y1 = std::clamp(y1, -1.0f, 1.0f);
            x2 = std::clamp(x2, -1.0f, 1.0f);
            y2 = std::clamp(y2, -1.0f, 1.0f);
            x3 = std::clamp(x3, -1.0f, 1.0f);
            y3 = std::clamp(y3, -1.0f, 1.0f);
            Core::Math::SRGBA color(r, g, b, 1.0f);
            triVerts[0].color = color;
            triVerts[1].color = color;
            triVerts[2].color = color;
            triVerts[0].location = Core::Math::SVector3F(x1, y1, triVerts[0].location.z);
            triVerts[1].location = Core::Math::SVector3F(x2, y2, triVerts[1].location.z);
            triVerts[2].location = Core::Math::SVector3F(x3, y3, triVerts[2].location.z);
            updateGPUFromCPUTriVerts();
        }
    };
    ConsoleIO::Console::registerCommand(setAllVertsForRenderSingleTriangleTest);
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

    D3D11_TEXTURE2D_DESC desc{};
    buf->GetDesc(&desc);

    viewPort.Width = static_cast<float>(desc.Width);
    viewPort.Height = static_cast<float>(desc.Height);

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

void Display::Rendering::Windows::Direct3D11Renderer::updateGPUFromCPUTriVerts() {
    Geometery::GPUVertex gpuVerts[3]{
        triVerts[0].toGPU(),
        triVerts[1].toGPU(),
        triVerts[2].toGPU()
    };
    if (vertexBuffer) dispatcher->UpdateSubresource(vertexBuffer.Get(), 0, nullptr, gpuVerts, 0, 0);
}
