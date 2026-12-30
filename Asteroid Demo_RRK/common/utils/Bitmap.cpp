#include "Bitmap.h"
#include <cstdlib>
#include <cstring>

//basic constructor
Bitmap::Bitmap()
{
    reset();
}

//constructor loads the bitmap when it is created
Bitmap::Bitmap(char *file)
{
    reset();
    loadBMP(file);
}

//destructor
Bitmap::~Bitmap()
{
    if(colours!=0) 
	{
        delete[] colours;
		colours = 0;
    }
    if(data!=0) 
	{
        delete[] data;
		data = 0;
    }
}

//load a bitmap from a file and represent it correctly
//in memory
bool Bitmap::loadBMP(char *file) 
{
    FILE *in;                  //file stream for reading
    char *tempData;            //temp storage for image data

    //bitmap is not loaded yet
    loaded=false;
    //make sure memory is not lost or double-freed on reload failure
    if(colours!=0) 
	{
        delete[] colours;
        colours = 0;
    }
    if(data!=0) 
	{
        delete[] data;
        data = 0;
    }

    if(file == NULL)
    {
        error = "File not found";
        return false;
    }

    //open the file for reading in binary mode
    in=fopen(file,"rb");

    //if the file does not exist return in error
    if(in==NULL) 
	{
        error="File not found";
        return false;
    }

    //read in the entire BITMAPFILEHEADER
    if(fread(&bmfh,sizeof(BitmapFileHeader),1,in) != 1)
    {
        error="Failed to read bitmap file header";
        fclose(in);
        return false;
    }
    //check for the magic number that says this is a bitmap
    if(bmfh.bfType!=BITMAP_MAGIC_NUMBER) 
	{
        error="File is not in DIB format";
        fclose(in);
        return false;
    }

    //read in the entire BITMAPINFOHEADER
    if(fread(&bmih,sizeof(BitmapInfoHeader),1,in) != 1)
    {
        error="Failed to read bitmap info header";
        fclose(in);
        return false;
    }

    //save the width, height and bits per pixel for external use
    width=bmih.biWidth;
    height=bmih.biHeight;
    bpp=bmih.biBitCount;

    if(width <= 0 || height == 0 || (bpp != 8 && bpp != 24) || bmih.biCompression != 0)
    {
        error="File is not uncompressed 8 or 24 bits per pixel";
        fclose(in);
        return false;
    }

    unsigned int absHeight = static_cast<unsigned int>(std::abs(height));
    byteWidth = padWidth = static_cast<unsigned int>(width) * (static_cast<unsigned int>(bpp) / 8u);
    while(padWidth % 4 != 0)
    {
        padWidth++;
    }

    //size of padded source pixel data on disk
    dataSize = padWidth * absHeight;

    //load the palette for 8 bits per pixel
    if(bpp==8) 
	{
        unsigned int numColours = (bmih.biClrUsed > 0 && bmih.biClrUsed <= 256) ? bmih.biClrUsed : 256u;
        colours = new RGBQuad[256];
        std::memset(colours, 0, sizeof(RGBQuad) * 256);
        if(fread(colours, sizeof(RGBQuad), numColours, in) != numColours)
        {
            error="Failed to read bitmap palette";
            delete[] colours;
            colours = 0;
            fclose(in);
            return false;
        }
    }

    //seek to start of pixel data
    if(fseek(in, static_cast<long>(bmfh.bfOffBits), SEEK_SET) != 0)
    {
        error="Failed to seek to bitmap pixel data";
        fclose(in);
        return false;
    }

    //set up the temporary buffer for the image data
    tempData=new char[dataSize];

    //read in the entire image
    if(fread(tempData,sizeof(char),dataSize,in) != dataSize)
    {
        error="Failed to read bitmap pixel data";
        delete[] tempData;
        fclose(in);
        return false;
    }

    //close the file now that we have all the info
    fclose(in);

    //change format from BGR/indexed to RGB
    if(bpp==8)
	{
    	loaded=convert8(tempData);
   	}
    else if(bpp==24) 
	{
    	loaded=convert24(tempData);
   	}

    //clean up memory
    delete[] tempData;

    if(loaded)
        error="Bitmap loaded";
    else
        error="Failed to convert bitmap data";

    return loaded;
}

//function to set the initial values
void Bitmap::reset(void) 
{
    loaded=false;
    colours=0;
    data=0;
    error="";
    width=0;
    height=0;
    bpp=0;
    byteWidth=0;
    padWidth=0;
    dataSize=0;
    std::memset(&bmfh, 0, sizeof(bmfh));
    std::memset(&bmih, 0, sizeof(bmih));
}

bool Bitmap::convert24(char* tempData) 
{
    int absHeight = std::abs(height);
    unsigned int dstSize = static_cast<unsigned int>(width) * static_cast<unsigned int>(absHeight) * RGB_BYTE_SIZE;
    data = new char[dstSize];

    for(int y = 0; y < absHeight; ++y)
    {
        int dstY = (height > 0) ? y : (absHeight - 1 - y);
        unsigned int srcRow = static_cast<unsigned int>(y) * padWidth;
        unsigned int dstRow = static_cast<unsigned int>(dstY) * static_cast<unsigned int>(width) * RGB_BYTE_SIZE;

        for(int x = 0; x < width; ++x)
        {
            unsigned int srcIdx = srcRow + static_cast<unsigned int>(x) * 3u;
            unsigned int dstIdx = dstRow + static_cast<unsigned int>(x) * 3u;
            data[dstIdx]     = tempData[srcIdx + 2];
            data[dstIdx + 1] = tempData[srcIdx + 1];
            data[dstIdx + 2] = tempData[srcIdx];
        }
    }

    return true;
}

bool Bitmap::convert8(char* tempData) 
{
    if(colours == 0)
        return false;

    int absHeight = std::abs(height);
    unsigned int dstSize = static_cast<unsigned int>(width) * static_cast<unsigned int>(absHeight) * RGB_BYTE_SIZE;
    data = new char[dstSize];

    for(int y = 0; y < absHeight; ++y)
    {
        int dstY = (height > 0) ? y : (absHeight - 1 - y);
        unsigned int srcRow = static_cast<unsigned int>(y) * padWidth;
        unsigned int dstRow = static_cast<unsigned int>(dstY) * static_cast<unsigned int>(width) * RGB_BYTE_SIZE;

        for(int x = 0; x < width; ++x)
        {
            unsigned char idx = static_cast<unsigned char>(tempData[srcRow + static_cast<unsigned int>(x)]);
            unsigned int dstIdx = dstRow + static_cast<unsigned int>(x) * 3u;
            data[dstIdx]     = colours[idx].rgbRed;
            data[dstIdx + 1] = colours[idx].rgbGreen;
            data[dstIdx + 2] = colours[idx].rgbBlue;
        }
    }

    return true;
}
