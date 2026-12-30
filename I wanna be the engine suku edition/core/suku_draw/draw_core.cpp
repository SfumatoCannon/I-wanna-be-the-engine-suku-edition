#include "pch.h"
#include "draw_core.h"
#include "includes.h"
#include <suku_foundation/includes.h>
#include "d3d_draw_core.h"
#include "scale_mode.h"
#include <wincodec.h>

namespace suku
{
	namespace graphics_core
	{
		ComPtr<ID2D1Device> pD2DDevice;
		ComPtr<ID2D1DeviceContext> pD2DContext;
		ComPtr<ID2D1Bitmap1> pScreenTargetBitmap;

		void suku_wic_preinit(ComPtr<IWICImagingFactory>* ppWICFactory)
		{
			HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
			if (SUCCEEDED(hr))
			{
				ComPtr<IWICImagingFactory> localFactory;
				hr = CoCreateInstance(
					CLSID_WICImagingFactory1,
					nullptr,
					CLSCTX_INPROC_SERVER,
					IID_PPV_ARGS(&localFactory)
				);
				if (SUCCEEDED(hr) && ppWICFactory)
				{
					*ppWICFactory = std::move(localFactory);
				}
			}
			else
			{
				ERRORWINDOW_GLOBAL("Failed to initialize COM library for WIC");
			}
		}

