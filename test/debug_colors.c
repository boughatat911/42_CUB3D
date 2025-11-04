#include "cub3d.h"
#include <math.h>

int main(void)
{
    t_data g;
    
    // Initialize MLX
    g.mlx_init = mlx_init(800, 600, "Color Debug", false);
    if (!g.mlx_init)
    {
        printf("Failed to initialize MLX\n");
        return 1;
    }
    
    // Load just one texture for testing
    g.textures.north = mlx_load_png("zlij1.png");
    
    if (!g.textures.north)
    {
        printf("Failed to load zlij1.png\n");
        return 1;
    }
    
    printf("Texture loaded: %dx%d, %d bytes/pixel\n", 
           g.textures.north->width, g.textures.north->height, g.textures.north->bytes_per_pixel);
    
    // Sample some pixels from the texture
    uint8_t *pixel;
    for (int y = 0; y < 5; y++)
    {
        for (int x = 0; x < 5; x++)
        {
            pixel = &g.textures.north->pixels[(y * g.textures.north->width + x) * g.textures.north->bytes_per_pixel];
            printf("Pixel (%d,%d): R=%d, G=%d, B=%d, A=%d\n", 
                   x, y, pixel[0], pixel[1], pixel[2], pixel[3]);
        }
    }
    
    // Cleanup
    mlx_delete_texture(g.textures.north);
    mlx_terminate(g.mlx_init);
    return 0;
}
