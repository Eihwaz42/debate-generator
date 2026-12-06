import lvgl as lv
import board
import time

board.init()

screen = lv.obj()
screen.remove_flag(lv.obj.FLAG.SCROLLABLE)

label = lv.label(screen)
label.set_text("Debate Generator")
label.align(lv.ALIGN.TOP_MID, 0, 20)

button = lv.button(screen)
button.set_size(200, 60)
button.center()

button_label = lv.label(button)
button_label.set_text("New question")
button_label.center()

def on_click(event):
    label.set_text("It works!")

button.add_event_cb(on_click, lv.EVENT.CLICKED, None)

lv.screen_load(screen)

while True:
    lv.tick_inc(5)
    lv.timer_handler()
    time.sleep_ms(5)