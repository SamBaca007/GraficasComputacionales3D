/**
 * @file DepthStencilView.cpp
 * @brief Implementación de los métodos de la clase DepthStencilView.
 */

#include "Rendering/DepthStencilView.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"
#include "Rendering/Texture2D.h"

 /**
  * @brief Crea un ID3D11DepthStencilView configurado por defecto como textura 2D (MipSlice 0).
  */
HRESULT
DepthStencilView::init(Device& device,
                       Texture2D& depthStencil,
                       DXGI_FORMAT format) {
  if (!device.getDevice()) {
    ERROR("DepthStencilView", "init", "Device is null.");
    return E_POINTER;
  }
  if (!depthStencil.getTexture()) {
    ERROR("DepthStencilView", "init", "Texture is null.");
    return E_POINTER;
  }

  D3D11_DEPTH_STENCIL_VIEW_DESC descDSV;
  memset(&descDSV, 0, sizeof(descDSV));
  descDSV.Format = format;
  descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
  descDSV.Texture2D.MipSlice = 0;

  HRESULT hr = device.CreateDepthStencilView(depthStencil.getTexture(),
    &descDSV, &m_DepthStencilView);

  if (FAILED(hr)) {
    ERROR("DepthStencilView", "init", ("Failed to create depth stencil view. HRESULT: "
      + std::to_string(hr)).c_str());
    return hr;
  }

  return S_OK;
}

/**
 * @brief Crea un ID3D11DepthStencilView utilizando la dimensión de vista especificada.
 */
HRESULT
DepthStencilView::init(Device& device,
                       Texture2D& depthStencil,
                       DXGI_FORMAT format,
                       D3D11_DSV_DIMENSION ViewDimension) {
  if (!device.getDevice()) {
    ERROR("DepthStencilView", "init", "Device is null.");
    return E_POINTER;
  }
  if (!depthStencil.getTexture()) {
    ERROR("DepthStencilView", "init", "Texture is null.");
    return E_POINTER;
  }

  D3D11_DEPTH_STENCIL_VIEW_DESC descDSV{};
  descDSV.Format = format;
  descDSV.ViewDimension = ViewDimension;

  if (ViewDimension == D3D11_DSV_DIMENSION_TEXTURE2D) {
    descDSV.Texture2D.MipSlice = 0;
  }

  HRESULT hr = device.CreateDepthStencilView(depthStencil.getTexture(),
    &descDSV, &m_DepthStencilView);

  if (FAILED(hr)) {
    ERROR("DepthStencilView", "init", ("Failed to create depth stencil view. HRESULT: "
      + std::to_string(hr)).c_str());
    return hr;
  }

  return S_OK;
}

/**
 * @brief Limpia los valores de profundidad y stencil en la vista actual.
 */
void
DepthStencilView::render(DeviceContext& deviceContext) {
  if (!deviceContext.getDeviceContext()) {
    ERROR("DepthStencilView", "render", "Device context is null.");
    return;
  }

  deviceContext.ClearDepthStencilView(m_DepthStencilView, D3D11_CLEAR_DEPTH |
    D3D11_CLEAR_STENCIL, 1.0f, 0);
}

/**
 * @brief Libera de forma segura el puntero COM del DepthStencilView.
 */
void
DepthStencilView::destroy() {
  SafeRelease(m_DepthStencilView);
}