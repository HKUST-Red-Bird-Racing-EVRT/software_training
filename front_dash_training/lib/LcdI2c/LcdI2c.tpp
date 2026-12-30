/**
 * @file LcdI2c.tpp
 * @author ChiHo (nganchihon@gmail.com)
 * @brief Lcd implementation.
 * @version 1.0.1
 * @date 2026-12-30
 *
 * @copyright Copyright (c) 2026 Red Bird Racing
 */

#include "LcdI2c.hpp"
#include <util/delay.h>
#include <avr/pgmspace.h>
#include <util/crc16.h>

namespace
{
    constexpr uint8_t EN_BIT = 0b00000100; ///< PCF8574 enable bit
    constexpr uint8_t RS_BIT = 0b00000001; ///< Register select: 0 = command, 1 = data
}

void Lcd::begin(uint8_t lcd_cols, uint8_t lines, uint8_t dotsize)
{
    cols = lcd_cols;
    display_function = LCD_4BITMODE | LCD_1LINE | LCD_5x8DOTS;
    if (lines > 1)
    {
        display_function |= LCD_2LINE;
    }
    num_lines = lines;

    if ((dotsize != 0) && (lines == 1))
    {
        display_function |= LCD_5x10DOTS;
    }
    _delay_ms(50);
    expanderWriteBlocking(backlight_val);
    _delay_ms(100);
    writeNibbleBlocking(0x03 << 4);
    _delay_us(4500);
    writeNibbleBlocking(0x03 << 4);
    _delay_us(4500);
    writeNibbleBlocking(0x03 << 4);
    _delay_us(150);
    writeNibbleBlocking(0x02 << 4);
    sendBlocking(LCD_FUNCTIONSET | display_function, 0);
    display_control = LCD_DISPLAYON | LCD_CURSOROFF | LCD_BLINKOFF;
    sendBlocking(LCD_DISPLAYCONTROL | display_control, 0);
    clear();
    display_mode = LCD_ENTRYLEFT | LCD_ENTRYSHIFTDECREMENT;
    sendBlocking(LCD_ENTRYMODESET | display_mode, 0);
    sendBlocking(LCD_RETURNHOME, 0);
    _delay_us(2000);
}

void Lcd::init()
{
    initPriv();
}

void Lcd::initPriv()
{
    display_function = LCD_4BITMODE | LCD_1LINE | LCD_5x8DOTS;
    begin(cols, rows);
}

void Lcd::backlight()
{
    backlight_val = LCD_BACKLIGHT;
    expanderWriteBlocking(0);
}

void Lcd::clear()
{
    sendBlocking(LCD_CLEARDISPLAY, 0);
    _delay_us(2000);
}

void Lcd::createChar(uint8_t location, const uint8_t *charmap)
{
    location &= 0x7;
    sendBlocking(LCD_SETCGRAMADDR | (location << 3), 0);
    for (uint8_t i = 0; i < 8; ++i)
    {
        write(pgm_read_byte(&charmap[i]));
    }
    setCursor(0, 0); // leave CGRAM addressing
}

void Lcd::setCursor(uint8_t col, uint8_t row)
{
    static constexpr uint8_t row_offsets[4] = {0x00, 0x40, 0x14, 0x54};
    if (row >= num_lines)
    {
        row = num_lines - 1;
    }
    if (row > 3)
    {
        row = 3;
    }
    sendBlocking(LCD_SETDDRAMADDR | (col + row_offsets[row]), 0);
}

size_t Lcd::print(const char *str)
{
    size_t n = 0;
    while (*str)
    {
        write(static_cast<uint8_t>(*str));
        ++str;
        ++n;
    }
    return n;
}


size_t Lcd::print(const __FlashStringHelper *str)
{
    PGM_P p = reinterpret_cast<PGM_P>(str);
    size_t n = 0;
    for (uint8_t c; (c = pgm_read_byte(p + n)) != 0; ++n)
    {
        write(c);
    }
    return n;
}

size_t Lcd::printQueued(const __FlashStringHelper *str)
{
    PGM_P p = reinterpret_cast<PGM_P>(str);
    size_t n = 0;
    for (uint8_t c; (c = pgm_read_byte(p + n)) != 0; ++n)
    {
        writeQueued(c);
    }
    return n;
}

size_t Lcd::write(uint8_t value)
{
    sendBlocking(value, RS_BIT);
    return 1;
}

