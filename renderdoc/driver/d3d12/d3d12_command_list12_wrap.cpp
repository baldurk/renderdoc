/******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2024-2026 Baldur Karlsson
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 ******************************************************************************/

#include "d3d12_command_list.h"

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::CopyBufferRegions(
    UINT NumRegions, _In_reads_(NumRegions) ID3D12Resource *const *ppDestBuffers,
    _In_reads_(NumRegions) const UINT64 *pDestOffsets,
    _In_reads_(NumRegions) ID3D12Resource *const *ppSourceBuffers,
    _In_reads_(NumRegions) const UINT64 *pSourceOffsets, _In_reads_(NumRegions) const UINT64 *pSizes)
{
  RDCERR("CopyBufferRegions called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::CopyTextureRegions(
    UINT NumCopyDescs, _In_reads_(NumCopyDescs) const D3D12_TEXTURE_COPY_DESC *pCopyDescs)
{
  RDCERR("CopyTextureRegions called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::CopyResources(
    UINT NumSourceDestPairs, _In_reads_(NumSourceDestPairs) ID3D12Resource *const *ppDestResources,
    _In_reads_(NumSourceDestPairs) ID3D12Resource *const *ppSourceResources)
{
  RDCERR("CopyResources called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::CopyTilesAsync(
    _In_ ID3D12Resource *pTiledResource,
    _In_ const D3D12_TILED_RESOURCE_COORDINATE *pTileRegionStartCoordinate,
    _In_ const D3D12_TILE_REGION_SIZE *pTileRegionSize, _In_ ID3D12Resource *pBuffer,
    UINT64 BufferOffset, D3D12_TILE_COPY_FLAGS Flags)
{
  RDCERR("CopyTilesAsync called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::ResolveSubresourceRegionAsync(
    _In_ ID3D12Resource *pDestResource, UINT DestSubresource, UINT DestX, UINT DestY,
    _In_ ID3D12Resource *pSourceResource, UINT SourceSubresource, const D3D12_RECT *pSourceRect,
    DXGI_FORMAT Format, D3D12_RESOLVE_MODE ResolveMode)
{
  RDCERR("ResolveSubresourceRegionAsync called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::ResolveQueryDataAsync(
    _In_ ID3D12QueryHeap *pQueryHeap, D3D12_QUERY_TYPE Type, UINT StartIndex, UINT NumQueries,
    _In_ ID3D12Resource *pDestBuffer, UINT64 DestOffset)
{
  RDCERR("ResolveQueryDataAsync called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::ClearBoundDepthStencilView(
    D3D12_CLEAR_FLAGS ClearFlags, FLOAT Depth, UINT8 Stencil, UINT NumRegions,
    _In_reads_opt_(NumRegions) const D3D12_BOX *pRegions)
{
  RDCERR("ClearBoundDepthStencilView called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::ClearBoundRenderTargetViews(
    UINT RenderTargetMask, _In_reads_(8) const D3D12_CLEAR_DATA *pClearValues,
    _In_reads_opt_(8) const UINT *pNumRegions, _In_reads_opt_(8) const D3D12_BOX *const *ppRegions)
{
  RDCERR("ClearBoundRenderTargetViews called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::ClearTextureSubresources(
    UINT NumClearDescs, _In_reads_(NumClearDescs) const D3D12_CLEAR_TEXTURE_DESC *pClearDescs)
{
  RDCERR("ClearTextureSubresources called but async commands aren't supported!");
}

void STDMETHODCALLTYPE WrappedID3D12GraphicsCommandList::FillBuffers(
    UINT NumFillDescs, _In_reads_(NumFillDescs) const D3D12_FILL_BUFFER_DESC *pFillDescs)
{
  RDCERR("FillBuffers called but async commands aren't supported!");
}
