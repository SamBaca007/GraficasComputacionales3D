/**
 * @file InputLayout.h
 * @brief Declaración de la clase InputLayout para gestionar el diseño de entrada de vértices en DirectX 11.
 */

#pragma once
#include "Engine/Prerequisites.h"
#include <vector>

class Device;
class DeviceContext;

/**
 * @class InputLayout
 * @brief Encapsula un recurso ID3D11InputLayout para describir cómo los datos de vértices se enlazan a la etapa Input-Assembler.
 */
class
InputLayout {
public:
  /**
   * @brief Constructor por defecto.
   */
  InputLayout() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~InputLayout() = default;

  /**
   * @brief Inicializa el diseño de entrada de vértices validándolo contra el bytecode de un Vertex Shader.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param layout Vector con la descripción de los elementos de entrada (posición, normal, UV, etc.).
   * @param vertexShaderData Puntero al blob con el bytecode compilado del Vertex Shader.
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       const std::vector<D3D11_INPUT_ELEMENT_DESC>& layout,
       ID3DBlob* vertexShaderData);

  /**
   * @brief Actualiza el estado interno del InputLayout (reservado para uso futuro).
   */
  void
  update();

  /**
   * @brief Enlaza este diseño de entrada en la etapa Input-Assembler (IA) de la pipeline.
   *
   * @param deviceContext Contexto de dispositivo donde se aplicará el InputLayout.
   */
  void
  render(DeviceContext& deviceContext);

  /**
   * @brief Libera el recurso ID3D11InputLayout en memoria de la GPU.
   */
  void
  destroy();

  /**
   * @brief Obtiene el puntero nativo de Direct3D 11 al diseño de entrada de vértices.
   *
   * @return Puntero a ID3D11InputLayout, o nullptr si no ha sido inicializado.
   */
  ID3D11InputLayout*
  getInputLayout() const {
    return m_InputLayout;
  }

private:
  ID3D11InputLayout* m_InputLayout = nullptr; /**< Puntero nativo al diseño de entrada de vértices de Direct3D 11. */
};