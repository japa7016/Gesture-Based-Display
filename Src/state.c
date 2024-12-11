/**
 ******************************************************************************
 * @file    state.c
 * @brief   A main c file
 *
 * @author  Jainil Patel
 * @date    11/30/2024
 *
 ******************************************************************************
 */
#include "zx.h"
#include "lcd.h"
#include "state.h"


static SlideState currentState = SLIDE2;

void handleGestures(void)
{
    // Initial slide display
    slide1();
    // Wait for 2 seconds before processing gestures
    delayn(200000);

    while(1)
    {
        // Check for available gesture
        if (gestureAvailable())
        {
            uint8_t gesture = readGesture();

            switch (gesture)
            {
                case RIGHT_SWIPE:  // Right swipe
                    switch (currentState)
                    {
                        case SLIDE2:
                            currentState = SLIDE3;
                            slide3();
                            break;
                        case SLIDE3:
                            currentState = SLIDE4;
                            slide4();
                            break;
                        case SLIDE4:
                            currentState = SLIDE2;
                            slide2();
                            break;
                        default:
                        	break;
                    }
                    break;

                case LEFT_SWIPE:  // Left swipe
                    switch (currentState)
                    {
                        case SLIDE2:
                            currentState = SLIDE4;
                            slide4();
                            break;
                        case SLIDE3:
                            currentState = SLIDE2;
                            slide2();
                            break;
                        case SLIDE4:
                            currentState = SLIDE3;
                            slide3();
                            break;
                        default:
                        	break;
                    }
                    break;

                case HOVER:  // Hover gesture
                    switch (currentState)
                    {
                        case SLIDE2:
                            currentState = SFUNCTION1;
                            sfunction1();
                            break;
                        case SLIDE3:
                            currentState = SFUNCTION2;
                            sfunction2();
                            break;
                        case SLIDE4:
                            currentState = SFUNCTION3;
                            sfunction3();
                            break;
                        case SFUNCTION1:
                            currentState = SLIDE2;
                            break;
                        case SFUNCTION2:
                            currentState = SLIDE3;
                            break;
                        case SFUNCTION3:
                            currentState = SLIDE4;
                            break;
                        default:
                        	break;
                    }
                    break;
            }
        }
    }
}
