#include <stdio.h>
#include <stdint.h>

int main(void)
{
    // Test the color conversion with the actual pixel values from zlij1.png
    uint8_t pixel[4] = {0, 168, 193, 255}; // R, G, B, A from first pixel
    
    // Test different color formats
    uint32_t color1 = (pixel[3] << 24) | (pixel[0] << 16) | (pixel[1] << 8) | pixel[2]; // RGBA
    uint32_t color2 = (pixel[3] << 24) | (pixel[2] << 16) | (pixel[1] << 8) | pixel[0]; // BGRA
    uint32_t color3 = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3]; // ARGB
    
    printf("Pixel values: R=%d, G=%d, B=%d, A=%d\n", pixel[0], pixel[1], pixel[2], pixel[3]);
    printf("RGBA format: 0x%08X\n", color1);
    printf("BGRA format: 0x%08X\n", color2);
    printf("ARGB format: 0x%08X\n", color3);
    
    // Extract components from each format
    printf("\nRGBA breakdown: A=%d, R=%d, G=%d, B=%d\n", 
           (color1 >> 24) & 0xFF, (color1 >> 16) & 0xFF, (color1 >> 8) & 0xFF, color1 & 0xFF);
    printf("BGRA breakdown: A=%d, B=%d, G=%d, R=%d\n", 
           (color2 >> 24) & 0xFF, (color2 >> 16) & 0xFF, (color2 >> 8) & 0xFF, color2 & 0xFF);
    printf("ARGB breakdown: A=%d, R=%d, G=%d, B=%d\n", 
           (color3 >> 24) & 0xFF, (color3 >> 16) & 0xFF, (color3 >> 8) & 0xFF, color3 & 0xFF);
    
    return 0;
}
