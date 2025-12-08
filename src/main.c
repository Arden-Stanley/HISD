#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "DEV_Config.h" 
#include "GUI_Paint.h"
#include "LCD_2in.h"
#include <math.h>
#include <cglm/cglm.h>

#define IN_PLACE 
/*
typedef struct {
    float x, y;
} Point2, Vector2;

typedef struct {
    float x, y, z;  
} Point3, Vector3;

typedef struct {
    float x, y, z, w;
} Point4, Vector4;

typedef struct {
    float d[4][4]; 
} Mat4;
*/

typedef struct {
   vec3 points[3]; 
} Triangle;

/*

Mat4 m4_zero() { 
    Mat4 f;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; i++) {
            f.d[i][j] = 0;
        } 
    }
    return f;
}

Mat4 m4_multiply(Mat4 a, Mat4 b) {
    Mat4 f = m4_zero(); 
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                f.d[i][j] += a.d[i][k] * b.d[k][j];
            }
        }
    }
    return f;
}

Mat4 m4_identity() {
    Mat4 f = m4_zero();
    f.d[0][0] = 1.0f;
    f.d[1][1] = 1.0f;
    f.d[2][2] = 1.0f;
    f.d[3][3] = 1.0f;   
    return f;
}
*/

/*
Mat4 model_matrix_euler(float roll, float pitch, float yaw) {
    Mat4 M = m4_identity(); 
    float cr = cosf(roll),  sr = sinf(roll);
    float cp = cosf(pitch), sp = sinf(pitch);
    float cy = cosf(yaw),   sy = sinf(yaw);

    M.d[0][0] = cy*cp;
    M.d[0][1] = cy*sp*sr - sy*cr;
    M.d[0][2] = cy*sp*cr + sy*sr;
    M.d[0][3] = 0.0f;

    M.d[1][0] = sy*cp;
    M.d[1][1] = sy*sp*sr + cy*cr;
    M.d[1][2] = sy*sp*cr - cy*sr;
    M.d[1][3] = 0.0f;

    M.d[2][0] = -sp;
    M.d[2][1] = cp*sr;
    M.d[2][2] = cp*cr;
    M.d[2][3] = 0.0f;

    M.d[3][0] = 0.0f; 
    M.d[3][1] = 0.0f; 
    M.d[3][2] = 0.0f; 
    M.d[3][3] = 1.0f;
    
    return M;
}


Vector3 vec3_mul_mat4(Mat4 M, Vector3 v) {
    Vector3 out;

    out.x = M.d[0][0]*v.x + M.d[0][1]*v.y + M.d[0][2]*v.z;
    out.y = M.d[1][0]*v.x + M.d[1][1]*v.y + M.d[1][2]*v.z;
    out.z = M.d[2][0]*v.x + M.d[2][1]*v.y + M.d[2][2]*v.z;

    return out;
}

Vec3 vec3_mul_mat4_direction(const float M[4][4], const float v[3]) {
    float x = v[0];
    float y = v[1];
    float z = v[2];

    out[0] = M[0][0]*x + M[0][1]*y + M[0][2]*z;
    out[1] = M[1][0]*x + M[1][1]*y + M[1][2]*z;
    out[2] = M[2][0]*x + M[2][1]*y + M[2][2]*z;
}
 

Vector3 v_multiply(Vector3 v1, Vector3 v2) {
    Vector3 vf;
    vf.x = v1.x * v2.x;
    vf.y = v1.y * v2.y;
    vf.z = v1.z * v2.z;
    return vf;
}

Vector3 v_subtract(Vector3 v1, Vector3 v2) {
    Vector3 vf;
    vf.x = v1.x - v2.x;
    vf.y = v1.y - v2.y;
    vf.z = v1.z - v2.z;
    return vf;
}

*/

/*
void calculate_barycentric_coords(vec3 A, vec3 B, vec3 C, vec3 P, float *u, float *v, float *w) {
    vec3 v0 = glm_vec3_sub(B, A);
    vec3 v1 = glm_vec3_sub(C, A);
    vec3 v2 = glm_vec3_sub(P, A);

    float d00 = glm_vec3_dot(v0, v0);
    float d01 = glm_vec3_dot(v0, v1);
    float d11 = glm_vec3_dot(v1, v1);
    float d20 = glm_vec3_dot(v2, v0);
    float d21 = glm_vec3_dot(v2, v1);

    float denom = d00 * d11 - d01 * d01;

    *v = (d11 * d20 - d01 * d21) / denom;
    *w = (d00 * d21 - d01 * d20) / denom;
    *u = 1.0f - *v - *w;
}
*/

