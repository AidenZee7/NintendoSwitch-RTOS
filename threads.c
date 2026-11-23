// G8RTOS_Threads.c
// Date Created: 2023-07-25
// Date Updated: 2025-07-09
// Defines for thread functions.

/************************************Includes***************************************/

#include "./threads.h"

#include "./MultimodDrivers/multimod.h"
#include "./MiscFunctions/Shapes/inc/cube.h"
#include "./MiscFunctions/LinAlg/inc/linalg.h"
#include "./MiscFunctions/LinAlg/inc/quaternions.h"
#include "./MiscFunctions/LinAlg/inc/vect3d.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/************************************Includes***************************************/

/*************************************Defines***************************************/
// Assumes that the system clock is 16 MHz.
#define delay_0_1_s     (1600000/3)
#define Num_Interpolated_Points 3

Quat_t world_camera_pos = {0, 0, 0, 50};
Quat_t world_camera_frame_offset = {0, 0, 0, 50};
Quat_t world_camera_frame_rot_offset;
Quat_t world_view_rot = {1, 0, 0, 0};
Quat_t world_view_rot_inverse = {1, 0, 0, 0};

// How many cubes?
uint8_t num_cubes = 0;

// y-axis controls z or y
uint8_t joystick_y = 1;

// Kill a cube?
uint8_t kill_cube = 0;
/*************************************Defines***************************************/
#define JOYSTICK_FIFO 0
#define SPAWNCOOR_FIFO 1
/********************************Public Functions***********************************/
extern uint32_t SystemTime;

// Does nothing, lowest priority
void Idle_Thread(void){
    while(1);
}

void CamMove_Thread(void) {
    uint32_t result;
    int16_t joystickX;
    int16_t joystickY;
    float joystickX_norm;
    float joystickY_norm;

    world_camera_pos.x = 0;
    world_camera_pos.y = 0;
    world_camera_pos.z = 60;

    /*
    Quat_t rot_quat, temp;

    float cr, sr, cp, sp, cy, sy;
    float mag;
    */

    while(1) {
        result = G8RTOS_ReadFIFO(JOYSTICK_FIFO);

        // Normalize joystick input
        joystickX = result;
        joystickY = (result >> 16);
        joystickX_norm = ((joystickX - 2048.0f) / 2048.0f);
        joystickY_norm = ((joystickY - 2048.0f) / 2048.0f);

        world_camera_pos.x -= joystickX_norm;

        if (joystick_y) {
            world_camera_pos.y += joystickY_norm;
        } else {
            world_camera_pos.z -= joystickY_norm;
        }

        sleep(10);

    }
}

void Cube_Thread(void) {
    

    cube_t cube;

    // Get spawn position
    uint32_t packet = G8RTOS_ReadFIFO(SPAWNCOOR_FIFO);

    cube.x_pos = (packet >> 20 & 0xFFF) - 100;
    cube.y_pos = (packet >> 8 & 0xFFF) - 100;
    cube.z_pos = -(packet & 0xFF) - 20;

    cube.width = 50;
    cube.height = 50;
    cube.length = 50;

    Quat_t v[8];
    Quat_t v_relative[8];

    Cube_Generate(v, &cube);

    // Declare a 2d array to store interpolated points
    // This is faster and more robust at the cost of vastly increased space.
    uint32_t m = Num_Interpolated_Points + 1;
    Vect3D_t interpolated_points[12][Num_Interpolated_Points + 2];
    Vect3D_t projected_point;

    Quat_t camera_pos;
    Quat_t camera_frame_offset;

    // Quat_t view_rot;
    Quat_t view_rot_inverse;
    //Quat_t camera_frame_rot_offset;


    uint8_t kill = 0;

    while(1) {

        G8RTOS_WaitSemaphore(&sem_KillCube);
        if (kill_cube) {
            kill = 1;
            kill_cube = 0;
        }
        G8RTOS_SignalSemaphore(&sem_KillCube);

        // set so that the positions are static during viewpoint calculations
        camera_pos.x = world_camera_pos.x;
        camera_pos.y = world_camera_pos.y;
        camera_pos.z = world_camera_pos.z;

        camera_frame_offset.x = world_camera_frame_offset.x;
        camera_frame_offset.y = world_camera_frame_offset.y;
        camera_frame_offset.z = world_camera_frame_offset.z;

        /*
        view_rot.w = world_view_rot.w;
        view_rot.x = world_view_rot.x;
        view_rot.y = world_view_rot.y;
        view_rot.z = world_view_rot.z;
        */

        view_rot_inverse.w = world_view_rot_inverse.w;
        view_rot_inverse.x = world_view_rot_inverse.x;
        view_rot_inverse.y = world_view_rot_inverse.y;
        view_rot_inverse.z = world_view_rot_inverse.z;

        /*
        camera_frame_rot_offset.w = world_camera_frame_rot_offset.w;
        camera_frame_rot_offset.x = world_camera_frame_rot_offset.x;
        camera_frame_rot_offset.y = world_camera_frame_rot_offset.y;
        camera_frame_rot_offset.z = world_camera_frame_rot_offset.z;
        */

        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < m+1; j++) {
                getViewOnScreen(&projected_point, &camera_frame_offset, &(interpolated_points[i][j]));
                G8RTOS_WaitSemaphore(&sem_SPI);
                ST7789_DrawPixel(projected_point.x, projected_point.y, ST7789_BLACK);
                G8RTOS_SignalSemaphore(&sem_SPI);
            }
        }

        // If kill is set, killself after clearing the cube from the screen.
        if(kill == 1){
            G8RTOS_WaitSemaphore(&sem_KillCube);
            num_cubes--;
            G8RTOS_SignalSemaphore(&sem_KillCube);
            G8RTOS_KillSelf();
        }

        // Get relative view points (for perspective calculations)
        for (int i = 0; i < 8; i++) {
            getViewRelative(&(v_relative[i]), &camera_pos, &(v[i]), &view_rot_inverse);
        }

        // Interpolate all pixels between vertices
        interpolatePoints(interpolated_points[0], &v_relative[0], &v_relative[1], m);
        interpolatePoints(interpolated_points[1], &v_relative[1], &v_relative[2], m);
        interpolatePoints(interpolated_points[2], &v_relative[2], &v_relative[3], m);
        interpolatePoints(interpolated_points[3], &v_relative[3], &v_relative[0], m);
        interpolatePoints(interpolated_points[4], &v_relative[0], &v_relative[4], m);
        interpolatePoints(interpolated_points[5], &v_relative[1], &v_relative[5], m);
        interpolatePoints(interpolated_points[6], &v_relative[2], &v_relative[6], m);
        interpolatePoints(interpolated_points[7], &v_relative[3], &v_relative[7], m);
        interpolatePoints(interpolated_points[8], &v_relative[4], &v_relative[5], m);
        interpolatePoints(interpolated_points[9], &v_relative[5], &v_relative[6], m);
        interpolatePoints(interpolated_points[10], &v_relative[6], &v_relative[7], m);
        interpolatePoints(interpolated_points[11], &v_relative[7], &v_relative[4], m);

        // Draw all points by projecting them to the screen.
        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < m+1; j++) {
                getViewOnScreen(&projected_point, &camera_frame_offset, &(interpolated_points[i][j]));

                if (interpolated_points[i][j].z < 0) {
                    G8RTOS_WaitSemaphore(&sem_SPI);
                    ST7789_DrawPixel(projected_point.x, projected_point.y, ST7789_GREEN);
                    G8RTOS_SignalSemaphore(&sem_SPI);
                }
            }
        }

        sleep(20);
    }
}

