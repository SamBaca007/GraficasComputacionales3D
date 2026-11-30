/**
 * @file InputLayout.cpp
 * @brief Implementación de los métodos de la clase InputLayout.
 */

#include "Rendering/InputLayout.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

 /**
  * @brief Crea el objeto ID3D11InputLayout a partir de la descripción de atributos y el bytecode del Vertex Shader.
  */
HRESULT
InputLayout::init(Device& device,
                  const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout,
                  ID3DBlob* vertexShaderData) {
  if (!device.getDevice()) {
    ERROR("InputLayout", "init", "Device is nullptr.");
    return E_POINTER;
  }
  if (layout.empty()) {
    ERROR("InputLayout", "init", "Layout vector is empty.");
    return E_INVALIDARG;
  }
  if (!vertexShaderData) {
    ERROR("InputLayout", "init", "VertexShaderData is nullptr.");
    return E_POINTER;
  }

  HRESULT hr = device.CreateInputLayout(layout.data(),
                                        static_cast<UINT>(layout.size()),
                                        vertexShaderData->GetBufferPointer(),
                                        vertexShaderData->GetBufferSize(),
                                        &m_InputLayout);

  if (FAILED(hr)) {
    ERROR("InputLayout", "init", "Failed to create InputLayout.");
    return hr;
  }

  return S_OK;
}

/**
 * @brief Actualización por cuadro (sin implementación actual).
 */
void
InputLayout::update() {
}

/**
 * @brief Establece el InputLayout activo en el contexto de dispositivo.
 */
void
InputLayout::render(DeviceContext& deviceContext) {
  if (!m_InputLayout) {
    ERROR("InputLayout", "render", "InputLayout is nullptr.");
    return;
  }
  deviceContext.IASetInputLayout(m_InputLayout);
}

/**
 * @brief Libera de forma segura el puntero COM del InputLayout.
 */
void
InputLayout::destroy() {
  SafeRelease(m_InputLayout);
}