#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>
#include "GL/glew.h"
#include "../extra/picopng.h"
#include "image.h"
#include "utils.h"
#include "camera.h"
#include "mesh.h"


Image::Image() {
    width = 0; height = 0;
    pixels = NULL;
}

Image::Image(unsigned int width, unsigned int height)
{
    this->width = width;
    this->height = height;
    pixels = new Color[width*height];
    memset(pixels, 0, width * height * sizeof(Color));
}

// Copy constructor
Image::Image(const Image& c)
{
    pixels = NULL;
    width = c.width;
    height = c.height;
    bytes_per_pixel = c.bytes_per_pixel;
    if(c.pixels)
    {
        pixels = new Color[width*height];
        memcpy(pixels, c.pixels, width*height*bytes_per_pixel);
    }
}

// Assign operator
Image& Image::operator = (const Image& c)
{
    if(pixels) delete[] pixels;
    pixels = NULL;

    width = c.width;
    height = c.height;
    bytes_per_pixel = c.bytes_per_pixel;

    if(c.pixels)
    {
        pixels = new Color[width*height*bytes_per_pixel];
        memcpy(pixels, c.pixels, width*height*bytes_per_pixel);
    }
    return *this;
}

Image::~Image()
{
    if(pixels)
        delete[] pixels;
}

