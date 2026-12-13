#ifndef GBMS_DISPLAY_H
#define GBMS_DISPLAY_H
// void display_entry_point(void *p1, void *p2, void *p3);

#define MAX_NUM_CELLS    16
#define NUM_SCREENS      5
#define per(value)  (float)((value)*100)

void display_entry_point(void *p1, void *p2, void *p3);
void display_slide(void);
void display_button(void);
void create_screens(void);
void update_scr(void);
void get_update_new_vals(void);
void btn_call_back_enable(void);
//single text screen
void single_text_screens_create(void);
void single_text_get_update_val(void);
void single_text_display_slide(void);
void single_text_screen_create(void);
void single_text_get_update_val(void);
#endif
