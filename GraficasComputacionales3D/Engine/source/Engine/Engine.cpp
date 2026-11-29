/**
 * @file Engine.cpp
 * @brief Implementación interna del motor gráfico utilizando DirectX 11 (Patrón Pimpl).
 */

#include <Engine/Engine.h>
#include <Rendering/Device.h>
#include <Rendering/DeviceContext.h>
#include <Rendering/SwapChain.h>
#include <Rendering/Texture2D.h>
#include <Rendering/Buffer.h>
#include <Rendering/RenderTargetView.h>
#include <Rendering/DepthStencilView.h>
#include <Rendering/RasterizerState.h>
#include <Rendering/ShaderProgram.h>

 /**
  * @struct Engine::Implementation
  * @brief Estructura privada de implementación que encapsula todos los recursos e interfaces de Direct3D 11.
  */
struct
  Engine::Implementation {
  /**
   * @struct TransformBuffer
   * @brief Estructura alineada a 16 bytes para pasar matrices de transformación al CBuffer de la GPU.
   */
  struct alignas(16)
    TransformBuffer {
    DirectX::XMFLOAT4X4 worldViewProjection; /**< Matriz combinada WVP. */
  };

  HWND window = nullptr; /**< Handle de la ventana de renderizado. */

  std::uint32_t width = 0;  /**< Ancho del área cliente. */
  std::uint32_t height = 0; /**< Alto del área cliente. */

  Device device;                      /**< Dispositivo DirectX 11 para crear recursos. */
  DeviceContext context;              /**< Contexto de comandos de dibujado en la GPU. */
  SwapChain swapChain;                /**< Cadena de intercambio para el doble búfer. */
  RenderTargetView renderTarget;      /**< Vista del búfer de color principal. */
  Texture2D depthStencilBuffer;       /**< Textura para el búfer de profundidad. */
  DepthStencilView depthStencilView;  /**< Vista del búfer de profundidad y stencil. */
  Buffer vertexBuffer;                /**< Búfer de vértices del cubo en VRAM. */
  Buffer indexBuffer;                 /**< Búfer de índices del cubo en VRAM. */
  ID3D11Buffer* transformBuffer = nullptr; /**< Búfer constante de transformaciones (WVP). */
  RasterizerState rasterizerState;    /**< Configuración del modo de rasterizado. */
  ShaderProgram shaderProgram;        /**< Programa de shaders (Vertex, Pixel e InputLayout). */

  std::chrono::steady_clock::time_point startTime{}; /**< Marca de tiempo inicial para calcular la rotación en animación. */

  /**
   * @brief Libera ordenadamente todos los recursos de Direct3D 11 creados en memoria/GPU.
   */
  void
    ReleaseResources() noexcept {
    rasterizerState.destroy();
    SafeRelease(transformBuffer);
    indexBuffer.destroy();
    vertexBuffer.destroy();

    shaderProgram.destroy();

    depthStencilView.destroy();
    depthStencilBuffer.destroy();
    renderTarget.destroy();

    swapChain.destroy();
    context.destroy();
    device.destroy();

    window = nullptr;
    width = 0;
    height = 0;
  }
};

/**
 * @brief Constructor. Instancia la estructura oculta de implementación con no-throw.
 */
Engine::Engine() noexcept
  : m_implementation(
    new (std::nothrow) Implementation{}
  ) {
}

/**
 * @brief Destructor. Destruye la implementación e invoca la limpieza general.
 */
Engine::~Engine() noexcept {
  Shutdown();

  delete m_implementation;
  m_implementation = nullptr;
}

/**
 * @brief Prepara el entorno gráfico DirectX 11, crea el Swap Chain, shaders, layout y búferes 3D.
 *
 * Configura los objetos fundamentales como el backbuffer, el depth/stencil buffer, compila
 * los shaders e inicializa el modelo base (un cubo colorido rotando) cargando sus vértices
 * e índices en memoria gráfica.
 *
 * @param nativeWindow Puntero a la ventana nativa del sistema operativo (HWND en Windows).
 * @param width Ancho del área de cliente en píxeles.
 * @param height Alto del área de cliente en píxeles.
 * @return true si todo el entorno se inicializó correctamente; false si ocurrió algún error de creación.
 */
