/**
 * @file Page.hpp
 * @author ChiHo (nganchihon@gmail.com)
 * @brief Page interface and all concrete pages.
 * @details Pages draw through the global `lcd` and read the global telemetry.
 * @see Page.tpp
 * @version 2.0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026 Red Bird Racing
 */

#ifndef PAGE_HPP
#define PAGE_HPP

#include "namespace.h"
#include <stdint.h>
#include "LcdI2c.hpp"

/** @brief Base class for an LCD page. */
class Page
{
public:
    /** @brief Draw the static labels. Called after the LCD is cleared. */
    virtual void setup() = 0;

    /**
     * @brief Redraw one field. Called every lcd_update::UPDATE_INTERVAL_MS.
     * @param item Field index, 0 to lcd_update::UPDATE_ITEMS - 1.
     * @attention Must not change state: it is called twice per tick (dry run, then draw).
     */
    virtual void update(uint8_t item) = 0;
};

#include "Page.tpp"
#include "DriverPage.tpp"
#include "VCUPage.tpp"
#include "BMSPage.tpp"
#include "DefaultPage.tpp"

#endif // PAGE_HPP
