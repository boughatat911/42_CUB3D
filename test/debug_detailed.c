#include "cub3d.h"
#include <math.h>

int main(void)
{
    t_data g;
    
    // Initialize MLX
    g.mlx_init = mlx_init(800, 600, "Detailed Color Debug", false);
    if (!g.mlx_init)
    {
        printf("Failed to initialize MLX\n");
        return 1;
    }
    
    // Load zlij1.png
    g.textures.north = mlx_load_png("zlij1.png");
    
    if (!g.textures.north)
    {
        printf("Failed to load zlij1.png\n");
        return 1;
    }
    
    printf("Texture loaded: %dx%d, %d bytes/pixel\n", 
           g.textures.north->width, g.textures.north->height, g.textures.north->bytes_per_pixel);
    
    // Sample some pixels and show different color conversions
    uint8_t *pixel;
    for (int y = 0; y < 3; y++)
    {
        for (int x = 0; x < 3; x++)
        {
            pixel = &g.textures.north->pixels[(y * g.textures.north->width + x) * g.textures.north->bytes_per_pixel];
            
            printf("\nPixel (%d,%d): R=%d, G=%d, B=%d, A=%d\n", 
                   x, y, pixel[0], pixel[1], pixel[2], pixel[3]);
            
            // Test different color formats
            uint32_t rgba = (pixel[3] << 24) | (pixel[0] << 16) | (pixel[1] << 8) | pixel[2];
            uint32_t bgra = (pixel[3] << 24) | (pixel[2] << 16) | (pixel[1] << 8) | pixel[0];
            uint32_t argb = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
            
            printf("  RGBA: 0x%08X -> A=%d, R=%d, G=%d, B=%d\n", 
                   rgba, (rgba >> 24) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF);
            printf("  BGRA: 0x%08X -> A=%d, B=%d, G=%d, R=%d\n", 
                   bgra, (bgra >> 24) & 0xFF, (bgra >> 16) & 0xFF, (bgra >> 8) & 0xFF, bgra & 0xFF);
            printf("  ARGB: 0x%08X -> A=%d, R=%d, G=%d, B=%d\n", 
                   argb, (argb >> 24) & 0xFF, (argb >> 16) & 0xFF, (argb >> 8) & 0xFF, argb & 0xFF);
        }
    }
    
    // Cleanup
    mlx_delete_texture(g.textures.north);
    mlx_terminate(g.mlx_init);
    return 0;
}