bool is_in_triangle(Triangle t, vec3 p) { 
    vec3 e0;
    vec3 e1;
    vec3 e2; 
    glm_vec3_sub(t.points[1], t.points[0], e0); 
    glm_vec3_sub(t.points[2], t.points[1], e1);
    glm_vec3_sub(t.points[0], t.points[2], e2);
    
    vec3 p0;
    glm_vec3_sub(p, t.points[0], p0);
    vec3 p1;
    glm_vec3_sub(p, t.points[1], p1);
    vec3 p2;
    glm_vec3_sub(p, t.points[2], p2);

    int c0 = (p[0] - t.points[0][0]) * (t.points[1][1] - t.points[0][1]) - (p[1] - t.points[0][1]) * (t.points[1][0] - t.points[0][0]); 

    
    int c1 = (p[0] - t.points[1][0]) * (t.points[2][1] - t.points[1][1]) - (p[1] - t.points[1][1]) * (t.points[2][0] - t.points[1][0]); 
    
    int c2 = (p[0] - t.points[2][0]) * (t.points[0][1] - t.points[2][1]) - (p[1] - t.points[2][1]) * (t.points[0][0] - t.points[2][0]); 
    
    if (c0 >= 0 && c1 >= 0 && c2 >= 0) {
        return true;
    }
    else if (c0 <= 0 && c1 <= 0 && c2 <= 0) {
        return true;
    }
    else return false; 
} 



void draw_triangle(Triangle triangle, UWORD color, mat4 transform, float z_buffer[LCD_2IN.HEIGHT][LCD_2IN.WIDTH]) {
    vec2 bb_min = {INFINITY, INFINITY};
    vec2 bb_max = {-INFINITY, -INFINITY};
    vec3 proj[3]; //change this to Vector2 for perspective proj 
     
    for (int i = 0; i < 3; i++) {
        glm_vec3_copy(triangle.points[i], proj[i]);
        //proj[i].x = proj[i].x * 2.0f - 1.0f; 
        //proj[i].y = proj[i].y * 2.0f - 1.0f;
        //apply transform matrix;
        glm_mat4_mulv3(transform, proj[i], 1.0f, proj[i]);
        proj[i][0] = (proj[i][0] + 1.0f) / 2.0f;
        proj[i][1] = (proj[i][1] + 1.0f) / 2.0f;
        proj[i][0] *= LCD_2IN.HEIGHT;
        proj[i][1] *= LCD_2IN.WIDTH;
        if (proj[i][0] < bb_min[0]) 
            bb_min[0] = proj[i][0];
        if (proj[i][1] < bb_min[1]) 
            bb_min[1] = proj[i][1];
        if (proj[i][0] > bb_max[0])
            bb_max[0] = proj[i][0];
        if (proj[i][1] > bb_max[1]) 
            bb_max[1] = proj[i][1];
    } 
    uint16_t x_min = MAX(0, MIN(LCD_2IN.HEIGHT - 1, (uint16_t) bb_min[0]));
    uint16_t y_min = MAX(0, MIN(LCD_2IN.WIDTH - 1, (uint16_t) bb_min[1]));
    uint16_t x_max = MAX(0, MIN(LCD_2IN.HEIGHT - 1, (uint16_t) bb_max[0]));
    uint16_t y_max = MAX(0, MIN(LCD_2IN.WIDTH - 1, (uint16_t) bb_max[1]));
    
    for (uint16_t y = y_min; y <= y_max; y++) {
        for (uint16_t x = x_min; x <= x_max; x++) {
            vec3 point = {x, y, 0};
            
            Triangle proj_tri;
            glm_vec3_copy(proj[0], proj_tri.points[0]); 
            glm_vec3_copy(proj[1], proj_tri.points[1]);
            glm_vec3_copy(proj[2], proj_tri.points[2]); 
            if (is_in_triangle(proj_tri, point)) {
               //if (z_buffer[x][y] > proj[i][2]) {
                     
                    Paint_SetPixel(x, y, color); 
               //}
            } 
        }
    }
}

