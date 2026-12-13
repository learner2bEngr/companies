#include "display_ui.h"

void ui_Screen1_screen_init(void)
{
ui_Screen1 = lv_obj_create(NULL);
lv_obj_clear_flag( ui_Screen1, LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_bg_color(ui_Screen1, lv_color_hex(0xF55E5E), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Screen1, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_TextArea1 = lv_textarea_create(ui_Screen1);
lv_obj_set_width( ui_TextArea1, 148);
lv_obj_set_height( ui_TextArea1, 38);
lv_obj_set_x( ui_TextArea1, 62 );
lv_obj_set_y( ui_TextArea1, -69 );
lv_obj_set_align( ui_TextArea1, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea1,"13653131513131  %"); //
lv_textarea_set_placeholder_text(ui_TextArea1,"Placeholder...");
lv_obj_set_style_text_color(ui_TextArea1, lv_color_hex(0x1C712F), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea1, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea2 = lv_textarea_create(ui_Screen1);
lv_obj_set_width( ui_TextArea2, 147);
lv_obj_set_height( ui_TextArea2, 36);
lv_obj_set_x( ui_TextArea2, 60 );
lv_obj_set_y( ui_TextArea2, 3 );
lv_obj_set_align( ui_TextArea2, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea2,"231546543165  A");//
lv_textarea_set_placeholder_text(ui_TextArea2,"Placeholder...");
lv_obj_set_style_text_color(ui_TextArea2, lv_color_hex(0x208B42), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea2, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea3 = lv_textarea_create(ui_Screen1);
lv_obj_set_width( ui_TextArea3, 150);
lv_obj_set_height( ui_TextArea3, 37);
lv_obj_set_x( ui_TextArea3, 61 );
lv_obj_set_y( ui_TextArea3, 77 );
lv_obj_set_align( ui_TextArea3, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea3,"4685451321515  V");//
lv_textarea_set_placeholder_text(ui_TextArea3,"Placeholder...");
lv_obj_set_style_text_color(ui_TextArea3, lv_color_hex(0x23763D), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea3, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_Label1 = lv_label_create(ui_Screen1);
lv_obj_set_width( ui_Label1, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label1, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label1, -100 );
lv_obj_set_y( ui_Label1, -70 );
lv_obj_set_align( ui_Label1, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label1,"Pack SOC");
lv_obj_set_style_text_color(ui_Label1, lv_color_hex(0x021315), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label1, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_Label1, &lv_font_montserrat_16, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_Label2 = lv_label_create(ui_Screen1);
lv_obj_set_width( ui_Label2, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label2, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label2, -86 );
lv_obj_set_y( ui_Label2, 6 );
lv_obj_set_align( ui_Label2, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label2,"Pack Current");
lv_obj_set_style_text_color(ui_Label2, lv_color_hex(0x130930), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label2, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_Label2, &lv_font_montserrat_16, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_Label3 = lv_label_create(ui_Screen1);
lv_obj_set_width( ui_Label3, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label3, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label3, -87 );
lv_obj_set_y( ui_Label3, 77 );
lv_obj_set_align( ui_Label3, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label3,"Pack Voltage");
lv_obj_set_style_text_color(ui_Label3, lv_color_hex(0x082535), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label3, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_Label3, &lv_font_montserrat_16, LV_PART_MAIN| LV_STATE_DEFAULT);

}

void ui_Screen2_screen_init(void)
{
ui_Screen2 = lv_obj_create(NULL);
lv_obj_clear_flag( ui_Screen2, LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_bg_color(ui_Screen2, lv_color_hex(0x2DD0E2), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Screen2, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_TextArea4 = lv_textarea_create(ui_Screen2);
lv_obj_set_width( ui_TextArea4, 111);
lv_obj_set_height( ui_TextArea4, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea4, -67 );
lv_obj_set_y( ui_TextArea4, 8 );
lv_obj_set_align( ui_TextArea4, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea4,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea4,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea4,true);
lv_obj_set_style_text_color(ui_TextArea4, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea4, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea4, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea4, lv_color_hex(0xE7E7EC), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea4, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea5 = lv_textarea_create(ui_Screen2);
lv_obj_set_width( ui_TextArea5, 111);
lv_obj_set_height( ui_TextArea5, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea5, 76 );
lv_obj_set_y( ui_TextArea5, 7 );
lv_obj_set_align( ui_TextArea5, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea5,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea5,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea5,true);
lv_obj_set_style_text_color(ui_TextArea5, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea5, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea5, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea5, lv_color_hex(0xECEBF1), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea5, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_Label4 = lv_label_create(ui_Screen2);
lv_obj_set_width( ui_Label4, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label4, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label4, -1 );
lv_obj_set_y( ui_Label4, -104 );
lv_obj_set_align( ui_Label4, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label4,"Each cell Voltage");
lv_obj_set_style_text_color(ui_Label4, lv_color_hex(0x25ED4A), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label4, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_Label4, lv_color_hex(0x1B0E56), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Label4, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

}
void ui_Screen3_screen_init(void)
{
ui_Screen3 = lv_obj_create(NULL);
lv_obj_clear_flag( ui_Screen3, LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_bg_color(ui_Screen3, lv_color_hex(0x473CBB), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Screen3, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_TextArea6 = lv_textarea_create(ui_Screen3);
lv_obj_set_width( ui_TextArea6, 111);
lv_obj_set_height( ui_TextArea6, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea6, -67 );
lv_obj_set_y( ui_TextArea6, 8 );
lv_obj_set_align( ui_TextArea6, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea6,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea6,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea6,true);
lv_obj_set_style_text_color(ui_TextArea6, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea6, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea6, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea6, lv_color_hex(0xE7E7EC), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea6, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea7 = lv_textarea_create(ui_Screen3);
lv_obj_set_width( ui_TextArea7, 111);
lv_obj_set_height( ui_TextArea7, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea7, 76 );
lv_obj_set_y( ui_TextArea7, 7 );
lv_obj_set_align( ui_TextArea7, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea7,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea7,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea7,true);
lv_obj_set_style_text_color(ui_TextArea7, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea7, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea7, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea7, lv_color_hex(0xECEBF1), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea7, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_Label5 = lv_label_create(ui_Screen3);
lv_obj_set_width( ui_Label5, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label5, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label5, -1 );
lv_obj_set_y( ui_Label5, -104 );
lv_obj_set_align( ui_Label5, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label5,"Each cell SOC");
lv_obj_set_style_text_color(ui_Label5, lv_color_hex(0x25ED4A), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label5, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_Label5, lv_color_hex(0x393E0D), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Label5, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

}
void ui_Screen4_screen_init(void)
{
ui_Screen4 = lv_obj_create(NULL);
lv_obj_clear_flag( ui_Screen4, LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_bg_color(ui_Screen4, lv_color_hex(0xCA133A), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Screen4, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_TextArea8 = lv_textarea_create(ui_Screen4);
lv_obj_set_width( ui_TextArea8, 111);
lv_obj_set_height( ui_TextArea8, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea8, -67 );
lv_obj_set_y( ui_TextArea8, 8 );
lv_obj_set_align( ui_TextArea8, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea8,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea8,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea8,true);
lv_obj_set_style_text_color(ui_TextArea8, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea8, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea8, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea8, lv_color_hex(0xE7E7EC), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea8, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea9 = lv_textarea_create(ui_Screen4);
lv_obj_set_width( ui_TextArea9, 111);
lv_obj_set_height( ui_TextArea9, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea9, 76 );
lv_obj_set_y( ui_TextArea9, 7 );
lv_obj_set_align( ui_TextArea9, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea9,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea9,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea9,true);
lv_obj_set_style_text_color(ui_TextArea9, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea9, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea9, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea9, lv_color_hex(0xECEBF1), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea9, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_Label6 = lv_label_create(ui_Screen4);
lv_obj_set_width( ui_Label6, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label6, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label6, -1 );
lv_obj_set_y( ui_Label6, -104 );
lv_obj_set_align( ui_Label6, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label6,"Each cell SOH");
lv_obj_set_style_text_color(ui_Label6, lv_color_hex(0xECF2ED), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label6, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_Label6, lv_color_hex(0x870776), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Label6, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

}
void ui_Screen5_screen_init(void)
{
ui_Screen5 = lv_obj_create(NULL);
lv_obj_clear_flag( ui_Screen5, LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_bg_color(ui_Screen5, lv_color_hex(0xB3B30D), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Screen5, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_TextArea10 = lv_textarea_create(ui_Screen5);
lv_obj_set_width( ui_TextArea10, 111);
lv_obj_set_height( ui_TextArea10, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea10, -67 );
lv_obj_set_y( ui_TextArea10, 8 );
lv_obj_set_align( ui_TextArea10, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea10,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea10,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea10,true);
lv_obj_set_style_text_color(ui_TextArea10, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea10, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea10, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea10, lv_color_hex(0xE7E7EC), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea10, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_TextArea11 = lv_textarea_create(ui_Screen5);
lv_obj_set_width( ui_TextArea11, 111);
lv_obj_set_height( ui_TextArea11, LV_SIZE_CONTENT);   /// 192
lv_obj_set_x( ui_TextArea11, 76 );
lv_obj_set_y( ui_TextArea11, 7 );
lv_obj_set_align( ui_TextArea11, LV_ALIGN_CENTER );
// lv_textarea_set_text(ui_TextArea11,"1  234564\n2  234867\n3  234564\n4  568972\n5  458967\n6  789458\n7  236497\n8  389647");//
lv_textarea_set_placeholder_text(ui_TextArea11,"Placeholder...");
lv_textarea_set_one_line(ui_TextArea11,true);
lv_obj_set_style_text_color(ui_TextArea11, lv_color_hex(0x311414), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_TextArea11, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_text_font(ui_TextArea11, &lv_font_montserrat_18, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_TextArea11, lv_color_hex(0xECEBF1), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_TextArea11, 255, LV_PART_MAIN| LV_STATE_DEFAULT);



ui_Label7 = lv_label_create(ui_Screen5);
lv_obj_set_width( ui_Label7, LV_SIZE_CONTENT);  /// 1
lv_obj_set_height( ui_Label7, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_Label7, -1 );
lv_obj_set_y( ui_Label7, -104 );
lv_obj_set_align( ui_Label7, LV_ALIGN_CENTER );
lv_label_set_text(ui_Label7,"Each cell SOL");
lv_obj_set_style_text_color(ui_Label7, lv_color_hex(0x25ED4A), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_text_opa(ui_Label7, 255, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_Label7, lv_color_hex(0x1B0E56), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_Label7, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

}