void Read_Buttons(void) {
    while(1){

        G8RTOS_WaitSemaphore(&sem_PCA9555); // wait for semaphore to come in
        sleep(30); // wait until debouncing has finished


        // Read press
        G8RTOS_WaitSemaphore(&sem_I2CA);
        uint16_t press = MultimodButtons_Get();
        G8RTOS_SignalSemaphore(&sem_I2CA);

        // SW1 pressed, spawn random cube thread
        if(!(press & 0x0002)){
            // Calculate random coordinates
            int32_t x = (rand() % 201) - 100;
            int32_t y = (rand() % 201) - 100;
            int32_t z = (rand() % 101) - 120;
            uint32_t packet = (uint32_t)((x + 100) << 20) | (uint32_t)((y + 100) << 8) | (uint32_t)(-z - 20);
        
            
            // Add thread
            if(G8RTOS_AddThread(&Cube_Thread, 0, "cube") == 0){
            // Increment, protected since multiple threads can access
            G8RTOS_WaitSemaphore(&sem_KillCube);
            num_cubes++;
            G8RTOS_SignalSemaphore(&sem_KillCube);

            // Write to SPAWNCOOR FIFO
            G8RTOS_WriteFIFO(1, packet);
            }           
        }

        // SW2 pressed, kill random cube
        else if(!(press & 0x0004)){
            // mark a cube to be killed
            G8RTOS_WaitSemaphore(&sem_KillCube);
            if(num_cubes > 0) kill_cube = 1; // only if a positive number of cubes
            G8RTOS_SignalSemaphore(&sem_KillCube);
        }
        // edited
        GPIOIntClear(GPIO_PORTE_BASE, GPIO_PIN_4);
        GPIOIntEnable(GPIO_PORTE_BASE, GPIO_PIN_4);

    }
}

void Read_JoystickPress(void) {
    while(1){
        G8RTOS_WaitSemaphore(&sem_joystick);
        joystick_y = !joystick_y;
    }
}

// Periodic Events
void Print_WorldCoords(void){
    UARTprintf("Cam Pos, X: %d, Y: %d, Z: %d\n", (int32_t) world_camera_pos.x, (int32_t)world_camera_pos.y, (int32_t)world_camera_pos.z);
}

void Get_Joystick(void){
    G8RTOS_WriteFIFO(0, JOYSTICK_GetXY());
}

// Aperiodic Events
void GPIOE_Handler(void){
    GPIOIntClear(GPIO_PORTE_BASE, GPIO_PIN_4);
    G8RTOS_SignalSemaphore(&sem_PCA9555);
}

void GPIOD_Handler(void){
    GPIOIntClear(GPIO_PORTD_BASE, GPIO_PIN_2);
    G8RTOS_SignalSemaphore(&sem_joystick);
}



/********************************Public Functions***********************************/
