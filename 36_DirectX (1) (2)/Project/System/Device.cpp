#include "Framework.h"
#include "Device.h"

Device::Device()
{
	Initialize();
}

Device::~Device()
{
              device->Release();
       deviceContext->Release();
           swapChain->Release();
    renderTargetView->Release();
}

void Device::Initialize()
{
    DXGI_SWAP_CHAIN_DESC swapChainDesc = {};

    swapChainDesc.BufferDesc.Width                    = WIN_WIDTH;
    swapChainDesc.BufferDesc.Height                   = WIN_HEIGHT;
    swapChainDesc.BufferDesc.Format                   = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator    = 60;
    swapChainDesc.BufferDesc.RefreshRate.Denominator  = 1;
    swapChainDesc.SampleDesc.Count                    = 1;
    swapChainDesc.SampleDesc.Quality                  = 0;
    swapChainDesc.BufferUsage                         = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.BufferCount                         = 1;
    swapChainDesc.OutputWindow                        = hWnd;
    swapChainDesc.Windowed                            = true;

    D3D11CreateDeviceAndSwapChain
    (
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        0,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT,
        nullptr,
        0,
        D3D11_SDK_VERSION,
        &swapChainDesc,
        &swapChain,
        &device,
        nullptr,
        &deviceContext
    );

    ID3D11Texture2D* backBuffer = nullptr;

    swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);

    device->CreateRenderTargetView(backBuffer, nullptr, &renderTargetView);

    backBuffer->Release();

    deviceContext->OMSetRenderTargets(1, &renderTargetView, nullptr);

    D3D11_VIEWPORT viewPort;
    viewPort.TopLeftX = 0.0f;
    viewPort.TopLeftY = 0.0f;
    viewPort.Width    = WIN_WIDTH;
    viewPort.Height   = WIN_HEIGHT;
    viewPort.MinDepth = 0.0f;
    viewPort.MaxDepth = 1.0f;

    deviceContext->RSSetViewports(1, &viewPort);
    
    D3D11_RASTERIZER_DESC rsDesc = {};
    rsDesc.FillMode = D3D11_FILL_SOLID;
    rsDesc.CullMode = D3D11_CULL_BACK; 
    rsDesc.FrontCounterClockwise = FALSE;
    rsDesc.DepthClipEnable = TRUE;
    
    // 이 상태 객체를 사용하는 모든 Draw Call에 Scissor Test가 적용됩니다.
    rsDesc.ScissorEnable = TRUE; 

    // Device 클래스의 멤버 변수인 rsState_ScissorEnabled에 저장
    HRESULT hr = device->CreateRasterizerState(&rsDesc, &rsState_ScissorEnabled);
    // if (FAILED(hr))
    // {
    //     // TODO: 에러 처리 로직 추가
    // }

    // ====================================================
    // 2. (선택적) 기본 래스터라이저 상태 (Scissor Test 비활성화)도 여기서 생성 가능
    //    -> 만약 다른 오브젝트를 렌더링할 때 기본 상태로 복구해야 한다면 유용합니다.
    rsDesc.ScissorEnable = FALSE;
    hr = device->CreateRasterizerState(&rsDesc, &rsState_Default);
}

void Device::ClearRTV()
{
    float clearColor[4] = { 0.33f, 0.33f, 0.4f, 1.0f };
    deviceContext->ClearRenderTargetView(renderTargetView, clearColor);
}

void Device::Present()
{
    swapChain->Present(0, 0);
}