bool Lcd::setCursorQueued(uint8_t col, uint8_t row)
{
    static constexpr uint8_t row_offsets[4] = {0x00, 0x40, 0x14, 0x54};
    if (row >= num_lines)
    {
        row = num_lines - 1;
    }
    if (row > 3)
    {
        row = 3;
    }
    return sendQueued(LCD_SETDDRAMADDR | (col + row_offsets[row]), 0);
}

size_t Lcd::printQueued(const char *str)
{
    size_t n = 0;
    while (*str)
    {
        if (!writeQueued(static_cast<uint8_t>(*str)))
        {
            break; 
        }
        ++str;
        ++n;
    }
    return n;
}
size_t Lcd::print(uint16_t value, uint8_t base)
{
    char buf[6];
    uint8_t i = sizeof(buf);
    buf[--i] = '\0';
    if (value == 0)
    {
        buf[--i] = '0';
    }
    else
    {
        while (value != 0 && i > 0)
        {
            uint8_t digit = value % base;
            buf[--i] = (digit < 10) ? static_cast<char>('0' + digit) : static_cast<char>('A' + digit - 10);
            value /= base;
        }
    }
    return print(&buf[i]);
}

size_t Lcd::printQueued(uint16_t value, uint8_t base)
{
    char buf[6];
    uint8_t i = sizeof(buf);
    buf[--i] = '\0';
    if (value == 0)
    {
        buf[--i] = '0';
    }
    else
    {
        while (value != 0 && i > 0)
        {
            uint8_t digit = value % base;
            buf[--i] = (digit < 10) ? static_cast<char>('0' + digit) : static_cast<char>('A' + digit - 10);
            value /= base;
        }
    }
    return printQueued(&buf[i]);
}

bool Lcd::writeQueued(uint8_t value)
{
    return sendQueued(value, RS_BIT);
}

/**
 * @brief Encode one HD44780 byte as 4 expander bytes: high nibble with E high, E low,
 * then the low nibble the same way.
 * @details Sent as one I2C transaction. At 100 kHz each byte takes ~90 us, which
 * covers the E pulse and command settle times without delays.
 */
void Lcd::fillSend(uint8_t *out, uint8_t value, uint8_t mode) const
{
    uint8_t hi = static_cast<uint8_t>((value & 0xF0) | mode | backlight_val);
    uint8_t lo = static_cast<uint8_t>((value << 4) | mode | backlight_val);
    out[0] = hi | EN_BIT;
    out[1] = hi;
    out[2] = lo | EN_BIT;
    out[3] = lo;
}

/**
 * @brief Queue `data` and wait until the bus has sent it.
 * @details pump() is only called to start an idle bus. Calling it in the wait loop
 * would trip the I2C driver's watchdog.
 */
void Lcd::pushWait(const uint8_t *data, uint8_t len)
{
    I2cTransaction tx = I2cTransaction::makeWrite(addr, len, data);
    i2c.pump();
    while (!i2c.push(tx))
    {
    }
    i2c.pump();
    while (!i2c.queueEmpty())
    {
    }
}

void Lcd::sendBlocking(uint8_t value, uint8_t mode)
{
    fillSend(blocking_tx_buffer, value, mode);
    pushWait(blocking_tx_buffer, 4);
}

/** @brief Send a single nibble. Only used by the begin() reset sequence. */
void Lcd::writeNibbleBlocking(uint8_t nibble_with_mode)
{
    expanderWriteBlocking(nibble_with_mode);
    expanderWriteBlocking(nibble_with_mode | EN_BIT);
    _delay_us(1);                                                            // E pulse > 450 ns
    expanderWriteBlocking(nibble_with_mode & static_cast<uint8_t>(~EN_BIT)); // E low latches
    _delay_us(50);                                                           // command settle > 37 us
}

void Lcd::expanderWriteBlocking(uint8_t data)
{
    blocking_tx_buffer[0] = static_cast<uint8_t>(data | backlight_val);
    pushWait(blocking_tx_buffer, 1);
}

bool Lcd::sendQueued(uint8_t value, uint8_t mode)
{
    if (dry_run)
    {
        dry_crc = _crc16_update(_crc16_update(dry_crc, mode), value);
        return true;
    }
    // The queue holds at most PRIORITY_SIZE - 1 entries, so this slot is never in flight.
    uint8_t *slot = queued_tx_buffer[queued_tx_index & QUEUED_TX_MASK];
    fillSend(slot, value, mode);
    I2cTransaction tx = I2cTransaction::makeWrite(addr, 4, slot);
    // Queue full: wait for the ISR to free a slot.
    if (!i2c.push(tx))
    {
        i2c.pump();
        while (!i2c.push(tx))
        {
        }
    }
    ++queued_tx_index;
    return true;
}