bool
Engine::Initialize(void* nativeWindow, std::uint32_t width, std::uint32_t height) noexcept {
  if (!m_implementation ||
    !nativeWindow ||
    width == 0 ||
    height == 0) {
    return false;
  }

  Implementation& engine = *m_implementation;

  // Permite reinicializar la instancia de forma segura.
  engine.ReleaseResources();

  engine.window = static_cast<HWND>(nativeWindow);
  engine.width = width;
  engine.height = height;
  DXGI_SWAP_CHAIN_DESC swapChainDescription{};

  swapChainDescription.BufferCount = 2;
  swapChainDescription.BufferDesc.Width = engine.width;
  swapChainDescription.BufferDesc.Height = engine.height;
  swapChainDescription.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  swapChainDescription.BufferDesc.RefreshRate.Numerator = 60;
  swapChainDescription.BufferDesc.RefreshRate.Denominator = 1;
  swapChainDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
  swapChainDescription.OutputWindow = engine.window;
  swapChainDescription.SampleDesc.Count = 1;
  swapChainDescription.SampleDesc.Quality = 0; // Antialiasing
  swapChainDescription.Windowed = true;
  swapChainDescription.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

  constexpr D3D_FEATURE_LEVEL
    featureLevels[]{
    D3D_FEATURE_LEVEL_11_0
  };

  D3D_FEATURE_LEVEL
    selectedFeatureLevel{};

  HRESULT result = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
    0, featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &swapChainDescription,
    engine.swapChain.getSwapChainAdress(), engine.device.getDeviceAdress(),
    &selectedFeatureLevel, engine.context.getDeviceContextAdress());

  // Si falla la GPU física, utiliza el rasterizador por software de Windows (WARP).
  if (FAILED(result)) {
    engine.swapChain.destroy();
    engine.context.destroy();
    engine.device.destroy();

    result = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
      featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &swapChainDescription,
      engine.swapChain.getSwapChainAdress(), engine.device.getDeviceAdress(),
      &selectedFeatureLevel, engine.context.getDeviceContextAdress());
  }

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  ID3D11Texture2D* backBuffer = nullptr;

  result = engine.swapChain.GetBuffer(0, __uuidof(ID3D11Texture2D),
    reinterpret_cast<void**>(&backBuffer));

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  result = engine.renderTarget.init(engine.device, backBuffer, DXGI_FORMAT_UNKNOWN);

  SafeRelease(backBuffer);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  result = engine.depthStencilBuffer.init(engine.device, engine.width, engine.height,
    DXGI_FORMAT_D24_UNORM_S8_UINT,
    D3D11_BIND_DEPTH_STENCIL);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  result = engine.depthStencilView.init(engine.device, engine.depthStencilBuffer,
    DXGI_FORMAT_UNKNOWN);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  D3D11_VIEWPORT viewport{};
  viewport.TopLeftX = 0.0f;
  viewport.TopLeftY = 0.0f;
  viewport.Width = static_cast<float>(engine.width);
  viewport.Height = static_cast<float>(engine.height);
  viewport.MinDepth = 0.0f;
  viewport.MaxDepth = 1.0f;

  engine.context.RSSetViewports(1, &viewport);

  std::vector<D3D11_INPUT_ELEMENT_DESC> layout = {
    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0,
      static_cast<UINT>(offsetof(Vertex, position)),
      D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,
      static_cast<UINT>(offsetof(Vertex, color)),
      D3D11_INPUT_PER_VERTEX_DATA, 0 }
  };

  result = engine.shaderProgram.init(engine.device, "shaders\\Cube.hlsl", layout);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  constexpr
    Vertex vertices[]{
    // Frente
    {
        { -1.0f,  1.0f, -1.0f },
        {  1.0f,  0.0f,  0.0f, 1.0f }
    },
    {
        {  1.0f,  1.0f, -1.0f },
        {  0.0f,  1.0f,  0.0f, 1.0f }
    },
    {
        {  1.0f, -1.0f, -1.0f },
        {  0.0f,  0.0f,  1.0f, 1.0f }
    },
    {
        { -1.0f, -1.0f, -1.0f },
        {  1.0f,  1.0f,  0.0f, 1.0f }
    },

    // Atrás
    {
        { -1.0f,  1.0f, 1.0f },
        {  1.0f,  0.0f, 1.0f, 1.0f }
    },
    {
        {  1.0f,  1.0f, 1.0f },
        {  0.0f,  1.0f, 1.0f, 1.0f }
    },
    {
        {  1.0f, -1.0f, 1.0f },
        {  1.0f,  1.0f, 1.0f, 1.0f }
    },
    {
        { -1.0f, -1.0f, 1.0f },
        {  0.2f,  0.4f, 1.0f, 1.0f }
    }
  };

  D3D11_BUFFER_DESC vertexBufferDescription{};
  vertexBufferDescription.ByteWidth = static_cast<UINT>(sizeof(vertices));
  vertexBufferDescription.Usage = D3D11_USAGE_IMMUTABLE;
  vertexBufferDescription.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vertexBufferDescription.CPUAccessFlags = 0;
  vertexBufferDescription.MiscFlags = 0;
  vertexBufferDescription.StructureByteStride = 0;

  D3D11_SUBRESOURCE_DATA initialVertexData{};
  initialVertexData.pSysMem = vertices;

  result = engine.vertexBuffer.CreateBuffer(
    engine.device,
    vertexBufferDescription,
    &initialVertexData
  );

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  constexpr
    std::uint16_t indices[]{
    // Frente
    0, 1, 2,
    0, 2, 3,

    // Atrás
    5, 4, 7,
    5, 7, 6,

    // Izquierda
    4, 0, 3,
    4, 3, 7,

    // Derecha
    1, 5, 6,
    1, 6, 2,

    // Arriba
    4, 5, 1,
    4, 1, 0,

    // Abajo
    3, 2, 6,
    3, 6, 7
  };

  D3D11_BUFFER_DESC indexBufferDescription{};
  indexBufferDescription.ByteWidth = static_cast<UINT>(sizeof(indices));
  indexBufferDescription.Usage = D3D11_USAGE_IMMUTABLE;
  indexBufferDescription.BindFlags = D3D11_BIND_INDEX_BUFFER;

  D3D11_SUBRESOURCE_DATA indexData{};
  indexData.pSysMem = indices;

  result = engine.indexBuffer.CreateBuffer(engine.device, indexBufferDescription, &indexData);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  D3D11_BUFFER_DESC transformBufferDescription{};
  transformBufferDescription.ByteWidth = sizeof(Implementation::TransformBuffer);
  transformBufferDescription.Usage = D3D11_USAGE_DEFAULT;
  transformBufferDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

  result = engine.device.CreateBuffer(&transformBufferDescription, nullptr,
    &engine.transformBuffer);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  result = engine.rasterizerState.init(engine.device, D3D11_FILL_SOLID, D3D11_CULL_NONE,
    false, true);

  if (FAILED(result)) {
    engine.ReleaseResources();
    return false;
  }

  engine.startTime = std::chrono::steady_clock::now();

  return true;
}