		void suku_d2d_preinit(ComPtr<ID2D1Factory1>* ppD2DFactory)
		{
			ComPtr<ID2D1Factory1> localFactory;
			HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, localFactory.GetAddressOf());
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create D2D factory");
				if (ppD2DFactory) *ppD2DFactory = nullptr;
				return;
			}
			if (ppD2DFactory)
				*ppD2DFactory = std::move(localFactory);
		}


		void suku_drawing_postinit(HWND _hWnd)
		{
			suku::graphics_core::suku_d3d_postinit(_hWnd);

			// Create D2D Device & Device Context
			ComPtr<IDXGIDevice> dxgiDevice;
			HRESULT hr = graphics_core::D3DFactoryGlobal::GetD3DDevice().As(&dxgiDevice);

			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to get DXGI Device from D3D Device");
				return;
			}

			hr = D2DFactoryGlobal::getD2DFactory()->CreateDevice(dxgiDevice.Get(), &pD2DDevice);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create pD2DDevice");
				return;
			}

			hr = pD2DDevice->CreateDeviceContext(
				D2D1_DEVICE_CONTEXT_OPTIONS_NONE,
				&pD2DContext
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create pD2DContext");
				return;
			}

			suku_drawing_bind_buffer();
		}

		void suku_drawing_uninit()
		{
			if (pD2DContext)
			{
				pD2DContext->SetTarget(nullptr);
				pD2DContext.Reset();
			}
			if (pD2DDevice) pD2DDevice.Reset();
		}

		void suku_drawing_bind_buffer()
		{			
			// Set D2D Device Context Target
			ComPtr<IDXGISurface> dxgiBackBuffer;
			HRESULT hr = graphics_core::getSwapChain()->GetBuffer(0, IID_PPV_ARGS(&dxgiBackBuffer));
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create dxgiBackBuffer");
				return;
			}
			D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
				D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
				D2D1::PixelFormat(
					DXGI_FORMAT_B8G8R8A8_UNORM,
					D2D1_ALPHA_MODE_PREMULTIPLIED
				)
			);
			hr = pD2DContext->CreateBitmapFromDxgiSurface(
				dxgiBackBuffer.Get(),
				&props,
				&pScreenTargetBitmap
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create pScreenTargetBitmap");
				return;
			}
			pD2DContext->SetTarget(pScreenTargetBitmap.Get());
		}

		void suku_drawing_unbind_buffer()
		{
			pD2DContext->SetTarget(nullptr);
			pScreenTargetBitmap.Reset();
		}

		void setPaintingTransform(Transform _transform)
		{
			auto paintLayer = PaintLayer::getCurrentPaintLayer();
			Transform basicTransform = Transform();
			if (paintLayer != nullptr)
			{
				basicTransform = scale(0, 0, config::PaintLayerConfig::layerScaler.get()) + paintLayer->getBasicTransform();
			}
			pD2DContext->SetTransform(
				(basicTransform + _transform).getMatrix()
			);
		}
		
		ComPtr<ID2D1SolidColorBrush> createSolidColorBrush(Color _color)
		{
			ComPtr<ID2D1SolidColorBrush> brush;
			D2D1_COLOR_F d2dColor = D2D1::ColorF(
				_color.r() / 255.0f,
				_color.g() / 255.0f,
				_color.b() / 255.0f,
				_color.alpha
			);
			HRESULT hr = pD2DContext->CreateSolidColorBrush(
				d2dColor,
				&brush
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create solid color brush");
				return nullptr;
			}
			return brush;
		}

		ComPtr<ID2D1BitmapBrush> createBitmapBrush(const ComPtr<ID2D1Bitmap1>& _bitmap, D2D1_EXTEND_MODE _extendModeX, D2D1_EXTEND_MODE _extendModeY)
		{
			ComPtr<ID2D1BitmapBrush> brush;
			HRESULT hr = pD2DContext->CreateBitmapBrush(
				_bitmap.Get(),
				D2D1::BitmapBrushProperties(
					_extendModeX,
					_extendModeY
				),
				&brush
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create bitmap brush");
				return nullptr;
			}
			return brush;
		}

		void drawGeometryOutline(const ComPtr<ID2D1Geometry>& _geometry, const ComPtr<ID2D1Brush>& _brush, float _strokeWidth, const ComPtr<ID2D1StrokeStyle>& _strokeStyle)
		{
			pD2DContext->DrawGeometry(
				_geometry.Get(),
				_brush.Get(),
				_strokeWidth,
				_strokeStyle.Get()
			);
		}

		void drawGeometryFill(const ComPtr<ID2D1Geometry>& _geometry, const ComPtr<ID2D1Brush>& _brush)
		{
			pD2DContext->FillGeometry(
				_geometry.Get(),
				_brush.Get()
			);
		}

		void drawBitmap(const ComPtr<ID2D1Bitmap1>& _bitmap, float _opacity, ScaleMode _scaleMode)
		{
			pD2DContext->DrawBitmap(
				_bitmap.Get(),
				nullptr,
				_opacity,
				ScaleModeTranslator::toNative<D2D1_BITMAP_INTERPOLATION_MODE>(_scaleMode),
				nullptr
			);
		}

		void drawBitmap(const ComPtr<ID2D1Bitmap1>& _bitmap, const D2D1_RECT_F& _destRect, const D2D1_RECT_F& _srcRect, float _opacity, ScaleMode _scaleMode)
		{
			pD2DContext->DrawBitmap(
				_bitmap.Get(),
				&_destRect,
				_opacity,
				ScaleModeTranslator::toNative<D2D1_BITMAP_INTERPOLATION_MODE>(_scaleMode),
				&_srcRect
			);
		}

		void drawBitmap(const ComPtr<ID2D1Bitmap1>& _bitmap, const D2D1_RECT_F& _srcRect, float _opacity, ScaleMode _scaleMode)
		{
			pD2DContext->DrawBitmap(
				_bitmap.Get(),
				nullptr,
				_opacity,
				ScaleModeTranslator::toNative<D2D1_BITMAP_INTERPOLATION_MODE>(_scaleMode),
				&_srcRect
			);
		}

		void drawImage(const ComPtr<ID2D1Image>& _image, ScaleMode _scaleMode)
		{
			pD2DContext->DrawImage(
				_image.Get(),
				ScaleModeTranslator::toNative<D2D1_INTERPOLATION_MODE>(_scaleMode)
			);
		}

		void drawImage(const ComPtr<ID2D1Image>& _image, const D2D1_RECT_F& _srcRect, ScaleMode _scaleMode)
		{
			pD2DContext->DrawImage(
				_image.Get(),
				nullptr,
				&_srcRect,
				ScaleModeTranslator::toNative<D2D1_INTERPOLATION_MODE>(_scaleMode)
			);
		}

		void drawEffect(const ComPtr<ID2D1Effect>& _effect, ScaleMode _scaleMode)
		{
			pD2DContext->DrawImage(
				_effect.Get(),
				ScaleModeTranslator::toNative<D2D1_INTERPOLATION_MODE>(_scaleMode)
			);
		}

		void drawEffect(const ComPtr<ID2D1Effect>& _effect, const D2D1_RECT_F& _destRect, const D2D1_RECT_F& _srcRect, ScaleMode _scaleMode)
		{
			D2D1_POINT_2F destPoint = D2D1::Point2F(_destRect.left, _destRect.top);
			pD2DContext->DrawImage(
				_effect.Get(),
				&destPoint,
				&_srcRect,
				ScaleModeTranslator::toNative<D2D1_INTERPOLATION_MODE>(_scaleMode)
			);
		}

		void drawText(const WCHAR* _text, const ComPtr<IDWriteTextFormat>& _format, const D2D1_RECT_F& _destRect, const ComPtr<ID2D1Brush>& _brush)
		{
			pD2DContext->DrawTextW(
				_text,
				static_cast<UINT32>(wcslen(_text)),
				_format.Get(),
				_destRect,
				_brush.Get()
			);
		}

		void drawTextLayout(const D2D1_POINT_2F& _position, const ComPtr<IDWriteTextLayout>& _layout, const ComPtr<ID2D1Brush>& _brush, D2D1_DRAW_TEXT_OPTIONS _option)
		{
			pD2DContext->DrawTextLayout(
				_position,
				_layout.Get(),
				_brush.Get(),
				_option
			);
		}

		ComPtr<ID2D1Bitmap1> createBitmapFromWicBitmap(const ComPtr<IWICBitmap>& _wicBitmap)
		{
			ComPtr<ID2D1Bitmap1> bitmap;
			D2D1_BITMAP_PROPERTIES1 props = {};
			props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
			props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
			pD2DContext->CreateBitmapFromWicBitmap(
				_wicBitmap.Get(),
				&props,
				&bitmap
			);
			return bitmap;
		}

		ComPtr<ID2D1Bitmap1> createBitmap(UINT _width, UINT _height)
		{
			D2D1_BITMAP_PROPERTIES1 props = {};
			props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
			props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;

			props.bitmapOptions = D2D1_BITMAP_OPTIONS_NONE;

			ComPtr<ID2D1Bitmap1> newBitmap;

			HRESULT hr = pD2DContext->CreateBitmap(
				D2D1::SizeU(_width, _height),
				nullptr,
				0,
				&props,
				&newBitmap
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create bitmap");
			}
			return newBitmap;
		}

		ComPtr<ID2D1Bitmap1> createLayerBitmap(UINT _width, UINT _height)
		{
			D2D1_BITMAP_PROPERTIES1 props = {};
			props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
			props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;

			props.bitmapOptions = D2D1_BITMAP_OPTIONS_TARGET;

			ComPtr<ID2D1Bitmap1> newLayerBitmap;

			HRESULT hr = pD2DContext->CreateBitmap(
				D2D1::SizeU(_width, _height),
				nullptr,
				0,
				&props,
				&newLayerBitmap
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create layer bitmap");
			}
			return newLayerBitmap;
		}

		void beginDrawGlobal()
		{
			pD2DContext->SetTarget(pScreenTargetBitmap.Get());
			pD2DContext->BeginDraw();
			pD2DContext->Clear(D2D1::ColorF(D2D1::ColorF::Black));
		}

		void endDrawGlobal()
		{
			HRESULT hr;
			hr = pD2DContext->EndDraw();
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to end drawing on D2D context");
			}
			pD2DContext->SetTarget(nullptr);
			hr = graphics_core::getSwapChain()->Present(1, 0);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to present swap chain");
			}
			graphics_core::refreshExclusiveFullscreenState();
		}

		void clearScreen()
		{
			pD2DContext->Clear(D2D1::ColorF(D2D1::ColorF::Black));
		}
	}
}