int main() {
    DEV_Module_Init();
    LCD_2IN_Init(HORIZONTAL);
    LCD_2IN_Clear(BLUE); 
    UDOUBLE image_size = LCD_2IN_HEIGHT * LCD_2IN_WIDTH * 2;
    UWORD *image = (UWORD *)malloc(image_size);
    UWORD *zbuffer = (UWORD *)malloc(image_size);
    Paint_NewImage((UBYTE *)image, LCD_2IN.WIDTH, LCD_2IN.HEIGHT, 90, BLUE);
    Paint_SetScale(65);
    Paint_SetMirroring(MIRROR_HORIZONTAL);
    Triangle t1 = {{{-0.5f, -0.5, 0.5}, {-0.5f, 0.5f, 0.5}, {0.5f, 0.5, 0.5}}};
    Triangle t2 = {{{0.5f, 0.5f, 0.5}, {0.5f, -0.5f, 0.5}, {-0.5f, -0.5f, 0.5}}}; 
    
    Triangle t3 = {{{0.5, -0.5, -0.5}, {-0.5, -0.5, -0.5}, {-0.5, 0.5, -0.5}}}; 
    Triangle t4 = {{{-0.5, 0.5, -0.5}, {0.5, 0.5, -0.5}, {0.5, -0.5, -0.5}}};

    Triangle t5 = {{{-0.5, 0.5, 0.5}, {0.5, 0.5, 0.5}, {0.5, 0.5, -0.5}}};
    Triangle t6 = {{{0.5, 0.5, -0.5}, {-0.5, 0.5, -0.5}, {-0.5, 0.5, 0.5}}};
    
    Triangle in_place1 = {{{-0.5f, -0.5, 0.0}, {-0.5f, 0.5f, 0.0}, {0.5f, 0.5, 0.0}}};
    Triangle in_place2 = {{{0.5f, 0.5f, 0.0}, {0.5f, -0.5f, 0.0}, {-0.5f, -0.5f, 0.0}}}; 
    mat4 model, view, proj, mvp;
    
    glm_mat4_identity(model);
    //glm_translate(model, (vec3){0.0, 0.0, 0.0});
    //glm_rotate(model, glm_rad(45.0f), (vec3){0.0, 1.0f, 0.0f}); 
    glm_scale(model, (vec3){0.5f, 0.5f, 0.5f});

    vec3 camera_pos = {0.0, 0.0, -10.0f};
    vec3 camera_target = {0.0f, 0.0f, 0.0f};
    vec3 up = {0.0f, 1.0f, 0.0f};
    glm_lookat(camera_pos, camera_target, up, view);

    float fov = glm_rad(45.0f);
    float aspect = (float)LCD_2IN_WIDTH / (float)LCD_2IN_HEIGHT;
    float near = 0.1f;
    float far = 100.0f;
    glm_perspective(fov, aspect, near, far, proj);
     
    //glm_mat4_mul(proj, view, mvp);
    //glm_mat4_mul(mvp, model, mvp); 
      
    float rot_speed = 10.0f; 
    while (1) {
        //glm_rotate(model, glm_rad(rot_speed), (vec3){0.0, 1.0f, 0.0f});  
        glm_rotate(model, glm_rad(rot_speed), (vec3){1.0f, 0.0, 0.0f}); 
        glm_mat4_mul(proj, view, mvp);
        glm_mat4_mul(mvp, model, mvp); 
        
        Paint_Clear(BLUE);
        
        
        float z_buffer[LCD_2IN_HEIGHT][LCD_2IN_WIDTH];
        /* 
        for (int i = 0; i < LCD_2IN_HEIGHT; i++) {
            for (int j = 0; j < LCD_2IN_WIDTH; j++) {
                z_buffer[i][j] = INFINITY;
            }
        }
        */
        //TEST 1
        #ifdef AROUND 
        draw_triangle(t1, GREEN, mvp, z_buffer);      
        draw_triangle(t2, RED, mvp, z_buffer);
        #endif 
        //TEST 2 
        #ifdef IN_PLACE
        draw_triangle(in_place1, YELLOW, mvp, z_buffer);
        draw_triangle(in_place2, RED, mvp, z_buffer);
        #endif 
        //TEST 3
        #ifdef CUBE 
        draw_triangle(t1, RED, mvp, z_buffer);
        draw_triangle(t2, RED, mvp, z_buffer);
        draw_triangle(t3, RED, mvp, z_buffer); 
        draw_triangle(t4, RED, mvp, z_buffer);
        draw_triangle(t5, RED, mvp, z_buffer);
        draw_triangle(t6, RED, mvp, z_buffer);
        #endif 
        LCD_2IN_Display((UBYTE *)image);
    }
    return 0;
}
