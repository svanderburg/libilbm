/*
 * Copyright (c) 2012 Sander van der Burg
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so, 
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#include "faultyilbmdatatest.h"
#include <string.h>
#include "ilbmimage.h"
#include "ilbm.h"
#include "byterun.h"

static ILBM_BitMapHeader *createTestBitMapHeader(void)
{
    ILBM_BitMapHeader *bitMapHeader = ILBM_createBitMapHeader();

    bitMapHeader->w = 16;
    bitMapHeader->h = 1;
    bitMapHeader->x = 0;
    bitMapHeader->y = 0;
    bitMapHeader->nPlanes = 1;
    bitMapHeader->masking = ILBM_MSK_NONE;
    bitMapHeader->compression = ILBM_CMP_BYTE_RUN;
    bitMapHeader->transparentColor = 0;
    bitMapHeader->xAspect = 20;
    bitMapHeader->yAspect = 22;
    bitMapHeader->pageWidth = 320;
    bitMapHeader->pageHeight = 200;

    return bitMapHeader;
}

static ILBM_ColorMap *createTestColorMap(void)
{
    ILBM_ColorRegister *colorRegister;
    ILBM_ColorMap *colorMap = ILBM_createColorMap();

    colorRegister = ILBM_addColorRegisterInColorMap(colorMap);
    colorRegister->red = 0;
    colorRegister->green = 0;
    colorRegister->blue = 0;

    colorRegister = ILBM_addColorRegisterInColorMap(colorMap);
    colorRegister->red = 0xff;
    colorRegister->green = 0xff;
    colorRegister->blue = 0xff;

    return colorMap;
}

static IFF_RawChunk *createTestBody(const ILBM_Image *image, IFF_UByte *chunkData, IFF_Long chunkDataLength)
{
    IFF_RawChunk *body = (IFF_RawChunk*)IFF_createRawChunk(ILBM_ID_BODY, chunkDataLength);
    memcpy(body->chunkData, chunkData, chunkDataLength * sizeof(IFF_UByte));
    return body;
}

static ILBM_Image *createFaultyTestImage(IFF_UByte *chunkData, IFF_Long chunkDataLength)
{
    /* Create image */
    ILBM_Image *image = ILBM_createImage(ILBM_ID_ILBM);

    image->bitMapHeader = createTestBitMapHeader();
    image->colorMap = createTestColorMap();
    image->body = createTestBody(image, chunkData, chunkDataLength);

    /* Return generated image */
    return image;
}

static IFF_Long computeBodyChunkSize(const ILBM_Image *image)
{
    unsigned int rowSize = ILBM_calculateRowSize(image) * image->bitMapHeader->nPlanes;
    return rowSize * image->bitMapHeader->h;
}

IFF_Bool IFF_testImageWithFaultyData(IFF_UByte *chunkData, IFF_Long chunkDataLength)
{
    IFF_Bool result;
    ILBM_Image *image = createFaultyTestImage(chunkData, chunkDataLength);
    IFF_Form *form = ILBM_convertImageToForm(image); /* Convert image to form */

    /* Uncompress the body */
    ILBM_unpackByteRun(image);

    /* Check if the uncompressed size is correct */
    result = image->body->chunkSize == computeBodyChunkSize(image);

    /* Free stuff */
    ILBM_freeImage(image);
    ILBM_free((IFF_Chunk*)form);

    return result;
}