/**
 * @brief Ejecuta el ciclo de renderizado de la GPU para el cuadro actual.
 *
 * Limpia el Render Target y el Depth Stencil, calcula las matrices de transformación
 * 3D animadas según el tiempo transcurrido, actualiza el constant buffer y ejecuta
 * las llamadas a la pipeline de pintado (DrawIndexed).
 */
void
Engine::Render() noexcept {
  if (!m_implementation)
    return;

  Implementation& engine = *m_implementation;

  if (!engine.context.getDeviceContextAdress() ||
    !engine.swapChain.getSwapChainAdress() ||
    !engine.renderTarget.getRenderTargetView() ||
    !engine.depthStencilView.getDepthStencilView() ||
    !engine.vertexBuffer.getBuffer() ||
    !engine.transformBuffer ||
    !engine.shaderProgram.m_VertexShader ||
    !engine.shaderProgram.m_PixelShader ||
    !engine.shaderProgram.m_InputLayout.getInputLayout()) {
    return;
  }

  constexpr float
    clearColor[]{
        0.03f,
        0.04f,
        0.08f,
        1.0f
  };

  ID3D11RenderTargetView* rtv = engine.renderTarget.getRenderTargetView();
  engine.context.OMSetRenderTargets(1, &rtv, engine.depthStencilView.getDepthStencilView());

  engine.context.ClearRenderTargetView(engine.renderTarget.getRenderTargetView(), clearColor);

  engine.context.ClearDepthStencilView(engine.depthStencilView.getDepthStencilView(),
    D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

  const auto
    currentTime = std::chrono::steady_clock::now();

  const float elapsedSeconds = std::chrono::duration<float>
    (currentTime - engine.startTime).count();

  using namespace DirectX;

  const XMMATRIX
    world = XMMatrixRotationX(elapsedSeconds * 0.4f) *
    XMMatrixRotationY(elapsedSeconds * 0.8f);

  const XMVECTOR
    cameraPosition = XMVectorSet(0.0f, 1.5f, -5.0f, 1.0f);

  const XMVECTOR
    cameraTarget = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

  const XMVECTOR
    cameraUp = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

  const XMMATRIX
    view = XMMatrixLookAtLH(cameraPosition, cameraTarget, cameraUp);

  const float
    aspectRatio = static_cast<float>(engine.width) /
    static_cast<float>(engine.height);

  const XMMATRIX
    projection = XMMatrixPerspectiveFovLH(XM_PIDIV4, aspectRatio, 0.1f, 100.0f);

  Implementation::TransformBuffer transform{};

  XMStoreFloat4x4(&transform.worldViewProjection,
    XMMatrixTranspose(world * view * projection));

  engine.context.UpdateSubresource(engine.transformBuffer, 0, nullptr, &transform, 0, 0);

  constexpr UINT stride = sizeof(Vertex);
  constexpr UINT offset = 0;

  ID3D11Buffer* vbs[] = { engine.vertexBuffer.getBuffer() };
  engine.context.IASetVertexBuffers(0, 1, vbs, &stride, &offset);

  engine.context.IASetIndexBuffer(engine.indexBuffer.getBuffer(), DXGI_FORMAT_R16_UINT, 0);

  engine.context.IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

  engine.rasterizerState.render(engine.context);

  engine.shaderProgram.render(engine.context);

  engine.context.VSSetConstantBuffers(0, 1, &engine.transformBuffer);

  engine.context.DrawIndexed(36, 0, 0);

  engine.swapChain.Present(1, 0);
}

/**
 * @brief Apaga la instancia y delega la destrucción de los recursos de DirectX al método Pimpl.
 */
void
Engine::Shutdown() noexcept {
  if (m_implementation)
    m_implementation->ReleaseResources();
}