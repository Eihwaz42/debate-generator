from machine import Pin, I2C

TOUCH_CMD = bytes([0xB5, 0xAB, 0xA5, 0x5A, 0, 0, 0, 8, 0, 0, 0])
TOUCH_ADDRESS = 0x3B
TOUCH_SDA = 17
TOUCH_SCL = 18
I2C_FREQ = 100000
TOUCH_DATA_LENGTH = 8
SCREEN_WIDTH = 640
SCREEN_HEIGHT = 172

i2c = I2C(0, sda=Pin(TOUCH_SDA), scl=Pin(TOUCH_SCL), freq=I2C_FREQ)

def read_touch():
    try:
        i2c.writeto(TOUCH_ADDRESS, TOUCH_CMD)
        data = i2c.readfrom(TOUCH_ADDRESS, TOUCH_DATA_LENGTH)
    except OSError:
        return None
    if data[1] != 1:
        return None
    x = ((data[2] & 0x0F) << 8) | data[3]
    y = ((data[4] & 0x0F) << 8) | data[5]
    if not 0 <= x < SCREEN_WIDTH or not 0 <= y < SCREEN_HEIGHT:
        return None
        
    return x, y
