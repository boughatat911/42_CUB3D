#include <stdio.h>
#include <stdint.h>

int main(void)
{
    // Test the color conversion with the actual pixel values from zlij1.png
    uint8_t pixel[4] = {0, 168, 193, 255}; // R, G, B, A from first pixel
    
    // Test RGBA format (what I'm now using)
    uint32_t rgba = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
    
    printf("Pixel values: R=%d, G=%d, B=%d, A=%d\n", pixel[0], pixel[1], pixel[2], pixel[3]);
    printf("RGBA format: 0x%08X\n", rgba);
    printf("RGBA breakdown: R=%d, G=%d, B=%d, A=%d\n", 
           (rgba >> 24) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF);
    
    // Compare with existing working colors
    printf("\nExisting working colors:\n");
    printf("Sky blue (0x87CEEBFF): R=%d, G=%d, B=%d, A=%d\n", 0x87, 0xCE, 0xEB, 0xFF);
    printf("Green floor (0x228B22FF): R=%d, G=%d, B=%d, A=%d\n", 0x22, 0x8B, 0x22, 0xFF);
    
    return 0;
}
