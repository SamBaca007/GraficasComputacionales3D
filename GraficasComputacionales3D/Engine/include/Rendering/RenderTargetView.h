/**
 * @file RenderTargetView.h
 * @brief Declaración de la clase RenderTargetView para gestionar vistas de destino de renderizado en DirectX 11.
 */

#pragma once
#include <Engine/Prerequisites.h>

class Device;
class DeviceContext;
class Texture2D;
class DepthStencilView;

/**
 * @class RenderTargetView
 * @brief Encapsula un recurso ID3D11RenderTargetView para enlazar y limpiar búferes de color en la GPU.
 */
class
RenderTargetView {
public:
  /**
   * @brief Constructor por defecto.
   */
  RenderTargetView() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~RenderTargetView() = default;

  /**
   * @brief Inicializa la vista de renderizado a partir de una textura 2D (backbuffer).
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param backBuffer Textura 2D que actuará como destino de renderizado.
   * @param Format Formato de píxel de la vista (DXGI_FORMAT).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       Texture2D& backBuffer,
       DXGI_FORMAT Format);

  /**
   * @brief Inicializa la vista de renderizado especificando la dimensión de la vista.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param inTex Textura 2D de entrada.
   * @param ViewDimension Dimensión de la vista del Render Target (ej. D3D11_RTV_DIMENSION_TEXTURE2D).
   * @param Format Formato de píxel de la vista (DXGI_FORMAT).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       Texture2D& inTex,
       D3D11_RTV_DIMENSION ViewDimension,
       DXGI_FORMAT Format);

  /**
   * @brief Inicializa la vista de renderizado a partir de un puntero nativo ID3D11Texture2D.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param backBuffer Puntero nativo a la textura 2D obtenida del SwapChain.
   * @param Format Formato de píxel de la vista (puede ser DXGI_FORMAT_UNKNOWN para heredar el de la textura).
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       ID3D11Texture2D* backBuffer,
       DXGI_FORMAT Format);

  /**
   * @brief Actualiza el estado interno del RenderTargetView (reservado para uso futuro).
   */
  void
  update();

  /**
   * @brief Limpia el destino de renderizado con un color dado y lo enlaza junto con el DepthStencilView.
   *
   * @param deviceContext Contexto de dispositivo donde se ejecutarán los comandos.
   * @param depthStencilView Vista de profundidad y stencil a enlazar en la etapa Output-Merger.
   * @param numViews Número de vistas de renderizado a enlazar.
   * @param ClearColor Arreglo RGBA de 4 flotantes con el color de limpieza.
   */
  void
  render(DeviceContext& deviceContext,
         DepthStencilView& depthStencilView,
         unsigned int numViews,
         const float ClearColor[4]);

  /**
   * @brief Enlaza la vista de renderizado a la etapa Output-Merger sin un DepthStencilView.
   *
   * @param deviceContext Contexto de dispositivo donde se ejecutarán los comandos.
   * @param numViews Número de vistas de renderizado a enlazar.
   */
  void
  render(DeviceContext& deviceContext, 
         unsigned int numViews);

  /**
   * @brief Libera el recurso ID3D11RenderTargetView en memoria de la GPU.
   */
  void
  destroy();

  /**
   * @brief Obtiene el puntero nativo de Direct3D 11 a la vista de destino de renderizado.
   *
   * @return Puntero a ID3D11RenderTargetView, o nullptr si no ha sido inicializado.
   */
  ID3D11RenderTargetView*
  getRenderTargetView() const {
    return m_RenderTargetView;
  }

private:
  ID3D11RenderTargetView* m_RenderTargetView = nullptr; /**< Puntero nativo a la vista de destino de renderizado de Direct3D 11. */
};