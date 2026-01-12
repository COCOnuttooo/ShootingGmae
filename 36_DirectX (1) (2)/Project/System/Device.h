#pragma once

class Device : public Singleton<Device>
{
	friend class Singleton;
private:
	Device();
	~Device();

	void Initialize();

public:
	void ClearRTV();
	void Present();

	ID3D11Device*        GetDevice() { return device; }
	ID3D11DeviceContext* GetDC()     { return deviceContext; }

	IDXGISwapChain* GetSwapChain() { return swapChain; }


private:
	ID3D11Device*        device;        //���𰡸� ����� ����, CPU�� �ٷ�� ��ü
	ID3D11DeviceContext* deviceContext; //���𰡸� �׸��� ����, GPU�� �ٷ�� ��ü
	
	IDXGISwapChain*         swapChain;
	ID3D11RenderTargetView* renderTargetView;
public:
	ID3D11RasterizerState* GetScissorEnabledRSState() {return rsState_ScissorEnabled; }

	ID3D11RasterizerState* GetDefaultRSState() {return rsState_Default; }
private:
	ID3D11RasterizerState* rsState_ScissorEnabled = nullptr;
	ID3D11RasterizerState* rsState_Default = nullptr; // 필요하다면
};
