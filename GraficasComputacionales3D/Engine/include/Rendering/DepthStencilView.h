/**
 * @file DepthStencilView.h
 * @brief Declaración de la clase DepthStencilView para gestionar vistas de profundidad y stencil en DirectX 11.
 */

#pragma once
#include <Engine/Prerequisites.h>

class Device;
class DeviceContext;
class Texture2D;

/**
 * @class DepthStencilView
 * @brief Encapsula un recurso ID3D11DepthStencilView para controlar las pruebas de profundidad y stencil en la GPU.
 */
class
DepthStencilView {
public:
  /**
   * @brief Constructor por defecto.
   */
  DepthStencilView() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~DepthStencilView() = default;

  /**
   * @brief Inicializa la vista de profundidad y stencil como una textura 2D estándar.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param depthStencil Textura 2D que actuará como búfer de profundidad y stencil.
   * @param format Formato de píxel de la vista (DXGI_FORMAT).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       Texture2D& depthStencil,
       DXGI_FORMAT format);

  /**
   * @brief Inicializa la vista de profundidad y stencil especificando la dimensión de la vista.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param depthStencil Textura 2D que actuará como búfer de profundidad y stencil.
   * @param format Formato de píxel de la vista (DXGI_FORMAT).
   * @param ViewDimension Dimensión de la vista (ej. D3D11_DSV_DIMENSION_TEXTURE2D).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       Texture2D& depthStencil,
       DXGI_FORMAT format,
       D3D11_DSV_DIMENSION ViewDimension);

  /**
   * @brief Actualiza el estado interno del DepthStencilView (reservado para uso futuro).
   */
  void
  update() {};

  /**
   * @brief Limpia los búferes de profundidad (a 1.0f) y stencil (a 0) en el contexto indicado.
   *
   * @param deviceContext Contexto de dispositivo donde se ejecutará el comando de limpieza.
   */
  void
  render(DeviceContext& deviceContext);

  /**
   * @brief Libera el recurso ID3D11DepthStencilView en memoria de la GPU.
   */
  void
  destroy();

  /**
   * @brief Obtiene el puntero nativo de Direct3D 11 a la vista de profundidad y stencil.
   *
   * @return Puntero a ID3D11DepthStencilView, o nullptr si no ha sido inicializado.
   */
  ID3D11DepthStencilView*
  getDepthStencilView() const {
    return m_DepthStencilView;
  }

public:
  ID3D11DepthStencilView* m_DepthStencilView = nullptr; /**< Puntero nativo a la vista de profundidad y stencil de Direct3D 11. */
};