#ifndef STATE_H
#define STATE_H

typedef enum {
    SLIDE2 = 0,
    SLIDE3,
    SLIDE4,
	SFUNCTION1,
	SFUNCTION2,
	SFUNCTION3
} SlideState;

/**
 * @brief      Handles the Gestures and Updates LCD accordingly
 *
 */
void handleGestures(void);
#endif
