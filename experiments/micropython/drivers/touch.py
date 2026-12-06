from machine import Pin, I2C

# Command used to request touch data from the AXS15231B
TOUCH_CMD = bytes([0xB5, 0xAB, 0xA5, 0x5A, 0, 0, 0, 8, 0, 0, 0])

# Touch controller I2C configuration
TOUCH_ADDRESS = 0x3B
TOUCH_SDA = 17
TOUCH_SCL = 18
I2C_FREQ = 100000

# Expected touch response size in bytes
TOUCH_DATA_LENGTH = 8

# Screen dimensions in landscape orientation
SCREEN_WIDTH = 640
SCREEN_HEIGHT = 172

# Initialize the I2C bus dedicated to the touch controller
i2c = I2C(0, sda=Pin(TOUCH_SDA), scl=Pin(TOUCH_SCL), freq=I2C_FREQ)


def read_touch():
    # Request and read touch data from the controller
    try:
        i2c.writeto(TOUCH_ADDRESS, TOUCH_CMD)
        data = i2c.readfrom(TOUCH_ADDRESS, TOUCH_DATA_LENGTH)
    except OSError:
        return None

    # Only process single-touch events
    if data[1] != 1:
        return None

    # Reconstruct the 12-bit X and Y coordinates
    # Keep the lower 4 bits of the high byte and combine them with the 8 bits of the low byte
    x = ((data[2] & 0x0F) << 8) | data[3]
    y = ((data[4] & 0x0F) << 8) | data[5]

    # Reject coordinates outside the screen boundaries
    if not 0 <= x < SCREEN_WIDTH or not 0 <= y < SCREEN_HEIGHT:
        return None

    # Return the touch coordinates as a tuple
    return x, y