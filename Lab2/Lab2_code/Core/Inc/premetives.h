/*
 * premetives.h
 *
 *  Created on: Oct 1, 2024
 *      Author: nguye
 */

#ifndef INC_PREMETIVES_H_
#define INC_PREMETIVES_H_

const int MAX_LED_MATRIX = 8;

uint8_t matrix_buffer[8] = {
		0x70,  // .###....
		0x88,  // #...#...
		0x88,  // #...#...
		0xF8,  // #####...
		0x88,  // #...#...
		0x88,  // #...#...
		0x88,  // #...#...
		0x00   // hàng trống
};


#endif /* INC_PREMETIVES_H_ */
