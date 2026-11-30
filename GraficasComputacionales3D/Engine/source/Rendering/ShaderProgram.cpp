/**
 * @file ShaderProgram.cpp
 * @brief Implementación de los métodos de la clase ShaderProgram.
 */

#include "Rendering/ShaderProgram.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

 /**
  * @brief Inicializa secuencialmente el Vertex Shader, el InputLayout y el Pixel Shader.
  */
HRESULT
ShaderProgram::init(Device& device,
                    const std::string& fileName,
                    const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout) {
  if (!device.getDevice()) {
    ERROR("ShaderProgram", "init", "Device is nullptr.");
    return E_POINTER;
  }

  m_ShaderFileName = fileName;

  HRESULT hr = CreateShader(device, ShaderType::VERTEX_SHADER);
  if (FAILED(hr)) {
    return hr;
  }

  hr = CreateInputLayout(device, layout);
  if (FAILED(hr)) {
    return hr;
  }

  hr = CreateShader(device, ShaderType::PIXEL_SHADER);
  if (FAILED(hr)) {
    return hr;
  }

  return S_OK;
}

/**
 * @brief Actualización por cuadro (sin implementación actual).
 */
void
ShaderProgram::update() {
}

/**
 * @brief Enlaza el InputLayout junto con los shaders de vértices y píxeles en el contexto actual.
 */
void
ShaderProgram::render(DeviceContext& deviceContext) {
  if (!m_VertexShader || !m_PixelShader) {
    ERROR("ShaderProgram", "render", "VertexShader or PixelShader is nullptr.");
    return;
  }

  m_InputLayout.render(deviceContext);
  deviceContext.VSSetShader(m_VertexShader, nullptr, 0);
  deviceContext.PSSetShader(m_PixelShader, nullptr, 0);
}

/**
 * @brief Enlaza de forma selectiva el Vertex Shader (con su InputLayout) o el Pixel Shader.
 */
void
ShaderProgram::render(DeviceContext& deviceContext,
                      ShaderType type) {
  if (type == ShaderType::VERTEX_SHADER) {
    if (!m_VertexShader) {
      ERROR("ShaderProgram", "render", "VertexShader is nullptr.");
      return;
    }
    m_InputLayout.render(deviceContext);
    deviceContext.VSSetShader(m_VertexShader, nullptr, 0);
  }
  else if (type == ShaderType::PIXEL_SHADER) {
    if (!m_PixelShader) {
      ERROR("ShaderProgram", "render", "PixelShader is nullptr.");
      return;
    }
    deviceContext.PSSetShader(m_PixelShader, nullptr, 0);
  }
}

/**
 * @brief Libera de forma segura los shaders, sus blobs de bytecode y el InputLayout.
 */
void
ShaderProgram::destroy() {
  SafeRelease(m_VertexShader);
  SafeRelease(m_PixelShader);
  SafeRelease(m_VertexShaderData);
  SafeRelease(m_PixelShaderData);
  m_InputLayout.destroy();
}

/**
 * @brief Inicializa el InputLayout con el bytecode del Vertex Shader y libera el blob tras su uso.
 */
HRESULT
ShaderProgram::CreateInputLayout(Device& device,
                                 const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout) {
  if (!m_VertexShaderData) {
    ERROR("ShaderProgram", "CreateInputLayout", "VertexShaderData is nullptr.");
    return E_POINTER;
  }

  HRESULT hr = m_InputLayout.init(device, layout, m_VertexShaderData);
  SafeRelease(m_VertexShaderData);

  return hr;
}

/**
 * @brief Sobrecarga que delega la creación del shader utilizando la ruta almacenada en m_ShaderFileName.
 */
HRESULT
ShaderProgram::CreateShader(Device& device,
                            ShaderType type) {
  return CreateShader(device, type, m_ShaderFileName);
}

/**
 * @brief Compila el archivo HLSL y crea el objeto Vertex Shader o Pixel Shader correspondiente en la GPU.
 */
HRESULT
ShaderProgram::CreateShader(Device& device,
                            ShaderType type,
                            const std::string& fileName) {
  if (!device.getDevice()) {
    ERROR("ShaderProgram", "CreateShader", "Device is nullptr.");
    return E_POINTER;
  }

  HRESULT hr = S_OK;
  ID3DBlob* shaderData = nullptr;

  const char* entryPoint = (type == ShaderType::VERTEX_SHADER) ? "VSMain" : "PSMain";
  const char* shaderModel = (type == ShaderType::VERTEX_SHADER) ? "vs_5_0" : "ps_5_0";

  hr = CompileShaderFromFile(fileName.c_str(), entryPoint, shaderModel, &shaderData);
  if (FAILED(hr)) {
    ERROR("ShaderProgram", "CreateShader", "Failed to compile shader from file.");
    return hr;
  }

  if (type == ShaderType::VERTEX_SHADER) {
    m_VertexShaderData = shaderData;
    hr = device.CreateVertexShader(
      m_VertexShaderData->GetBufferPointer(),
      m_VertexShaderData->GetBufferSize(),
      nullptr,
      &m_VertexShader
    );
  }
  else if (type == ShaderType::PIXEL_SHADER) {
    m_PixelShaderData = shaderData;
    hr = device.CreatePixelShader(
      m_PixelShaderData->GetBufferPointer(),
      m_PixelShaderData->GetBufferSize(),
      nullptr,
      &m_PixelShader
    );
    SafeRelease(m_PixelShaderData);
  }

  if (FAILED(hr)) {
    ERROR("ShaderProgram", "CreateShader", "Failed to create shader object.");
    SafeRelease(shaderData);
    return hr;
  }

  return S_OK;
}

/**
 * @brief Compila un archivo HLSL aplicando banderas de depuración u optimización según la configuración de compilación.
 */
HRESULT
ShaderProgram::CompileShaderFromFile(const char* szFileName,
                                     LPCSTR szEntryPoint,
                                     LPCSTR szShaderModel,
                                     ID3DBlob** ppBlobOut) {
  if (!szFileName || !szEntryPoint || !szShaderModel || !ppBlobOut) {
    return E_INVALIDARG;
  }

  *ppBlobOut = nullptr;

  UINT compileFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
  compileFlags |= D3DCOMPILE_DEBUG;
  compileFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#else
  compileFlags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

  std::string strFileName(szFileName);
  std::wstring wideFileName(strFileName.begin(), strFileName.end());

  ID3DBlob* errorBlob = nullptr;
  HRESULT hr = D3DCompileFromFile(
    wideFileName.c_str(),
    nullptr,
    D3D_COMPILE_STANDARD_FILE_INCLUDE,
    szEntryPoint,
    szShaderModel,
    compileFlags,
    0,
    ppBlobOut,
    &errorBlob
  );

  if (errorBlob) {
    OutputDebugStringA(static_cast<const char*>(errorBlob->GetBufferPointer()));
    SafeRelease(errorBlob);
  }

  if (FAILED(hr)) {
    SafeRelease(*ppBlobOut);
  }

  return hr;
}