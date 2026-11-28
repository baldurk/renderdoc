/******************************************************************************
 * The MIT License (MIT)
 *
 * Copyright (c) 2020-2026 Baldur Karlsson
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

#include "glsl_globals.h"

#if defined(UINT_VARIANT)

#define COL_TYPE uvec4

#elif defined(SINT_VARIANT)

#define COL_TYPE ivec4

#else

#define COL_TYPE vec4

#endif

IO_LOCATION(0) out COL_TYPE color_out;

void main(void)
{
#if defined(UINT_VARIANT)
  color_out = uvec4(gl_PrimitiveID);
#elif defined(SINT_VARIANT)
  color_out = ivec4(gl_PrimitiveID);
#elif defined(INT_BITS_TO_FLOAT_NOT_SUPPORTED)
  color_out = vec4(float(gl_PrimitiveID));
#else
  color_out = vec4(intBitsToFloat(gl_PrimitiveID));
#endif
}