void Image::Render()
{
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glDrawPixels(width, height, bytes_per_pixel == 3 ? GL_RGB : GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

// Change image size (the old one will remain in the top-left corner)
void Image::Resize(unsigned int width, unsigned int height)
{
    Color* new_pixels = new Color[width*height];
    unsigned int min_width = this->width > width ? width : this->width;
    unsigned int min_height = this->height > height ? height : this->height;

    for(unsigned int x = 0; x < min_width; ++x)
        for(unsigned int y = 0; y < min_height; ++y)
            new_pixels[ y * width + x ] = GetPixel(x,y);

    delete[] pixels;
    this->width = width;
    this->height = height;
    pixels = new_pixels;
}

// Change image size and scale the content
void Image::Scale(unsigned int width, unsigned int height)
{
    Color* new_pixels = new Color[width*height];

    for(unsigned int x = 0; x < width; ++x)
        for(unsigned int y = 0; y < height; ++y)
            new_pixels[ y * width + x ] = GetPixel((unsigned int)(this->width * (x / (float)width)), (unsigned int)(this->height * (y / (float)height)) );

    delete[] pixels;
    this->width = width;
    this->height = height;
    pixels = new_pixels;
}

Image Image::GetArea(unsigned int start_x, unsigned int start_y, unsigned int width, unsigned int height)
{
    Image result(width, height);
    for(unsigned int x = 0; x < width; ++x)
        for(unsigned int y = 0; y < height; ++y)
        {
            if( (x + start_x) < this->width && (y + start_y) < this->height)
                result.SetPixelUnsafe( x, y, GetPixel(x + start_x,y + start_y) );
        }
    return result;
}

void Image::FlipY()
{
    int row_size = bytes_per_pixel * width;
    Uint8* temp_row = new Uint8[row_size];
#pragma omp simd
    for (int y = 0; y < height * 0.5; y += 1)
    {
        Uint8* pos = (Uint8*)pixels + y * row_size;
        memcpy(temp_row, pos, row_size);
        Uint8* pos2 = (Uint8*)pixels + (height - y - 1) * row_size;
        memcpy(pos, pos2, row_size);
        memcpy(pos2, temp_row, row_size);
    }
    delete[] temp_row;
}

bool Image::LoadPNG(const char* filename, bool flip_y)
{
    std::string sfullPath;
    std::string fname(filename);

    if (!fname.empty() && fname[0] == '/') {
        // Absolute path, use directly
        sfullPath = fname;
    } else {
        // Relative path, prepend your resource folder
        sfullPath = "../../res/" + fname;
    }
    
    std::ifstream file(sfullPath, std::ios::in | std::ios::binary | std::ios::ate);

    // Get filesize
    std::streamsize size = 0;
    if (file.seekg(0, std::ios::end).good()) size = file.tellg();
    if (file.seekg(0, std::ios::beg).good()) size -= file.tellg();

    if (!size){
        std::cerr << "--- Failed to load file: " << sfullPath.c_str() << std::endl;
        return false;
    }

    std::vector<unsigned char> buffer;

    // Read contents of the file into the vector
    if (size > 0)
    {
        buffer.resize((size_t)size);
        file.read((char*)(&buffer[0]), size);
    }
    else
        buffer.clear();

    std::vector<unsigned char> out_image;

    if (decodePNG(out_image, width, height, buffer.empty() ? 0 : &buffer[0], (unsigned long)buffer.size(), true) != 0){
        std::cerr << "--- Failed to load file: " << sfullPath.c_str() << std::endl;
        return false;
    }

    size_t bufferSize = out_image.size();
    unsigned int originalBytesPerPixel = (unsigned int)bufferSize / (width * height);
    
    // Force 3 channels
    bytes_per_pixel = 3;

    if (originalBytesPerPixel == 3) {
        if (pixels) delete[] pixels;
        pixels = new Color[bufferSize];
        memcpy(pixels, &out_image[0], bufferSize);
    }
    else if (originalBytesPerPixel == 4) {
        if (pixels) delete[] pixels;

        unsigned int newBufferSize = width * height * bytes_per_pixel;
        pixels = new Color[newBufferSize];

        unsigned int k = 0;
        for (unsigned int i = 0; i < bufferSize; i += originalBytesPerPixel) {
            pixels[k] = Color(out_image[i], out_image[i + 1], out_image[i + 2]);
            k++;
        }
    }

    // Flip pixels in Y
    if (flip_y)
        FlipY();

    std::cout << "+++ File loaded: " << sfullPath.c_str() << std::endl;

    return true;
}

// Loads an image from a TGA file
bool Image::LoadTGA(const char* filename, bool flip_y)
{
    unsigned char TGAheader[12] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned char TGAcompare[12];
    unsigned char header[6];
    unsigned int imageSize;
    unsigned int bytesPerPixel;

    std::string sfullPath = absResPath( filename );

    FILE * file = fopen( sfullPath.c_str(), "rb");
       if ( file == NULL || fread(TGAcompare, 1, sizeof(TGAcompare), file) != sizeof(TGAcompare) ||
        memcmp(TGAheader, TGAcompare, sizeof(TGAheader)) != 0 ||
        fread(header, 1, sizeof(header), file) != sizeof(header))
    {
        std::cerr << "--- File not found: " << sfullPath.c_str() << std::endl;
        if (file == NULL)
            return NULL;
        else
        {
            fclose(file);
            return NULL;
        }
    }

    TGAInfo* tgainfo = new TGAInfo;
    
    tgainfo->width = header[1] * 256 + header[0];
    tgainfo->height = header[3] * 256 + header[2];
    
    if (tgainfo->width <= 0 || tgainfo->height <= 0 || (header[4] != 24 && header[4] != 32))
    {
        std::cerr << "--- Failed to load file: " << sfullPath.c_str() << std::endl;
        fclose(file);
        delete tgainfo;
        return NULL;
    }
    
    tgainfo->bpp = header[4];
    bytesPerPixel = tgainfo->bpp / 8;
    imageSize = tgainfo->width * tgainfo->height * bytesPerPixel;
    
    tgainfo->data = new unsigned char[imageSize];
    
    if (tgainfo->data == NULL || fread(tgainfo->data, 1, imageSize, file) != imageSize)
    {
        std::cerr << "--- Failed to load file: " << sfullPath.c_str() << std::endl;

        if (tgainfo->data != NULL)
            delete[] tgainfo->data;
            
        fclose(file);
        delete tgainfo;
        return false;
    }

    fclose(file);

    // Save info in image
    if(pixels)
        delete[] pixels;

    width = tgainfo->width;
    height = tgainfo->height;
    pixels = new Color[width*height];

    // Convert to float all pixels
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            unsigned int pos = y * width * bytesPerPixel + x * bytesPerPixel;
            // Make sure we don't access out of memory
            if( (pos < imageSize) && (pos + 1 < imageSize) && (pos + 2 < imageSize))
                SetPixelUnsafe(x, height - y - 1, Color(tgainfo->data[pos + 2], tgainfo->data[pos + 1], tgainfo->data[pos]));
        }
    }

    // Flip pixels in Y
    if (flip_y)
        FlipY();

    delete[] tgainfo->data;
    delete tgainfo;

    std::cout << "+++ File loaded: " << sfullPath.c_str() << std::endl;

    return true;
}

