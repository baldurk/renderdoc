/******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2023-2026 Baldur Karlsson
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

cbuffer CopyPixelShaderInput : register(b0)
{
  uint4 src_coord;    // x, y, mip/sample, slice

  uint dst_slot;
  bool copy_depth;
  bool copy_stencil;

  bool multisampled;
  bool is_float;
  bool is_uint;
  bool is_int;
};

Texture2DArray<float> copyin_depth : register(t0);
Texture2DArray<uint> copyin_stencil : register(t1);

Texture2DMSArray<float> copyin_depth_ms : register(t2);
Texture2DMSArray<uint2> copyin_stencil_ms : register(t3);

Texture2DArray<float4> copyin_float : register(t4);
Texture2DMSArray<float4> copyin_float_ms : register(t5);

Texture2DArray<uint4> copyin_uint : register(t6);
Texture2DMSArray<uint4> copyin_uint_ms : register(t7);

Texture2DArray<int4> copyin_int : register(t8);
Texture2DMSArray<int4> copyin_int_ms : register(t9);

RWBuffer<float> copyout_depth : register(u0);
RWBuffer<uint> copyout_stencil : register(u1);
RWBuffer<float> copyout_float : register(u2);
RWBuffer<uint> copyout_uint : register(u3);
RWBuffer<int> copyout_int : register(u4);

[numthreads(1, 1, 1)] void RENDERDOC_PixelHistoryUnused() { copyout_depth[dst_slot] = -1.0f; }

    [numthreads(1, 1, 1)] void RENDERDOC_PixelHistoryCopyPixel()
{
  if(multisampled)
  {
    if(copy_depth)
    {
      float val = copyin_depth_ms.Load(uint3(src_coord.xy, src_coord.w), src_coord.z);
      copyout_depth[dst_slot] = val;
    }
    else if(copy_stencil)
    {
      uint val = copyin_stencil_ms.Load(uint3(src_coord.xy, src_coord.w), src_coord.z).g;
      copyout_stencil[dst_slot] = val;
    }
    else
    {
      if(is_float)
      {
        float4 val = copyin_float_ms.Load(uint3(src_coord.xy, src_coord.w), src_coord.z);
        copyout_float[dst_slot] = val.x;
        copyout_float[dst_slot + 1] = val.y;
        copyout_float[dst_slot + 2] = val.z;
        copyout_float[dst_slot + 3] = val.w;
      }
      else if(is_uint)
      {
        uint4 val = copyin_uint_ms.Load(uint3(src_coord.xy, src_coord.w), src_coord.z);
        copyout_uint[dst_slot] = val.x;
        copyout_uint[dst_slot + 1] = val.y;
        copyout_uint[dst_slot + 2] = val.z;
        copyout_uint[dst_slot + 3] = val.w;
      }
      else if(is_int)
      {
        int4 val = copyin_int_ms.Load(uint3(src_coord.xy, src_coord.w), src_coord.z);
        copyout_int[dst_slot] = val.x;
        copyout_int[dst_slot + 1] = val.y;
        copyout_int[dst_slot + 2] = val.z;
        copyout_int[dst_slot + 3] = val.w;
      }
    }
  }
  else
  {
    if(copy_depth)
    {
      float val = copyin_depth.mips[src_coord.z][uint3(src_coord.xy, src_coord.w)];
      copyout_depth[dst_slot] = val;
    }
    else if(copy_stencil)
    {
      uint val = copyin_stencil.mips[src_coord.z][uint3(src_coord.xy, src_coord.w)];
      copyout_stencil[dst_slot] = val;
    }
    else
    {
      if(is_float)
      {
        float4 val = copyin_float.mips[src_coord.z][uint3(src_coord.xy, src_coord.w)];
        copyout_float[dst_slot] = val.x;
        copyout_float[dst_slot + 1] = val.y;
        copyout_float[dst_slot + 2] = val.z;
        copyout_float[dst_slot + 3] = val.w;
      }
      else if(is_uint)
      {
        uint4 val = copyin_uint.mips[src_coord.z][uint3(src_coord.xy, src_coord.w)];
        copyout_uint[dst_slot] = val.x;
        copyout_uint[dst_slot + 1] = val.y;
        copyout_uint[dst_slot + 2] = val.z;
        copyout_uint[dst_slot + 3] = val.w;
      }
      else if(is_int)
      {
        int4 val = copyin_int.mips[src_coord.z][uint3(src_coord.xy, src_coord.w)];
        copyout_int[dst_slot] = val.x;
        copyout_int[dst_slot + 1] = val.y;
        copyout_int[dst_slot + 2] = val.z;
        copyout_int[dst_slot + 3] = val.w;
      }
    }
  }
}

#if defined(TYPE_VARIANT) && TYPE_VARIANT == 1

uint4 RENDERDOC_PrimitiveIDPS(uint prim : SV_PrimitiveID) : SV_Target0
{
  return prim.xxxx;
}

#elif defined(TYPE_VARIANT) && TYPE_VARIANT == 2

int4 RENDERDOC_PrimitiveIDPS(uint prim : SV_PrimitiveID) : SV_Target0
{
  return int4(prim.xxxx);
}

#else

float4 RENDERDOC_PrimitiveIDPS(uint prim : SV_PrimitiveID) : SV_Target0
{
  return asfloat(prim).xxxx;
}

#endif

#if defined(TYPE_VARIANT) && TYPE_VARIANT == 1

#define OUT_TYPE uint4
#define MAKE_COL(x, y, z, w) uint4(0, 0, 0, 0)

#elif defined(TYPE_VARIANT) && TYPE_VARIANT == 2

#define OUT_TYPE int4
#define MAKE_COL(x, y, z, w) int4(0, 0, 0, 0)

#else

#define OUT_TYPE float4
#define MAKE_COL(x, y, z, w) float4(x, y, z, w)

#endif

struct SelectedOutput
{
#if RT == 0
  OUT_TYPE col : SV_Target0;
#elif RT == 1
  OUT_TYPE col : SV_Target1;
#elif RT == 2
  OUT_TYPE col : SV_Target2;
#elif RT == 3
  OUT_TYPE col : SV_Target3;
#elif RT == 4
  OUT_TYPE col : SV_Target4;
#elif RT == 5
  OUT_TYPE col : SV_Target5;
#elif RT == 6
  OUT_TYPE col : SV_Target6;
#elif RT == 7
  OUT_TYPE col : SV_Target7;
#else
  OUT_TYPE col;
#endif
};

SelectedOutput RENDERDOC_PixelHistoryFixedColPS()
{
  SelectedOutput OUT = (SelectedOutput)0;

  OUT_TYPE color = MAKE_COL(0.1f, 0.2f, 0.3f, 0.4f);
  OUT.col = color;

  return OUT;
}
