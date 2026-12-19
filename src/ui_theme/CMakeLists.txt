SET(SOURCES screens/ui_Screenboot.c
    screens/ui_Screen1.c
    screens/ui_Screen2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_logo_png.c
    images/ui_img_yiabiao_png.c
    images/ui_img_yib_1_png.c
    fonts/ui_font_Font1.c
    fonts/ui_font_bat.c
    fonts/ui_font_dushu.c
    fonts/ui_font_ect.c
    fonts/ui_font_foud1.c
    fonts/ui_font_foud11.c
    fonts/ui_font_iat.c
    fonts/ui_font_label2.c
    fonts/ui_font_label3.c
    fonts/ui_font_oil.c
    fonts/ui_font_speed1.c)

add_library(ui ${SOURCES})