// Saves the image to a TGA file
bool Image::SaveTGA(const char* filename)
{
    unsigned char TGAheader[12] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    std::string fullPath = absResPath(filename);
    FILE *file = fopen(fullPath.c_str(), "wb");
    if ( file == NULL )
    {
        std::cerr << "--- Failed to save file: " << fullPath.c_str() << std::endl;
        return false;
    }

    unsigned short header_short[3];
    header_short[0] = width;
    header_short[1] = height;
    unsigned char* header = (unsigned char*)header_short;
    header[4] = 24;
    header[5] = 0;

    fwrite(TGAheader, 1, sizeof(TGAheader), file);
    fwrite(header, 1, 6, file);

    // Convert pixels to unsigned char
    unsigned char* bytes = new unsigned char[width*height*3];
    for(unsigned int y = 0; y < height; ++y)
        for(unsigned int x = 0; x < width; ++x)
        {
            Color c = pixels[y*width+x];
            unsigned int pos = (y*width+x)*3;
            bytes[pos+2] = c.r;
            bytes[pos+1] = c.g;
            bytes[pos] = c.b;
        }

    fwrite(bytes, 1, width*height*3, file);
    fclose(file);

    delete[] bytes;

    std::cout << "+++ File saved: " << fullPath.c_str() << std::endl;

    return true;
}

//Draw line function
void Image::DrawLineDDA(int x0, int y0, int x1, int y1, const Color& c0){

    int dx = x1 - x0;
    int dy = y1 - y0;

    //Calculate the maximum difference, to make sure code isn't undersampling
    int steps = std::max(std::abs(dx), std::abs(dy));

    //Avoid division by 0 when dx = 0
    if (steps == 0){
        SetPixel(x0, y0, c0);
        return;
    }

    //Calculating the increase per step of x and y
    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = (float)x0;
    float y = (float)y0;

    //Sampling for each pixel until arriving to endpoint
    for (int i = 0; i <= steps; ++i){
        SetPixel((int)std::round(x), (int)std::round(y), c0);
            x += xInc;
            y += yInc;
    }
}

//Draw rectangle and fill it
void Image::DrawRect(int x, int y, int w, int h, const Color& borderColor, int borderWidth, bool isFilled, const Color& fillColor){
    //Drawing boundarie lines
    
    for(int i = x; i < x + w; i++){
        for(int j = y - borderWidth; j < y + borderWidth; j++){
            SetPixel(i, j, borderColor);
            SetPixel(i, j + h, borderColor);
        }
    }
    
    for(int i = y; i < y + h; i++){
        for(int j = x - borderWidth; j < x + borderWidth; j++){
            SetPixel(j, i, borderColor);
            SetPixel(j + w, i, borderColor);
        }
    }

    if(isFilled == true){
        for(int x1 = x + borderWidth; x1 <= x + w - borderWidth; x1++){
            for(int y1 = y + borderWidth; y1 <= y + h - borderWidth; y1++){
                SetPixel(x1, y1, fillColor);
            }
        }
    }
}


void Image::ScanLineDDA(int x0, int y0, int x1, int y1, std::vector<Cell>& table)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int steps = std::max(std::abs(dx), std::abs(dy));

    // Optional (common in AET fill): ignore horizontal edges for the table
    // if (dy == 0) return;

    if (steps == 0) {
        if (0 <= y0 && y0 < height && 0 <= x0 && x0 < width) {
            table[y0].x_min = std::min(table[y0].x_min, x0);
            table[y0].x_max = std::max(table[y0].x_max, x0);
        }
        return;
    }

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = (float)x0;
    float y = (float)y0;

    for (int i = 0; i <= steps; ++i) {
        int xi = (int)std::round(x);
        int yi = (int)std::round(y);

        if (0 <= yi && yi < height && 0 <= xi && xi < width) {
            table[yi].x_min = std::min(table[yi].x_min, xi);
            table[yi].x_max = std::max(table[yi].x_max, xi);
        }

        x += xInc;
        y += yInc;
    }
}

