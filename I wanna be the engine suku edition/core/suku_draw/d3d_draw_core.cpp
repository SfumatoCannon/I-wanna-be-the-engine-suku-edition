#include "pch.h"
#include "d3d_draw_core.h"
#include "draw_core.h"
#include <suku_gamewindow/game_window.h>
#include <suku_foundation/includes.h>

namespace
{
	Microsoft::WRL::ComPtr<IDXGISwapChain1> pSwapChain_;
	bool isExclusiveFullscreen_;
}

namespace suku
{
	namespace graphics_core
	{
		void createD3DDevice(ComPtr<ID3D11Device>& _pD3DDevice,
			ComPtr<ID3D11DeviceContext>& _pD3DDeviceContext)
		{
			D3D_FEATURE_LEVEL levels[] = {
				D3D_FEATURE_LEVEL_11_0,
			};

			D3D11CreateDevice(
				nullptr,
				D3D_DRIVER_TYPE_HARDWARE,
				nullptr,
				D3D11_CREATE_DEVICE_BGRA_SUPPORT,
				levels,
				_countof(levels),
				D3D11_SDK_VERSION,
				_pD3DDevice.GetAddressOf(),
				nullptr,
				_pD3DDeviceContext.GetAddressOf()
			);
		}

		void createSwapChain(HWND _hWnd)
		{
			HRESULT hr;
			ComPtr<IDXGIDevice> dxgiDevice;

			const auto& pD3DDevice = graphics_core::D3DFactoryGlobal::GetD3DDevice();
			hr = pD3DDevice.As(&dxgiDevice);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to get DXGI Device from D3D Device");
				return;
			}

			ComPtr<IDXGIAdapter> adapter;
			hr = dxgiDevice->GetAdapter(&adapter);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to get DXGI Adapter from DXGI Device");
				return;
			}

			ComPtr<IDXGIFactory2> factory;
			hr = adapter->GetParent(IID_PPV_ARGS(&factory));
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to get DXGI Factory from DXGI Adapter");
				return;
			}

			UINT screenWidth = GetSystemMetrics(SM_CXSCREEN);
			UINT screenHeight = GetSystemMetrics(SM_CYSCREEN);

			DXGI_SWAP_CHAIN_DESC1 desc = {};
			desc.Width = screenWidth;
			desc.Height = screenHeight;
			desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
			desc.SampleDesc.Count = 1;
			desc.Scaling = DXGI_SCALING_NONE;
			desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
			desc.BufferCount = 2;
			desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

			hr = factory->CreateSwapChainForHwnd(
				pD3DDevice.Get(),
				_hWnd,
				&desc,
				nullptr,
				nullptr,
				&pSwapChain_
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create DXGI swap chain");
				return;
			}

			hr = factory->MakeWindowAssociation(_hWnd, DXGI_MWA_NO_ALT_ENTER);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to make window association for DXGI swap chain");
				return;
			}
		}

		ComPtr<IDXGISwapChain1> getSwapChain()
		{
			return pSwapChain_;
		}

		void suku_d3d_preinit(ComPtr<ID3D11Device>& _pD3DDevice,
			ComPtr<ID3D11DeviceContext>& _pD3DDeviceContext)
		{
			createD3DDevice(_pD3DDevice, _pD3DDeviceContext);
		}

		void suku_d3d_postinit(HWND _hWnd)
		{
			createSwapChain(_hWnd);
		}

		void suku_d3d_uninit(ComPtr<ID3D11Device>& _pD3DDevice,
			ComPtr<ID3D11DeviceContext>& _pD3DDeviceContext)
		{
			if (_pD3DDeviceContext)
			{
				_pD3DDeviceContext->ClearState();
				_pD3DDeviceContext->Flush();
			}

			pSwapChain_.Reset();

			_pD3DDeviceContext.Reset();

			_pD3DDevice.Reset();
		}

		void setExclusiveFullscreenMode(bool _isExclusiveFullscreen)
		{
			isExclusiveFullscreen_ = _isExclusiveFullscreen;
		}

		void refreshExclusiveFullscreenState()
		{
			BOOL currentState = FALSE;

			HRESULT hr = pSwapChain_->GetFullscreenState(
				&currentState,
				nullptr
			);

			if (FAILED(hr))
			{
				WARNINGWINDOW_GLOBAL("Failed to get current fullscreen state");
				return;
			}

			if (isExclusiveFullscreen_ && currentState == FALSE)
			{
				graphics_core::suku_drawing_unbind_buffer();
				HRESULT hr = pSwapChain_->SetFullscreenState(TRUE, nullptr);
				if (FAILED(hr))
				{
					ERRORWINDOW_GLOBAL("Failed to set exclusive fullscreen mode");
				}
				refreshBufferSize();
				graphics_core::suku_drawing_bind_buffer();
			}
			else if (!isExclusiveFullscreen_ && currentState == TRUE)
			{
				graphics_core::suku_drawing_unbind_buffer();
				HRESULT hr = pSwapChain_->SetFullscreenState(FALSE, nullptr);
				if (FAILED(hr))
				{
					ERRORWINDOW_GLOBAL("Failed to set exclusive fullscreen mode");
				}
				refreshBufferSize();
				graphics_core::suku_drawing_bind_buffer();
				if (GameWindow::getFullscreenMode() == GameWindow::FullscreenMode::None)
				{
					GameWindow::restorePlacement();
				}
			}
		}

		void refreshBufferSize()
		{
			HRESULT hr = pSwapChain_->ResizeBuffers(2,
				0, 0,
				DXGI_FORMAT_UNKNOWN,
				NULL
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to resize buffers");
			}
		}
	}
}