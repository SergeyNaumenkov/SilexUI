#include "DrawManager.h"
#include <vector>

template<typename Object>
void SafeRelease(Object obj)
{
    if (obj)
    {
        obj->Release();
        obj = nullptr;
    }
}

constexpr int Max_vertices_per_buffer = 0x400;  // 1024 вершины
constexpr int Max_indices_per_buffer = 0x600;   // 1536 индексов

DrawManager::DrawManager()
    : mVertexBuffer(nullptr)
    , mIndexBuffer(nullptr)
    , mCurrentVertexData(nullptr)
    , mRenderDevice(nullptr)
    , mRenderDeviceContext(nullptr)
    , mTotalVerticesCount(0)
    , mFirstVertex(0)
    , mIsBufferLocked(false)
{
}

DrawManager::~DrawManager()
{
    SafeRelease(mVertexBuffer);
    SafeRelease(mIndexBuffer);
}

bool DrawManager::Initialize(ID3D11Device1* device, ID3D11DeviceContext1* context)
{
    mRenderDevice = device;
    mRenderDeviceContext = context;

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.ByteWidth = sizeof(Vertex) * Max_vertices_per_buffer;
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = mRenderDevice->CreateBuffer(&vbDesc, nullptr, &mVertexBuffer);
    if (FAILED(hr)) return false;

    std::vector<unsigned int> indices(Max_indices_per_buffer);

    for (int i = 0; i < Max_vertices_per_buffer; i += 4)
    {
        int idx = (i / 4) * 6;  
        indices[idx + 0] = i + 0;
        indices[idx + 1] = i + 1;
        indices[idx + 2] = i + 2;

        indices[idx + 3] = i + 0;
        indices[idx + 4] = i + 2;
        indices[idx + 5] = i + 3;
    }

    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.ByteWidth = sizeof(unsigned int) * Max_indices_per_buffer;
    ibDesc.Usage = D3D11_USAGE_IMMUTABLE;
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = indices.data();

    hr = mRenderDevice->CreateBuffer(&ibDesc, &initData, &mIndexBuffer);
    if (FAILED(hr)) return false;

    return true;
}

void DrawManager::LockBuffer()
{
    if (mIsBufferLocked || !mVertexBuffer) return;

    D3D11_MAP mapMode = (mFirstVertex > 0) ?
        D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = mRenderDeviceContext->Map(mVertexBuffer, 0, mapMode, 0, &mapped);
    if (FAILED(hr)) return;

    // Указатель на свободное место в буфере
    mCurrentVertexData = (Vertex*)mapped.pData + mFirstVertex;
    mIsBufferLocked = true;
    mTotalVerticesCount = 0;  // Сбрасываем счетчик для новой порции
}

void DrawManager::UnlockBuffer()
{
    if (!mIsBufferLocked || !mVertexBuffer) return;

    mRenderDeviceContext->Unmap(mVertexBuffer, 0);
    mIsBufferLocked = false;
    mCurrentVertexData = nullptr;  // Важно!
}

void DrawManager::AddColorVertex(float x, float y, unsigned long color)
{
    if (!mIsBufferLocked || !mCurrentVertexData) return;

    // Проверка переполнения (должна быть в рендерере)
    if (mTotalVerticesCount >= Max_vertices_per_buffer - mFirstVertex) {
        // Сигнал рендереру, что нужно сделать Flush
        return;
    }

    mCurrentVertexData[mTotalVerticesCount] = Vertex{
        Float3(x, y, 0.0f),
        Float2(0.0f, 0.0f),
        color
    };

    mTotalVerticesCount++;
}

// Add textured vertex
void DrawManager::AddTextureVertex(float x, float y, float u, float v, unsigned long color)
{
    if (!mIsBufferLocked || !mCurrentVertexData) 
        return;

    // Проверка переполнения (должна быть в рендерере)
    if (mTotalVerticesCount >= Max_vertices_per_buffer - mFirstVertex) {
        // Сигнал рендереру, что нужно сделать Flush
        return;
    }

    mCurrentVertexData[mTotalVerticesCount] = Vertex{
        Float3(x, y, 0.0f),
        Float2(u, v),
        color
    };

    mTotalVerticesCount++;
}

bool DrawManager::IsOverflow()
{
    return (mFirstVertex + mTotalVerticesCount + 4 > Max_vertices_per_buffer);
}

void DrawManager::ResetCounters()
{
    mFirstVertex = 0;
    mTotalVerticesCount = 0;
}

void DrawManager::AccumulateCounters()
{
    mFirstVertex += mTotalVerticesCount;
    mTotalVerticesCount = 0;

    // Если дошли до конца буфера - начинаем сначала
    if (mFirstVertex >= Max_vertices_per_buffer) {
        mFirstVertex = 0;
    }
}

// Геттеры
const int DrawManager::GetTotalVerticesCount() { return mTotalVerticesCount; }
const int DrawManager::GetFirstVertex() { return mFirstVertex; }
ID3D11Buffer* DrawManager::GetVertexBuffer() { return mVertexBuffer; }
ID3D11Buffer* DrawManager::GetIndexBuffer() { return mIndexBuffer; }