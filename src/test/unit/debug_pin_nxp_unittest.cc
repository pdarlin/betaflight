/*
 * This file is part of Betaflight.
 *
 * Betaflight is free software. You can redistribute this software
 * and/or modify this software under the terms of the GNU General
 * Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later
 * version.
 *
 * Betaflight is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this software.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */

#include <cstring>

extern "C" {
#include "platform.h"
#include "build/debug_pin.h"
#include "build/gpio_timing.h"
#include "drivers/io.h"
#include "iomux_pad_def.h"

extern IO_t timingPins[GPIO_TIMING_PIN_COUNT];
}

#include "gtest/gtest.h"

namespace {

struct TestPin {
    resourceOwner_e owner;
    bool high;
    bool configured;
};

TestPin pins[GPIO_TIMING_PIN_COUNT];
int lookupCalls;
int configCalls;
bool missingPin;

class DebugPinNxpTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        memset(pins, 0, sizeof(pins));
        memset(timingPins, 0, sizeof(IO_t) * GPIO_TIMING_PIN_COUNT);
        for (auto &pin : pins) {
            pin.high = true;
        }
        lookupCalls = 0;
        configCalls = 0;
        missingPin = false;
    }
};

TEST_F(DebugPinNxpTest, BothPinsStartLowBeforeOutputIsEnabled)
{
    dbgPinInit();

    EXPECT_TRUE(dbgPinIsReady());
    EXPECT_EQ(2, configCalls);
    for (const auto &pin : pins) {
        EXPECT_EQ(OWNER_PINDEBUG, pin.owner);
        EXPECT_FALSE(pin.high);
        EXPECT_TRUE(pin.configured);
    }
}

TEST_F(DebugPinNxpTest, OneConflictLeavesBothPinsUntouched)
{
    pins[GPIO_TIMING_ACQUISITION].owner = OWNER_SERIAL_TX;
    dbgPinInit();

    EXPECT_FALSE(dbgPinIsReady());
    EXPECT_EQ(0, configCalls);
    EXPECT_EQ(OWNER_FREE, pins[GPIO_TIMING_CONTROL].owner);
    EXPECT_EQ(OWNER_SERIAL_TX, pins[GPIO_TIMING_ACQUISITION].owner);
    EXPECT_TRUE(pins[GPIO_TIMING_CONTROL].high);
    EXPECT_TRUE(pins[GPIO_TIMING_ACQUISITION].high);
}

TEST_F(DebugPinNxpTest, MissingPinLeavesBothPinsUntouched)
{
    missingPin = true;
    dbgPinInit();
    dbgPinHi(GPIO_TIMING_CONTROL);
    dbgPinLo(GPIO_TIMING_ACQUISITION);

    EXPECT_FALSE(dbgPinIsReady());
    EXPECT_EQ(0, configCalls);
    EXPECT_EQ(OWNER_FREE, pins[GPIO_TIMING_CONTROL].owner);
}

TEST_F(DebugPinNxpTest, EdgesUseCachedHandlesAndDoNotReconfigurePins)
{
    dbgPinInit();
    const int initialLookupCalls = lookupCalls;

    dbgPinHi(GPIO_TIMING_CONTROL);
    EXPECT_TRUE(pins[GPIO_TIMING_CONTROL].high);
    EXPECT_FALSE(pins[GPIO_TIMING_ACQUISITION].high);
    dbgPinLo(GPIO_TIMING_CONTROL);
    dbgPinHi(GPIO_TIMING_ACQUISITION);
    EXPECT_FALSE(pins[GPIO_TIMING_CONTROL].high);
    EXPECT_TRUE(pins[GPIO_TIMING_ACQUISITION].high);
    dbgPinHi(-1);
    dbgPinLo(GPIO_TIMING_PIN_COUNT);

    EXPECT_EQ(initialLookupCalls, lookupCalls);
    EXPECT_EQ(2, configCalls);
}

} // namespace

extern "C" {

IO_t IOGetByTag(ioTag_t tag)
{
    lookupCalls++;
    if (tag == IO_TAG(GPIO_AD_B0_14)) {
        return &pins[GPIO_TIMING_CONTROL];
    }
    if (tag == IO_TAG(GPIO_AD_B0_15) && !missingPin) {
        return &pins[GPIO_TIMING_ACQUISITION];
    }
    return IO_NONE;
}

resourceOwner_e IOGetOwner(IO_t io) { return static_cast<TestPin *>(io)->owner; }
void IOInit(IO_t io, resourceOwner_e owner, uint8_t) { static_cast<TestPin *>(io)->owner = owner; }
void IOHi(IO_t io) { if (io) { static_cast<TestPin *>(io)->high = true; } }
void IOLo(IO_t io) { if (io) { static_cast<TestPin *>(io)->high = false; } }

void IOConfigGPIO(IO_t io, ioConfig_t)
{
    auto *pin = static_cast<TestPin *>(io);
    EXPECT_FALSE(pin->high);
    pin->configured = true;
    configCalls++;
}

} // extern "C"
