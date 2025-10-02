#ifndef DISPLAY_H
#define DISPLAY_H

	#include <stdbool.h>
	#include "uart.h"
	#include "redlib_utils.h"
	
	#define DISPLAY_WIDTH				320
	#define DISPLAY_HEIGHT				240
	#define DISPLAY_HAS_STARTUP_CMD
	#define DISPLAY_TEXT_COLS	47
	#define DISPLAY_TEXT_ROWS	15
	#define ONE_SYMBOL_WIDTH	9

	#ifdef __cplusplus
		extern "C" {
	#endif
		/*typedef enum{
			t0,
			t1,
			t2,
			t3,
			t4,
			t5,
			t6,
			t7,
			t8,
			t9
		} display_text_var;
		
		typedef enum{
			n0,
			n1,
			n2,
			n3,
			n4,
			n5,
			n6,
			n7,
			n8,
			n9
		} display_num_var;*/

		class Display{
			public:
				Display();
				Display(USART_TypeDef * UART);
				void init(void);
				void fill(uint16_t fillcolor);
				void draw_line(int x1, int y1, int x2, int y2, uint16_t color);
				void draw_rect(int x1, int y1, int x2, int y2, uint16_t color, uint16_t fillcolor);
				void draw_circle(int x, int y, int r, uint16_t color, uint16_t fillcolor);
				void draw_text(int x, int y, uint16_t color, uint16_t fillcolor, const char * text);
				void draw_text(int x, int y, uint16_t color, uint16_t fillcolor, String text);
				void draw_text(int x, int y, uint16_t color, uint16_t fillcolor, const char * text, uint16_t text_len);
				void draw_text(int x, int y, uint16_t color, uint16_t fillcolor, String text, uint16_t text_len);
				void draw_pic(int x, int y, int pic_id);
				void set_brightness(int level);
				void set_debug_output(bool state);
				
			private:
				void display_init(USART_TypeDef * USART);
				void clear(void);
				void fill(int x,int y, int w, int h, uint16_t color);
				void draw_rect(int x1, int y1, int x2, int y2, uint16_t color);
				void _draw_circle(int x, int y, int r, uint16_t color, bool fill);
				void draw_text(int x, int y, int w, int h, int fontnum, uint16_t foreground, uint16_t background, int halign, int valign, int fillmode, const char * text);
				//void draw_cropped_pic(int destx, int desty, int x, int y, int w, int h, int pic_id);
				//void touch_enable(bool state);
				//void set_touch_brush_color(uint16_t color);
				//void draw_text(int x, int y, int w, int h, int fontnum, uint16_t foreground, uint16_t background, int halign, int valign, int fillmode, display_text_var var);
				//void set_var(display_text_var var, const char * text);
				//void set_var(display_num_var var, int val);
				bool debug_output;
				HardwareSerial * port;
				char cmd[255];
				char answer[255];
				uint8_t answer_pos;
				void check_error(void);
				void check_answer(void);
				void select_page(int pagenum);
				uint16_t check_color(uint16_t color);
		};
		
		uint16_t rgb565(uint8_t R, uint8_t G, uint8_t B);
	#ifdef __cplusplus
		}
	#endif
#endif	//DISPLAY_H
