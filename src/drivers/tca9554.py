from machine import Pin, I2C

# TCA9554 I2C configuration
EXIO_ADDRESS = 0x20
EXIO_SDA = 47
EXIO_SCL = 48
I2C_FREQ = 100000

# TCA9554 register addresses
INPUT_REG = 0x00
OUTPUT_REG = 0x01
DIRECTION_REG = 0x03

# Initialize the I2C bus dedicated to the IO expander
i2c = I2C(1, sda=Pin(EXIO_SDA), scl=Pin(EXIO_SCL), freq=I2C_FREQ)


def read_register(register):
    # Read one byte from the specified register
    try:
        data = i2c.readfrom_mem(EXIO_ADDRESS, register, 1)
    except OSError:
        return None

    # Return the register value as an integer
    return data[0]


def write_register(register, value):
    # Convert the integer to a single byte and write it
    try:
        i2c.writeto_mem(EXIO_ADDRESS, register, bytes([value]))
    except OSError:
        return False
    return True


def set_direction(pin, is_input):
    # Validate the pin number
    if not 0 <= pin < 8:
        return False

    # Read the current direction configuration
    direction = read_register(DIRECTION_REG)
    if direction is None:
        return False

    # Create a bitmask to modify only the selected pin
    mask = 1 << pin

    # Configure the pin as input (1) or output (0)
    if is_input:
        direction |= mask
    else:
        direction &= ~mask

    # Update the direction register
    return write_register(DIRECTION_REG, direction)


def set_level(pin, is_high):
    # Validate the pin number
    if not 0 <= pin < 8:
        return False

    # Read the current output register
    output = read_register(OUTPUT_REG)
    if output is None:
        return False

    # Create a bitmask to preserve the other pins
    mask = 1 << pin

    # Set the output latch to HIGH (1) or LOW (0)
    if is_high:
        output |= mask
    else:
        output &= ~mask

    # Update the output register
    return write_register(OUTPUT_REG, output)