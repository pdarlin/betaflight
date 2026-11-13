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

#pragma once

#if ENABLE_GPIO_TIMING

struct gyroDev_s;
struct extDevice_s;
struct busSegment_s;

enum {
    GPIO_TIMING_CONTROL,
    GPIO_TIMING_ACQUISITION,
    GPIO_TIMING_PIN_COUNT,
};

void gpioTimingInit(const struct gyroDev_s *gyro);
void gpioTimingGyroAccepted(const struct extDevice_s *dev, const struct busSegment_s *segments);
void gpioTimingGyroComplete(const struct extDevice_s *dev);
void gpioTimingGyroFailed(const struct extDevice_s *dev);

#endif // ENABLE_GPIO_TIMING
