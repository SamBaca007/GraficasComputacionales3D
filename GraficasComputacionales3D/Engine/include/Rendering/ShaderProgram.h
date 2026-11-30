/**
 * @file ShaderProgram.h
 * @brief Declaración de la clase ShaderProgram para compilar, gestionar y enlazar shaders y su InputLayout en DirectX 11.
 */

#pragma once
#include "Engine/Prerequisites.h"
#include "Rendering/InputLayout.h"
#include <vector>

class Device;
class DeviceContext;

/**
 * @class ShaderProgram
 * @brief Encapsula un programa de shaders completo (Vertex Shader, Pixel Shader e InputLayout) en Direct3D 11.
 */
class
ShaderProgram {
public:
  /**
   * @brief Constructor por defecto.
   */
  ShaderProgram() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~ShaderProgram() = default;

  /**
   * @brief Compila e inicializa el Vertex Shader, el InputLayout y el Pixel Shader a partir de un archivo HLSL.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param fileName Ruta al archivo fuente HLSL que contiene los shaders.
   * @param layout Vector con la descripción de los elementos de entrada de los vértices.
   * @return S_OK si la inicialización fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       const std::string& fileName,
       const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout);

  /**
   * @brief Actualiza el estado interno del programa de shaders (reservado para uso futuro).
   */
  void
  update();

  /**
   * @brief Enlaza el InputLayout, el Vertex Shader y el Pixel Shader en la pipeline de renderizado.
   *
   * @param deviceContext Contexto de dispositivo donde se enlazarán los shaders.
   */
  void
  render(DeviceContext& deviceContext);

  /**
   * @brief Enlaza únicamente la etapa de shader especificada en la pipeline de renderizado.
   *
   * @param deviceContext Contexto de dispositivo donde se enlazará el shader.
   * @param type Tipo de shader a enlazar (VERTEX_SHADER o PIXEL_SHADER).
   */
  void
  render(DeviceContext& deviceContext,
         ShaderType type);

  /**
   * @brief Libera todos los recursos de shaders, blobs de compilación y el InputLayout.
   */
  void
  destroy();

  /**
   * @brief Crea el InputLayout utilizando los datos compilados del Vertex Shader.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param layout Vector con la descripción de los atributos de vértice.
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  CreateInputLayout(Device& device,
                    const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout);

  /**
   * @brief Compila y crea un shader utilizando el archivo almacenado en m_ShaderFileName.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param type Tipo de shader a crear (VERTEX_SHADER o PIXEL_SHADER).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  CreateShader(Device& device,
               ShaderType type);

  /**
   * @brief Compila y crea un shader desde un archivo HLSL específico.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param type Tipo de shader a crear (VERTEX_SHADER o PIXEL_SHADER).
   * @param fileName Ruta al archivo fuente HLSL.
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  CreateShader(Device& device,
               ShaderType type,
               const std::string& fileName);

  /**
   * @brief Compila un archivo HLSL en bytecode de Direct3D utilizando D3DCompileFromFile.
   *
   * @param szFileName Ruta al archivo fuente HLSL.
   * @param szEntryPoint Nombre de la función de entrada del shader (ej. "VSMain" o "PSMain").
   * @param szShaderModel Perfil del shader a compilar (ej. "vs_5_0" o "ps_5_0").
   * @param ppBlobOut Puntero de salida donde se almacenará el bytecode compilado.
   * @return S_OK si la compilación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  CompileShaderFromFile(const char* szFileName,
                        LPCSTR szEntryPoint,
                        LPCSTR szShaderModel,
                        ID3DBlob** ppBlobOut);

public:
  ID3D11VertexShader* m_VertexShader = nullptr; /**< Puntero nativo al Vertex Shader de Direct3D 11. */
  ID3D11PixelShader* m_PixelShader = nullptr;   /**< Puntero nativo al Pixel Shader de Direct3D 11. */
  InputLayout m_InputLayout;                    /**< Objeto encargado del diseño de entrada de vértices. */

private:
  std::string m_ShaderFileName;                 /**< Ruta del archivo HLSL asociado a este programa de shaders. */
  ID3DBlob* m_VertexShaderData = nullptr;       /**< Bytecode compilado del Vertex Shader (usado para crear el InputLayout). */
  ID3DBlob* m_PixelShaderData = nullptr;        /**< Bytecode compilado del Pixel Shader. */
};