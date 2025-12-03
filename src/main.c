#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "DEV_Config.h" 
#include "GUI_Paint.h"
#include "LCD_2in.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    uint16_t x, y, z;  
} Point, Vector;

typedef struct {
   Point a, b, c; 
} Triangle;

Vector multiply(const Vector* v1, const Vector* v2) {
    Vector vf;
    vf.x = v1.x * v2.x;
    vf.y = v1.y * v2.y;
    vf.z = v1.z * v2.z;
    return vf;
}

Vector cross(const Vector* v1, const Vector* v2) {
    Vector vf;
    c.x = v1.y * v2.z - v1.z * v2.y;
    c.y = v1.z * v2.x - v1.x * v2.z;
    c.z = v1.x * v2.y - v1.y * v2.x;
    return vf;
}

void draw_triangle(const Triangle *triangle) {
    /*
    Paint_DrawLine(
        triangle->a.x, triangle->a.y,
        triangle->b.x, triangle->b.y,
        WHITE, DOT_PIXEL_2X2, LINE_STYLE_SOLID
    );
    Paint_DrawLine(
        triangle->b.x, triangle->b.y,
        triangle->c.x, triangle->c.y,
        WHITE, DOT_PIXEL_2X2, LINE_STYLE_SOLID
    );
    Paint_DrawLine(
        triangle->c.x, triangle->c.y,
        triangle->a.x, triangle->a.y,
        WHITE, DOT_PIXEL_2X2, LINE_STYLE_SOLID
    );
    */
 
}

int main() {
    DEV_Module_Init();
    LCD_2IN_Init(HORIZONTAL);
    LCD_2IN_Clear(BLUE); 
    UDOUBLE image_size = LCD_2IN_HEIGHT * LCD_2IN_WIDTH * 2;
    UWORD *image;
    image = (UWORD *)malloc(image_size);
    Paint_NewImage((UBYTE *)image, LCD_2IN.WIDTH, LCD_2IN.HEIGHT, 90, BLUE);
    Paint_SetScale(65);
    Paint_Clear(BLUE);
    Triangle tri = {(Point){50, 50, 0}, (Point){100, 100, 0}, (Point){150, 50, 0}};

    draw_triangle(&tri);       
    LCD_2IN_Display((UBYTE *)image);
    DEV_Delay_ms(10000);
    return 0;
}
