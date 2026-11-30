/**
 * @file RasterizerState.h
 * @brief Declaración de la clase RasterizerState para configurar la etapa de rasterizado en DirectX 11.
 */

#pragma once
#include "Engine/Prerequisites.h"

class Device;
class DeviceContext;

/**
 * @class RasterizerState
 * @brief Encapsula un recurso ID3D11RasterizerState para controlar el modo de relleno, descarte de caras y recorte de profundidad.
 */
class
RasterizerState {
public:
  /**
   * @brief Constructor por defecto.
   */
  RasterizerState() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~RasterizerState() = default;

  /**
   * @brief Inicializa el estado de rasterizado con valores por defecto (relleno sólido, descarte de caras traseras y recorte de profundidad activo).
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device);

  /**
   * @brief Inicializa el estado de rasterizado con parámetros personalizados.
   *
   * @param device Referencia al dispositivo DirectX 11.
   * @param fill Modo de relleno de polígonos (ej. D3D11_FILL_SOLID, D3D11_FILL_WIREFRAME).
   * @param cull Modo de descarte de caras (ej. D3D11_CULL_NONE, D3D11_CULL_BACK).
   * @param frontCCW Indica si los triángulos con vértices en sentido antihorario se consideran caras frontales.
   * @param depthClip Habilita o deshabilita el recorte basado en la distancia de profundidad.
   * @return S_OK si la creación fue exitosa, o un código de error HRESULT en caso contrario.
   */
  HRESULT
  init(Device& device,
       D3D11_FILL_MODE fill,
       D3D11_CULL_MODE cull,
       bool frontCCW,
       bool depthClip);

  /**
   * @brief Actualiza el estado interno del RasterizerState (reservado para uso futuro).
   */
  void
  update();

  /**
   * @brief Aplica este estado de rasterizado en la etapa Rasterizer Stage (RS) de la pipeline.
   *
   * @param deviceContext Contexto de dispositivo donde se aplicará el estado.
   */
  void
  render(DeviceContext& deviceContext);

  /**
   * @brief Libera el recurso ID3D11RasterizerState en memoria de la GPU.
   */
  void
  destroy();

  /**
   * @brief Obtiene el puntero nativo de Direct3D 11 al estado de rasterizado.
   *
   * @return Puntero a ID3D11RasterizerState, o nullptr si no ha sido inicializado.
   */
  ID3D11RasterizerState*
  getRasterizerState() const {
    return m_RasterizerState;
  }

private:
  ID3D11RasterizerState* m_RasterizerState = nullptr; /**< Puntero nativo al estado de rasterizado de Direct3D 11. */
};