void Image::DrawTriangle(const Vector2& p0, const Vector2& p1, const Vector2& p2,
    const Color& borderColor, bool isFilled, const Color& fillColor)
{
    //Draw lines
    DrawLineDDA((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, borderColor);
    DrawLineDDA((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y, borderColor);
    DrawLineDDA((int)p2.x, (int)p2.y, (int)p0.x, (int)p0.y, borderColor);

    //If the triangle is filled run the code to fill
    if (!isFilled) return;

    //Initializing table
    Cell value = { (int)width, -1 };
    std::vector<Cell> table(height, value);

    //Scanning the three lines to update the table
    ScanLineDDA((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, table);
    ScanLineDDA((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y, table);
    ScanLineDDA((int)p2.x, (int)p2.y, (int)p0.x, (int)p0.y, table);

    //Checking just which rows we'll need to draw
    int yMin = (int)std::ceil(std::min({ p0.y, p1.y, p2.y }));
    int yMax = (int)std::floor(std::max({ p0.y, p1.y, p2.y }));

    // Clamp to buffer for height
    int NormalHeight = (int)height;
    yMin = std::max(0, yMin);
    yMax = std::min(NormalHeight - 1, yMax);

    //Iterating over every drawable row
    for (int y = yMin; y <= yMax; ++y) {

        int xStart = table[y].x_min + 1;
        int xEnd = table[y].x_max - 1;

        // Clamp to buffer for width
        xStart = std::max(0, xStart);
        int NormalWidth= (int)width;
        xEnd = std::min(NormalWidth - 1, xEnd);

        //Drawing every pixel inside the min and max bounds
        for (int x = xStart; x <= xEnd; ++x) {
            SetPixel(x, y, fillColor);
        }
    }
}

void Image::DrawTriangleInterpolated(const Vector3& p0, const Vector3& p1, const Vector3& p2, const Color& c0, const Color& c1, const Color& c2, FloatImage* zbuffer, eRenderMode2 mode2){
    
    //Initializing table
    Cell value = { (int)width, -1 };
    std::vector<Cell> table(height, value);

    //Scanning the three lines to update the table
    ScanLineDDA((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, table);
    ScanLineDDA((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y, table);
    ScanLineDDA((int)p2.x, (int)p2.y, (int)p0.x, (int)p0.y, table);

    //Checking just which rows we'll need to draw
    int yMin = (int)std::ceil(std::min({ p0.y, p1.y, p2.y }));
    int yMax = (int)std::floor(std::max({ p0.y, p1.y, p2.y }));

    // Clamp to buffer for height
    int NormalHeight = (int)height;
    yMin = std::max(0, yMin);
    yMax = std::min(NormalHeight - 1, yMax);
    
    //compute denominator to later compute weights
    float denom = (p1.y - p2.y)*(p0.x - p2.x) + (p2.x - p1.x)*(p0.y - p2.y);
    
    //Iterating over every drawable row
    for (int y = yMin; y <= yMax; ++y) {

        int xStart = table[y].x_min;
        int xEnd = table[y].x_max;

        // Clamp to buffer for width
        xStart = std::max(0, xStart);
        int NormalWidth= (int)width;
        xEnd = std::min(NormalWidth - 1, xEnd);

        //Drawing every pixel inside the min and max bounds
        for (int x = xStart; x <= xEnd; ++x) {
            float u0 = ((p1.y - p2.y)*(x - p2.x) + (p2.x - p1.x)*(y - p2.y))/denom;
            float u1 = ((p2.y - p0.y)*(x - p2.x) + (p0.x - p2.x)*(y - p2.y))/denom;
            float u2 = 1 - u0 - u1;
            float z = u0 * p0.z + u1 * p1.z + u2 * p2.z;
            
            if(mode2 == eRenderMode2::OCCLUSION){
                if (u0 >= 0 && u1 >= 0 && u2 >= 0){
                    if(zbuffer->GetPixel(x, y) > z){
                        zbuffer->SetPixel(x, y, z);
                        Color c = c0 * u0 + c1 * u1 + c2 * u2;
                        SetPixel(x, y, c);
                    }
                }
            }
            else{
                if (u0 >= 0 && u1 >= 0 && u2 >= 0) {
                    Color c = c0 * u0 + c1 * u1 + c2 * u2;
                    SetPixel(x, y, c);
                }
            }
        }
    }
}

void Image::DrawTriangleInterpolated(const Vector3& p0, const Vector3& p1, const Vector3& p2, const Color& c0, const Color& c1, const Color& c2, const Vector2& uv0, const Vector2& uv1, const Vector2& uv2, const Image& texture, FloatImage* zbuffer, eRenderMode2 mode2) {
    
    //Initializing table
    Cell value = { (int)width, -1 };
    std::vector<Cell> table(height, value);

    //Scanning the three lines to update the table
    ScanLineDDA((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, table);
    ScanLineDDA((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y, table);
    ScanLineDDA((int)p2.x, (int)p2.y, (int)p0.x, (int)p0.y, table);

    //Checking just which rows we'll need to draw
    int yMin = (int)std::ceil(std::min({ p0.y, p1.y, p2.y }));
    int yMax = (int)std::floor(std::max({ p0.y, p1.y, p2.y }));

    // Clamp to buffer for height
    int NormalHeight = (int)height;
    yMin = std::max(0, yMin);
    yMax = std::min(NormalHeight - 1, yMax);
    
    //compute denominator to later compute weights
    float denom = (p1.y - p2.y)*(p0.x - p2.x) + (p2.x - p1.x)*(p0.y - p2.y);
    
    //Iterating over every drawable row
    for (int y = yMin; y <= yMax; ++y) {

        int xStart = table[y].x_min;
        int xEnd = table[y].x_max;

        // Clamp to buffer for width
        xStart = std::max(0, xStart);
        int NormalWidth= (int)width;
        xEnd = std::min(NormalWidth - 1, xEnd);

        //Drawing every pixel inside the min and max bounds
        for (int x = xStart; x <= xEnd; ++x) {
            float u0 = ((p1.y - p2.y)*(x - p2.x) + (p2.x - p1.x)*(y - p2.y))/denom;
            float u1 = ((p2.y - p0.y)*(x - p2.x) + (p0.x - p2.x)*(y - p2.y))/denom;
            float u2 = 1 - u0 - u1;
            // interpolate UV
            Vector2 uv_pixel = (uv0 * u0 + uv1 * u1 + uv2 * u2)/(u0+u1+u2);

            // map to texture coordinates
            int texX = clamp(int(uv_pixel.x * (texture.width - 1)), 0, texture.width - 1);
            int texY = clamp(int(uv_pixel.y * (texture.height - 1)), 0, texture.height - 1);

            // sample color
            Color texColor = texture.GetPixel(texX, texY);
            
            if(mode2 == eRenderMode2::OCCLUSION){
                float z = u0 * p0.z + u1 * p1.z + u2 * p2.z;
                if (u0 >= 0 && u1 >= 0 && u2 >= 0){
                    if(zbuffer->GetPixel(x, y) > z){
                        zbuffer->SetPixel(x, y, z);
                        SetPixel(x, y, texColor);
                    }
                }
            }
            else{
                // interpolate UV
                Vector2 uv_pixel = uv0 * u0 + uv1 * u1 + uv2 * u2;

                // map to texture coordinates
                int texX = clamp(int(uv_pixel.x * (texture.width - 1)), 0, texture.width - 1);
                int texY = clamp(int(uv_pixel.y * (texture.height - 1)), 0, texture.height - 1);

                // sample color
                Color texColor = texture.GetPixel(texX, texY);
                
                if (u0 >= 0 && u1 >= 0 && u2 >= 0) {
                    SetPixel(x, y, texColor);
                }
            }
        }
    }
}

void Image::DrawTriangleTexturedFlat(const Vector3& p0, const Vector3& p1, const Vector3& p2, const Vector2& uv0, const Image& texture, FloatImage* zbuffer, eRenderMode2 mode2) {
    // Initialize table for scanline filling
    Cell value = { (int)width, -1 };
    std::vector<Cell> table(height, value);

    ScanLineDDA((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, table);
    ScanLineDDA((int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y, table);
    ScanLineDDA((int)p2.x, (int)p2.y, (int)p0.x, (int)p0.y, table);

    int yMin = std::max(0, (int)std::ceil(std::min({ p0.y, p1.y, p2.y })));
    int yMax = std::min((int)height - 1, (int)std::floor(std::max({ p0.y, p1.y, p2.y })));

    // Sample the texture color at uv0 (or centroid)
    int texX = clamp(int(uv0.x * (texture.width - 1)), 0, texture.width - 1);
    int texY = clamp(int(uv0.y * (texture.height - 1)), 0, texture.height - 1);
    Color flatColor = texture.GetPixel(texX, texY);

    // Fill the triangle with the same color
    for (int y = yMin; y <= yMax; ++y) {
        int xStart = std::max(0, table[y].x_min);
        int xEnd = std::min((int)width - 1, table[y].x_max);

        for (int x = xStart; x <= xEnd; ++x) {
            float z = (p0.z + p1.z + p2.z) / 3.0f; // optional: use centroid z
            if (mode2 == eRenderMode2::OCCLUSION) {
                if (zbuffer->GetPixel(x, y) > z) {
                    zbuffer->SetPixel(x, y, z);
                    SetPixel(x, y, flatColor);
                }
            } else {
                SetPixel(x, y, flatColor);
            }
        }
    }
}


//Draw image function
void Image::DrawImage(const Image& image, int x, int y) {
    for (int iy = 0; iy < image.height; iy++) {
        for (int ix = 0; ix < image.width; ix++) {
            int xPos = x + ix;
            int yPos = y + iy;

            //Check if in bounds
            if (xPos > 0 && xPos < width && yPos > 0 && yPos < height) {
                //Drawing pixel in position
                SetPixel(xPos, yPos, image.GetPixel(ix, iy));
            }
        }
    }
}

#ifndef IGNORE_LAMBDAS

// You can apply and algorithm for two images and store the result in the first one
// ForEachPixel( img, img2, [](Color a, Color b) { return a + b; } );
template <typename F>
void ForEachPixel(Image& img, const Image& img2, F f) {
    for(unsigned int pos = 0; pos < img.width * img.height; ++pos)
        img.pixels[pos] = f( img.pixels[pos], img2.pixels[pos] );
}

#endif

FloatImage::FloatImage(unsigned int width, unsigned int height)
{
    this->width = width;
    this->height = height;
    pixels = new float[width * height];
    memset(pixels, 0, width * height * sizeof(float));
}

// Copy constructor
FloatImage::FloatImage(const FloatImage& c) {
    pixels = NULL;

    width = c.width;
    height = c.height;
    if (c.pixels)
    {
        pixels = new float[width * height];
        memcpy(pixels, c.pixels, width * height * sizeof(float));
    }
}

// Assign operator
FloatImage& FloatImage::operator = (const FloatImage& c)
{
    if (pixels) delete[] pixels;
    pixels = NULL;

    width = c.width;
    height = c.height;
    if (c.pixels)
    {
        pixels = new float[width * height * sizeof(float)];
        memcpy(pixels, c.pixels, width * height * sizeof(float));
    }
    return *this;
}

FloatImage::~FloatImage()
{
    if (pixels)
        delete[] pixels;
}

// Change image size (the old one will remain in the top-left corner)
void FloatImage::Resize(unsigned int width, unsigned int height)
{
    float* new_pixels = new float[width * height];
    unsigned int min_width = this->width > width ? width : this->width;
    unsigned int min_height = this->height > height ? height : this->height;

    for (unsigned int x = 0; x < min_width; ++x)
        for (unsigned int y = 0; y < min_height; ++y)
            new_pixels[y * width + x] = GetPixel(x, y);

    delete[] pixels;
    this->width = width;
    this->height = height;
    pixels = new_pixels;
}
